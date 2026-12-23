#include <cassert>
#include "controle.h"
int main() {
    Controle c;
    for(int i=0;i<1440;i++)
        assert(c.atualizar(i,true,i*60000UL)==((i>=360&&i<390)||(i>=1020&&i<1050)));
    assert(c.atualizar(365,true,0));
    assert(!c.atualizar(365,false,1));
    assert(!c.atualizar(-1,true,2));
    assert(c.atualizar(365,true,3));
    assert(!c.atualizar(365,true,3600003));
    assert(!c.atualizar(365,true,3600004));
    assert(!c.atualizar(390,true,3600005));
    assert(c.atualizar(1020,true,3600006));
    assert(dentro(3,{23,55,10}));
    assert(!dentro(5,{23,55,10}));
    assert(!dentro(360,{6,0,61}));

    // Datas validas e invalidas (incluindo ano bissexto)
    assert(dataValida({2024, 2, 29}));
    assert(!dataValida({2025, 2, 29}));
    assert(!dataValida({2026, 4, 31}));
    assert(!dataValida({2026, 0, 10}));
    assert(!dataValida({2026, 13, 10}));
    assert(!dataValida({1999, 12, 31}));
    assert(!dataValida({2100, 1, 1}));

    // Contagem de dias no ciclo
    assert(diasDoCiclo({2026, 1, 1}, {2026, 1, 1}) == 0);
    assert(diasDoCiclo({2026, 1, 2}, {2026, 1, 1}) == -1);
    assert(diasDoCiclo({2026, 1, 31}, {2026, 2, 1}) == 1);
    assert(diasDoCiclo({2026, 12, 31}, {2027, 1, 1}) == 1);
    assert(diasDoCiclo({2024, 2, 28}, {2024, 3, 1}) == 2);
    assert(diasDoCiclo({2025, 2, 28}, {2025, 3, 1}) == 1);
    assert(diasDoCiclo({2025, 2, 29}, {2025, 3, 1}) == -1);

    // Bordas de estagios[]
    assert(percentualDoDia(-1) == 0);
    assert(percentualDoDia(0) == 45);
    assert(percentualDoDia(20) == 45);
    assert(percentualDoDia(21) == 75);
    assert(percentualDoDia(45) == 75);
    assert(percentualDoDia(46) == 100);
    assert(percentualDoDia(85) == 100);
    assert(percentualDoDia(86) == 50);
    assert(percentualDoDia(115) == 50);
    assert(percentualDoDia(116) == 0);
    assert(percentualDoDia(125) == 0);
    assert(percentualDoDia(126) == 0);

    // Validacao de tabela: lacuna proposital, sobreposicao e percentual > 100
    const Estagio comLacuna[] = {{0, 10, 50}, {15, 30, 100}};
    assert(percentualEstagio(10, comLacuna, 2) == 50);
    assert(percentualEstagio(12, comLacuna, 2) == 0);
    assert(percentualEstagio(15, comLacuna, 2) == 100);
    const Estagio comSobreposicao[] = {{0, 10, 50}, {10, 20, 100}};
    assert(percentualEstagio(5, comSobreposicao, 2) == 0);
    const Estagio comPctInvalido[] = {{0, 10, 101}};
    assert(percentualEstagio(5, comPctInvalido, 1) == 0);

    // Duracao ajustada com arredondamento e minimo de 1 min
    assert(duracaoAjustada(30, 45) == 14);
    assert(duracaoAjustada(30, 50) == 15);
    assert(duracaoAjustada(30, 75) == 23);
    assert(duracaoAjustada(30, 100) == 30);
    assert(duracaoAjustada(30, 0) == 0);
    assert(duracaoAjustada(1, 45) == 1);
    assert(duracaoAjustada(1, 1) == 1);
    assert(duracaoAjustada(61, 100) == 0);
    assert(duracaoAjustada(30, 101) == 0);

    // Integracao de percentual com dentro() e Controle::atualizar()
    Controle cEstagio;
    for (int i = 359; i <= 376; i++)
        assert(cEstagio.atualizar(i, true, i * 60000UL, 50) == (i >= 360 && i < 375));
    assert(!cEstagio.atualizar(365, true, 365 * 60000UL, 0));
    assert(dentro(360, {6, 0, 1}, 10));
    assert(!dentro(361, {6, 0, 1}, 10));
}
