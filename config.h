#pragma once
// Altere para true só depois do teste sem a válvula conectada.
constexpr bool HABILITAR_SAIDA = false;
constexpr bool RELE_ATIVO_ALTO = true;
constexpr bool USAR_BOIA = true;
constexpr int RELE = 26, BOIA = 27, SDA_RTC = 21, SCL_RTC = 22;
struct Periodo { int hora, minuto, duracaoMin; };
// Horários locais de exemplo. Remova uma linha se quiser um ciclo só.
constexpr Periodo agenda[] = {
    {6, 0, 30},
    {17, 0, 30}
};
