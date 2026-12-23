# Irrigação por gotejamento | ESP32 offline

Um setor, uma válvula normalmente fechada e uma boia. O projeto pressupõe que a água já chega com pressão suficiente. Não comanda bomba. Os horários de exemplo não são uma recomendação de rega para o milho.

## Sinais de controle

| GPIO | Função |
| --- | --- |
| 21 e 22 | SDA e SCL do DS3231, respectivamente. Use barramento de 3,3 V. |
| 27 | Boia de contato seco para GND, fechada quando há água. Aberta ou fio rompido bloqueia a rega. |
| 26 | Entrada de módulo relé compatível com lógica de 3,3 V. Por padrão, nível alto aciona. |

Use uma interface com estado inativo definido por hardware durante a partida. A bobina da válvula precisa de alimentação própria compatível com sua tensão e tipo de corrente. Nunca ligue a bobina ao GPIO. Use o contato normalmente aberto do relé para energizar a válvula apenas durante a rega. Confirme a pressão mínima da válvula. A instalação elétrica e as proteções devem ser verificadas por profissional habilitado.

## Comportamento

- Sem Wi-Fi, aplicativo, display ou botões. Para alterar os períodos, edite a configuração e grave novamente.
- Se faltar água ou a leitura do relógio falhar, o programa solicita fechamento. Ao normalizar ou reiniciar dentro do horário, retoma apenas o tempo restante. Não repõe ciclos perdidos.
- O limite de 60 minutos contínuos bloqueia a saída até observar um horário fora da agenda. O limite é reiniciado se faltar energia. O monitor indica comandos, sem confirmação física de vazão.
- Opcionalmente, `USAR_ESTAGIOS = true` em `config.h` (desativado por padrão para manter compatibilidade) escala a duração base de `agenda[]` conforme os dias desde `INICIO_CICLO`, usando as faixas `estagios[]` (`diaInicio`, `diaFim`, `percentual`). Dias com `0%` ou fora das faixas funcionam como pausa proposital sem irrigação; quando `percentual > 0`, a duração ajustada tem mínimo de 1 minuto. As faixas de exemplo são apenas ilustrativas e não constituem recomendação agronômica.
- Para testar só a lógica no computador, com a agenda original e G++ instalado, execute na raiz do projeto `g++ -std=c++11 -Iinclude testes/agenda.cpp -o teste` e rode o executável gerado. Sucesso encerra sem mensagens.
