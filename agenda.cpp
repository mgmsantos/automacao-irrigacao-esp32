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
}
