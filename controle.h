#pragma once
#include <stdint.h>
#include "config.h"

inline bool dentro(int minuto, Periodo p) {
    if (p.hora < 0 || p.hora > 23 || p.minuto < 0 || p.minuto > 59 ||
        p.duracaoMin < 1 || p.duracaoMin > 60) return false;
    int decorrido = (minuto - 60*p.hora - p.minuto + 1440) % 1440;
    return decorrido < p.duracaoMin;
}
struct Controle {
    bool aberta = false, travado = false;
    uint32_t inicio = 0;
    bool atualizar(int minuto, bool agua, uint32_t agora) {
        bool horario = false;
        if (minuto >= 0 && minuto < 1440) {
            for (auto p : agenda) horario |= dentro(minuto, p);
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
