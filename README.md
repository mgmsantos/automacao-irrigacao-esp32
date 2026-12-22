# Irrigação por gotejamento | ESP32 offline

Um setor, uma válvula normalmente fechada e uma boia. O projeto pressupõe que a água já chega com pressão suficiente. Não comanda bomba. Os horários de exemplo não são uma recomendação de rega para o milho.

## Primeiro uso no Visual Studio Code

1. Extraia o ZIP. Instale a extensão **PlatformIO IDE** e abra a pasta que contém platformio.ini. A primeira instalação das ferramentas e bibliotecas requer internet no computador.
2. Confira se a placa é um ESP32 Dev Module clássico. Conecte por USB com cabo de dados. Deixe o circuito da válvula desconectado durante o teste.
3. Use **PlatformIO → Project Tasks → esp32dev → General → Build**, depois **Upload** e **Monitor** (115200). O projeto inicia em simulação. O relé deve ficar inativo quando a polaridade estiver correta.
4. No monitor, cole a data e a hora locais atuais no formato `2026-12-22 15:04:00` e pressione Enter. Confira o horário. Use uma bateria compatível com o módulo DS3231. Se o relógio não foi encontrado ao iniciar, confira a montagem e reinicie.
5. Para testar, envie a data atual com hora 05:59:55. Com a boia indicando água, confira ABRIR às 06:00. Abra o contato da boia e confira FECHAR. Repita com 06:29:55 para verificar o fim do ciclo. **Restaure a hora real antes de ativar a saída.**
6. Em include/config.h, edite a agenda (hora, minuto, duração em minutos de 1 a 60). Evite sobreposição. O segundo ciclo de exemplo vai das 17:00 às 17:30. Ajuste a polaridade do módulo. Altere HABILITAR_SAIDA para true, salve e repita Upload. Confira primeiro o relé sem a carga, inclusive ao ligar e reiniciar.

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
- Para testar só a lógica no computador, com a agenda original e G++ instalado, execute na raiz do projeto `g++ -std=c++11 -Iinclude testes/agenda.cpp -o teste` e rode o executável gerado. Sucesso encerra sem mensagens.
