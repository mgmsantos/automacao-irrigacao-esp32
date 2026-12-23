#pragma once
// Altere para true só depois do teste sem a válvula conectada.
constexpr bool HABILITAR_SAIDA = false;
constexpr bool RELE_ATIVO_ALTO = true;
constexpr bool USAR_BOIA = true;
constexpr bool USAR_ESTAGIOS = false;
constexpr int RELE = 26, BOIA = 27, SDA_RTC = 21, SCL_RTC = 22;
struct Periodo { int hora, minuto, duracaoMin; };
struct Data { int ano, mes, dia; };
struct Estagio { int diaInicio, diaFim, percentual; };
// Horários locais de exemplo (100% da duração base). Remova uma linha se quiser um ciclo só.
constexpr Periodo agenda[] = {
    {6, 0, 30},
    {17, 0, 30}
};
// Data de plantio ou emergência (usada apenas quando USAR_ESTAGIOS = true).
constexpr Data INICIO_CICLO = {2026, 1, 1};
// Exemplos ilustrativos (não são recomendação agronômica).
// Dias fora das faixas ou com 0% funcionam como pausa proposital (sem irrigação).
constexpr Estagio estagios[] = {
    {0, 20, 45},    // estabelecimento
    {21, 45, 75},   // vegetativo
    {46, 85, 100},  // florescimento e enchimento
    {86, 115, 50},  // maturação
    {116, 125, 0}   // pausa proposital (pré-colheita / secagem)
};
