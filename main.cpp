#include <Arduino.h>
#include <Wire.h>
#include <RTClib.h>
#include "controle.h"

RTC_DS3231 rtc;
Controle controle;
bool conectado = false;
void comandar(bool abrir) {
    bool ligar = HABILITAR_SAIDA && abrir;
    digitalWrite(RELE, ligar == RELE_ATIVO_ALTO ? HIGH : LOW);
}

// Confere a comunicação e o indicador de parada do oscilador.
bool relogioOk() {
    Wire.beginTransmission(0x68);
    Wire.write(uint8_t(0x0F));
    if (Wire.endTransmission() != 0) return false;
    if (Wire.requestFrom(uint8_t(0x68), uint8_t(1)) != 1) return false;
    return (Wire.read() & 0x80) == 0;
}

void ajustarHora() {
    if (!Serial.available()) return;
    String s = Serial.readStringUntil('\n');
    s.trim();
    unsigned y,m,d,h,n,sec;
    if (conectado && s.length()==19 &&
        sscanf(s.c_str(), "%4u-%2u-%2u %2u:%2u:%2u",&y,&m,&d,&h,&n,&sec)==6 &&
        y>=2000 && y<=2099 && m>=1 && m<=12 && d>=1 && d<=31 &&
        h<24 && n<60 && sec<60) {
        DateTime t(y,m,d,h,n,sec);
        if (t.isValid()) {
            comandar(false);
            rtc.adjust(t);
            Serial.println("Ajuste enviado. Confira a hora exibida.");
            return;
        }
    }
    Serial.println("Confira o RTC e use AAAA-MM-DD HH:MM:SS");
}

void setup() {
    pinMode(RELE, OUTPUT);
    comandar(false);
    pinMode(BOIA, INPUT_PULLUP);
    Serial.begin(115200);
    Serial.setTimeout(150);
    Wire.begin(SDA_RTC,SCL_RTC);
    conectado = rtc.begin(&Wire);
}

void loop() {
    ajustarHora();
    int minuto = -1;
    int32_t diaCiclo = -1;
    int percentual = USAR_ESTAGIOS ? 0 : 100;
    if (conectado && relogioOk()) {
        DateTime t = rtc.now();
        if (t.isValid() && relogioOk()) {
            minuto = t.hour()*60 + t.minute();
            if (USAR_ESTAGIOS) {
                diaCiclo = diasDoCiclo(INICIO_CICLO, Data{int(t.year()), int(t.month()), int(t.day())});
                percentual = percentualDoDia(diaCiclo);
            }
        }
    }
    bool agua = !USAR_BOIA || digitalRead(BOIA)==LOW;
    bool pedido = controle.atualizar(minuto,agua,millis(),percentual);
    comandar(pedido);
    Serial.print(HABILITAR_SAIDA ? "COMANDO " : "SIMULACAO ");
    if (minuto < 0) Serial.print("RTC invalido ");
    else {
        Serial.printf("%02d:%02d ",minuto/60,minuto%60);
        if (USAR_ESTAGIOS) {
            if (diaCiclo < 0) Serial.print("antes/data invalida ");
            else Serial.printf("dia %ld (%d%%) ", (long)diaCiclo, percentual);
        }
    }
    Serial.println(controle.travado ? "FECHAR - limite de tempo" :
        !agua ? "FECHAR - verificar nivel" :
        (USAR_ESTAGIOS && minuto >= 0 && percentual == 0) ? "FECHAR - pausa/fora do ciclo" :
        pedido ? "ABRIR" : "FECHAR");
    delay(500);
}
