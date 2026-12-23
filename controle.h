#pragma once
#include <stddef.h>
#include <stdint.h>
#include "config.h"

inline bool anoBissexto(int ano) {
    return (ano % 4 == 0 && ano % 100 != 0) || (ano % 400 == 0);
}

inline bool dataValida(Data d) {
    if (d.ano < 2000 || d.ano > 2099 || d.mes < 1 || d.mes > 12 || d.dia < 1)
        return false;
    static const int diasMes[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int limite = diasMes[d.mes - 1];
    if (d.mes == 2 && anoBissexto(d.ano)) limite = 29;
    return d.dia <= limite;
}

inline int32_t diasCivis(Data d) {
    int32_t y = d.ano - (d.mes <= 2 ? 1 : 0);
    int32_t era = y / 400;
    int32_t yoe = y - era * 400;
    int32_t doy = (153 * (d.mes + (d.mes > 2 ? -3 : 9)) + 2) / 5 + d.dia - 1;
    int32_t doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return era * 146097 + doe - 719468;
}

inline int32_t diasDoCiclo(Data inicio, Data atual) {
    if (!dataValida(inicio) || !dataValida(atual)) return -1;
    return diasCivis(atual) - diasCivis(inicio);
}

inline int percentualEstagio(int32_t dia, const Estagio* lista, size_t tamanho) {
    int ultimoFim = -1;
    int resultado = 0;
    for (size_t i = 0; i < tamanho; i++) {
        Estagio e = lista[i];
        if (e.diaInicio <= ultimoFim || e.diaFim < e.diaInicio ||
            e.percentual < 0 || e.percentual > 100) {
            return 0;
        }
        if (dia >= e.diaInicio && dia <= e.diaFim) resultado = e.percentual;
        ultimoFim = e.diaFim;
    }
    if (dia < 0) return 0;
    return resultado;
}

inline int percentualDoDia(int32_t dia) {
    return percentualEstagio(dia, estagios, sizeof(estagios) / sizeof(estagios[0]));
}

inline int duracaoAjustada(int duracaoMin, int percentual) {
    if (duracaoMin < 1 || duracaoMin > 60 || percentual < 1 || percentual > 100)
        return 0;
    int duracao = (duracaoMin * percentual + 50) / 100;
    return duracao < 1 ? 1 : duracao;
}

inline bool dentro(int minuto, Periodo p, int percentual = 100) {
    if (p.hora < 0 || p.hora > 23 || p.minuto < 0 || p.minuto > 59) return false;
    int duracao = duracaoAjustada(p.duracaoMin, percentual);
    if (duracao < 1) return false;
    int decorrido = (minuto - 60*p.hora - p.minuto + 1440) % 1440;
    return decorrido < duracao;
}
struct Controle {
    bool aberta = false, travado = false;
    uint32_t inicio = 0;
    bool atualizar(int minuto, bool agua, uint32_t agora, int percentual = 100) {
        bool horario = false;
        if (minuto >= 0 && minuto < 1440) {
            for (auto p : agenda) horario |= dentro(minuto, p, percentual);
            if (!horario) travado = false;
        }
        // Limita o tempo contínuo mesmo se o relógio parar.
        if (aberta && uint32_t(agora-inicio) >= 3600000UL) travado = true;
        bool pedido = horario && agua && !travado;
        if (pedido && !aberta) inicio = agora;
        aberta = pedido;
        return aberta;
    }
};
