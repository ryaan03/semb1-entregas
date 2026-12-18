# Lista de exercícios — Periféricos do STM32: RCC, clock, SysTick e GPIO

## Dados medidos

**Dados 1 — Leitura dos registradores do GPIOA, com o clock do GPIOA desligado e depois ligado**

| Registrador | Offset | Sem clock | Com clock |
|---|---|---|---|
| GPIOA_MODER | 0x00 | 0xA8000000 | 0xA8000000 |
| GPIOA_OTYPER | 0x04 | 0xA8000000 | 0x00000000 |
| GPIOA_PUPDR | 0x0C | 0xA8000000 | 0x64000000 |
| GPIOA_IDR | 0x10 | 0xA8000000 | 0x00008000 |
| GPIOA_ODR | 0x14 | 0xA8000000 | 0x00000000 |

Para comparação, outro periférico: com o clock da USART1 desligado, os registradores SR, DR, BRR e CR1 da USART1 leram 0x00000000, e uma escrita no BRR foi ignorada.

**Dados 2 — RCC (firmware do lab-13 em execução)**

```
RCC_CR      (0x40023800) = 0x00006B83
RCC_CFGR    (0x40023808) = 0x00000000
RCC_AHB1ENR (0x40023830) = 0x00000004
RCC_APB1ENR (0x40023840) = 0x00000000
RCC_APB2ENR (0x40023844) = 0x00000000
```

Com este firmware o SysTick está contando, e o único bit de clock de periférico ligado no RCC é o do GPIOC, o da porta do LED.

**Dados 3 — Bits de RCC_AHB1ENR confirmados na placa:** GPIOA = bit 0, GPIOB = bit 1, GPIOC = bit 2, GPIOD = bit 3, GPIOE = bit 4, GPIOH = bit 7. Escrever 0xFFFFFFFF em OSPEEDR e ler de volta devolveu 0xFFFFFFFF em GPIOB, GPIOD e GPIOE, mas apenas 0x0000000F em GPIOH. (No GPIOH, escrever 0x300 e ler de volta devolveu 0x00000000; escrever 0x3 devolveu 0x3.)

**Dados 4 — SysTick** (firmware do lab-13):

```
SYST_CALIB (0xE000E01C) = 0x40002904
SYST_LOAD  (0xE000E014) = 0x00003E7F
SYST_CTRL  (0xE000E010) = 0x00010007  (lido com o SysTick em funcionamento)
```

**Dados 5 — Clock medido.** Com LOAD = 15999 e CLKSOURCE = 1, o tick deveria ser de 1 ms. Comparando g_ticks com o relógio do PC em janelas de 1 a 6 segundos, a razão ticks / ms ficou constante em 0,9636 (com o HSITRIM padrão, 16).

**Dados 6 — Endereços de registradores**

| Registrador | Endereço |
|---|---|
| TIM2_CR1 | 0x40000000 |
| USART2_SR | 0x40004400 |
| USART1_SR | 0x40011000 |
| SYSCFG_MEMRMP | 0x40013800 |
| EXTI_IMR | 0x40013C00 |
| GPIOA_MODER | 0x40020000 |
| RCC_CR | 0x40023800 |
| SYST_CTRL | 0xE000E010 |

# Parte A — Clock de periféricos (RCC)

## P1. Nos Dados 1, sem o clock do GPIOA todos os registradores devolveram o mesmo valor, e sem o clock da USART1 todos devolveram zero. (a) O que cada comportamento sugere sobre o que um periférico sem clock faz na leitura? É seguro confiar no valor lido nesse estado? (b) O que acontece com uma escrita nesse estado? (c) Como isso explica um erro típico de principiante ("configurei o pino e nada acontece")? (d) Em que ponto do código deste projeto o clock da porta passou a ser ligado, e por que foi colocado ali?

**(a)** Um periférico sem clock não responde de verdade à leitura: a lógica dos registradores está parada, e o valor que volta não vem dele. No GPIOA, todos os registradores leram o mesmo valor, 0xA8000000, que é o conteúdo do MODER; isso sugere que o barramento devolveu um valor que ficou "preso" nele (de um acesso anterior ou do único registrador que responde), independentemente do endereço lido. Na USART1, todos leram 0, que é a resposta padrão do barramento para um periférico desligado. Em nenhum dos dois casos o valor é confiável: ele não representa o estado do periférico, varia conforme o periférico e o barramento, e pode até parecer um valor plausível, como no GPIOA.

**(b)** A escrita é ignorada: como o periférico está sem clock, o registrador não é atualizado, e o barramento não gera nenhum erro (o BRR da USART1 não mudou). O programa continua normalmente, sem nenhum aviso.

**(c)** Depois do reset, os clocks dos periféricos estão desligados para economizar energia. Se o programa configura o pino (escreve no MODER e no ODR) sem antes ligar o clock da porta no RCC_AHB1ENR, todas as escritas são ignoradas sem erro, e o pino continua como entrada. O código parece certo, compila e roda, mas nada acontece na placa; e se o programador ler os registradores para depurar, pode até ver valores que parecem razoáveis. A solução é sempre ligar o clock do periférico antes de acessar os seus registradores.

**(d)** O clock da porta passou a ser ligado dentro da função de configuração do GPIO do driver (a que configura o pino, chamada pelo pinMode/inicialização da placa), logo no início, antes de qualquer escrita nos registradores da porta. Foi colocado ali porque é o ponto que garante que nenhum acesso à porta aconteça sem clock: quem usa o driver não precisa lembrar de ligar o clock separadamente, e a função liga o bit da porta certa (calculado a partir do número da porta) sempre que um pino daquela porta for configurado. Como a operação usa modifyreg32, ligar o mesmo bit várias vezes não tem efeito colateral. Segundo as erratas do STM32F4, também é preciso esperar alguns ciclos (ou fazer uma leitura de volta do RCC) entre ligar o clock e o primeiro acesso ao periférico.

## P2. Pelos Dados 3, calcule o valor de RCC_AHB1ENR para ligar o clock das portas A, C e H ao mesmo tempo. Os Dados 2 mostram 0x04: que porta é essa? Escreva, em C, com modifyreg32, a linha que liga o clock do GPIOB sem alterar os demais bits.

Portas A, C e H correspondem aos bits 0, 2 e 7: (1 << 0) | (1 << 2) | (1 << 7) = 0x01 + 0x04 + 0x80 = **0x00000085**. O valor 0x04 dos Dados 2 é só o bit 2 ligado, ou seja, o **GPIOC**, a porta do LED (PC13). Para ligar o GPIOB (bit 1) sem alterar os outros bits, com modifyreg32(endereço, bits a limpar, bits a ligar):

```c
modifyreg32(STM32_RCC_AHB1ENR, 0, 1 << 1);   /* liga o clock do GPIOB */
```

O modifyreg32 lê o registrador, limpa os bits do segundo argumento (nenhum, 0), liga os do terceiro (bit 1) e escreve de volta, preservando o clock do GPIOC e de qualquer outro periférico já ligado.

## P3. Pelos Dados 3, no GPIOH só voltaram os bits [3:0] do OSPEEDR, enquanto GPIOB, GPIOD e GPIOE guardaram os 32 bits. (a) Quantos bits de OSPEEDR cada pino usa? Quantos pinos o GPIOH tem, então, no STM32F411? Por que 0x300 leu 0 e 0x3 leu 3? (b) Quantos pinos tem o GPIOB? (c) Por que o chip não "inventa" os bits que não existem, e o que isso significa para um programa que escreve em pinos que a placa não expõe?

**(a)** O OSPEEDR usa 2 bits por pino (pino n nos bits 2n+1:2n), para escolher entre 4 velocidades. Como no GPIOH só os bits 3:0 guardaram o valor, apenas os campos dos pinos 0 e 1 existem: o GPIOH tem **2 pinos**, PH0 e PH1 (que na Blackpill são usados pelo cristal HSE). Escrever 0x3 afeta os bits 1:0, que são do PH0 e existem, então voltou 3. Escrever 0x300 afeta os bits 9:8, que seriam do PH4, um pino que não existe nesse chip; esses bits não são implementados, a escrita é descartada e a leitura volta 0.

**(b)** O GPIOB guardou os 32 bits, o que dá 32 / 2 = **16 pinos** (PB0 a PB15).

**(c)** O chip só implementa em hardware os flip-flops dos bits que correspondem a pinos realmente ligados a algum terminal do encapsulamento; os outros bits são reservados, não têm circuito por trás, escritas neles são ignoradas e as leituras devolvem 0. Isso economiza área de silício e evita um estado que não teria efeito. Para um programa, significa que escrever em pinos inexistentes não gera erro nem aviso, mas também não faz nada: a configuração "some" silenciosamente. O mesmo vale, na prática, para pinos que existem no chip mas que a placa não expõe ou que já estão ligados a outra coisa: a escrita funciona no registrador, mas não há nada ligado ao pino, ou ele pode interferir com o circuito da placa (como os pinos do cristal ou do SWD). Por isso o programa deve conhecer os pinos realmente disponíveis do chip e da placa, e o código da placa (BSP) deve limitar o que a aplicação pode configurar.

## P4. Decodifique RCC_CR = 0x6B83: HSION, HSIRDY, HSITRIM (bits 7:3), HSICAL (bits 15:8). Com RCC_CFGR = 0, qual é a fonte do clock do sistema? Que frequência nominal ela tem?

Em binário, 0x6B83 = 0110 1011 1000 0011. O bit 0, **HSION = 1**: o oscilador interno HSI está ligado. O bit 1, **HSIRDY = 1**: o HSI está estável e pronto para uso. O bit 2 é reservado (0). Os bits 7:3, **HSITRIM** = 10000 em binário = **16**, o valor padrão de fábrica (o meio da faixa de 0 a 31), que permite ao usuário ajustar a frequência do HSI. Os bits 15:8, **HSICAL** = 0x6B = **107**, o valor de calibração gravado em fábrica para este chip. Os bits 16 em diante estão em 0, então o HSE e o PLL estão desligados. Com RCC_CFGR = 0, o campo SW (bits 1:0) = 00 seleciona o HSI como clock do sistema, e o SWS (bits 3:2) = 00 confirma que o HSI está em uso; os prescalers do AHB e dos APB também estão em 1 (sem divisão). A fonte do clock do sistema é, portanto, o **HSI**, com frequência nominal de **16 MHz**.

## P5. Os endereços dos Dados 6 estão em duas regiões do mapa de memória do Cortex-M. (a) Quais são as duas regiões, e quais endereços caem em cada uma? (b) Dentro da região de periféricos, a ST subdivide o espaço em barramentos (APB1, APB2, AHB1). No RM0383, na tabela de endereços de início dos periféricos, ache onde começa cada barramento e classifique, em APB1, APB2 ou AHB1, cada endereço da região de periféricos. (c) Para o USART1 e o SYSCFG, em qual registrador do RCC (AHB1ENR, APB1ENR ou APB2ENR) fica o bit de clock? Como o barramento em que o periférico está ajuda a responder? (d) O SysTick (0xE000E010) pertence a algum desses barramentos? Quem definiu o endereço dele e quem definiu o do GPIOA? Pelos Dados 2, o SysTick funciona com APB1ENR e APB2ENR em zero: por que ele não precisa de um bit de habilitação de clock no RCC, como o GPIOA (P1) precisa?

**(a)** A região de periféricos (Peripheral), de 0x40000000 a 0x5FFFFFFF, contém TIM2_CR1, USART2_SR, USART1_SR, SYSCFG_MEMRMP, EXTI_IMR, GPIOA_MODER e RCC_CR. A região de sistema (System), de 0xE0000000 a 0xFFFFFFFF, contém o SYST_CTRL (0xE000E010), dentro do Private Peripheral Bus, onde ficam os periféricos do núcleo (NVIC, SysTick, SCB).

**(b)** Pela tabela de endereços do RM0383 (Seção 2.3), o APB1 começa em 0x40000000 (até 0x40007FFF), o APB2 em 0x40010000 (até 0x40014BFF) e o AHB1 em 0x40020000 (até 0x4002 67FF, com DMA, RCC, GPIO). Classificando:

| Registrador | Endereço | Barramento |
|---|---|---|
| TIM2_CR1 | 0x40000000 | APB1 |
| USART2_SR | 0x40004400 | APB1 |
| USART1_SR | 0x40011000 | APB2 |
| SYSCFG_MEMRMP | 0x40013800 | APB2 |
| EXTI_IMR | 0x40013C00 | APB2 |
| GPIOA_MODER | 0x40020000 | AHB1 |
| RCC_CR | 0x40023800 | AHB1 |

**(c)** O USART1 e o SYSCFG estão no APB2, então o bit de clock de ambos fica no **RCC_APB2ENR** (USART1EN no bit 4 e SYSCFGEN no bit 14). O barramento ajuda a responder porque o RCC organiza os bits de habilitação por barramento: há um registrador de habilitação para cada barramento (AHB1ENR, APB1ENR, APB2ENR), e cada periférico tem o seu bit no registrador do barramento a que está ligado. Sabendo o barramento pelo endereço, já se sabe em qual registrador procurar. (O EXTI, embora esteja no APB2, não tem bit próprio; para configurar a origem das linhas de interrupção, usa-se o SYSCFG.)

**(d)** Não. O SysTick não pertence a nenhum desses barramentos: ele faz parte do núcleo Cortex-M4 e fica no Private Peripheral Bus do núcleo, na região de sistema. O endereço dele foi definido pela ARM, na arquitetura ARMv7-M, e é o mesmo em todos os Cortex-M de qualquer fabricante; o endereço do GPIOA foi definido pela ST, no projeto do STM32F411, e pode ser diferente em outros chips. O SysTick não precisa de um bit de habilitação no RCC porque o RCC só controla o clock dos periféricos da ST, ligados aos barramentos AHB e APB. O SysTick é alimentado diretamente pelo clock do processador (HCLK, ou HCLK/8 como referência), que está sempre ativo enquanto a CPU executa; por isso funciona com APB1ENR e APB2ENR em zero, e a sua habilitação é feita apenas pelo bit ENABLE do próprio SYST_CTRL.

# Parte B — SysTick e o clock

## P6. (a) Com o clock do processador em 16 MHz, qual valor de LOAD dá um tick de 1 ms? E de 10 ms? De 1 µs? (b) Qual é o maior período possível com CLKSOURCE = 1? E com CLKSOURCE = 0 (clock ÷ 8)? (c) Por que o driver rejeita reload = 0, e por que aceita reload = 16777216?

**(a)** O período é (LOAD + 1) ciclos, então LOAD = (frequência × período) − 1. Para 1 ms: 16.000.000 × 0,001 = 16.000 ciclos, **LOAD = 15999** (0x3E7F, como nos Dados 4). Para 10 ms: 160.000 ciclos, **LOAD = 159999**. Para 1 µs: 16 ciclos, **LOAD = 15** (possível, mas a CPU passaria quase todo o tempo entrando e saindo do handler, já que só a entrada e saída de uma exceção leva cerca de 24 ciclos).

**(b)** O LOAD tem 24 bits, então o maior período é 2²⁴ = 16.777.216 ciclos. Com CLKSOURCE = 1 (16 MHz): 16.777.216 / 16.000.000 = **1,048576 s** (cerca de 1,05 s). Com CLKSOURCE = 0 (clock ÷ 8 = 2 MHz): 16.777.216 / 2.000.000 = **8,388608 s** (cerca de 8,39 s).

**(c)** O driver recebe o número de ciclos do período (reload) e escreve reload − 1 no LOAD. Com reload = 0, a conta daria −1, que não é um período válido (como uint32_t, viraria 0xFFFFFFFF, que nem cabe em 24 bits); e um período de zero ciclos não faz sentido (com LOAD = 0, o SysTick nem gera interrupções). Já reload = 16777216 (2²⁴) é aceito porque reload − 1 = 16777215 = 0xFFFFFF, o maior valor que cabe nos 24 bits do LOAD, correspondendo ao maior período possível.

## P7. Decodifique SYST_CALIB = 0x40002904: TENMS (bits 23:0), SKEW (bit 30) e NOREF (bit 31). O TENMS deveria ser o valor de recarga para 10 ms. Calcule quantos ciclos há em 10 ms a 16 MHz e a 2 MHz (16 MHz ÷ 8). O valor de TENMS bate com algum deles? O que isso diz sobre usar TENMS como fonte de calibração neste projeto?

Separando os campos de 0x40002904: **NOREF** (bit 31) = 0, ou seja, o clock de referência existe (CLKSOURCE = 0 pode ser usado); **SKEW** (bit 30) = 1, ou seja, o valor de TENMS não é exato para 10 ms; e **TENMS** (bits 23:0) = 0x002904 = **10500**. Em 10 ms a 16 MHz há 160.000 ciclos, e a 2 MHz há 20.000 ciclos. O TENMS (10500) não bate com nenhum dos dois. Isso mostra que o valor gravado pela ST não corresponde à configuração deste projeto (ele foi definido para outra frequência de referência), e o próprio bit SKEW avisa que ele não é exato. Portanto, o TENMS não serve como fonte de calibração aqui: o valor de recarga deve ser calculado a partir da frequência real do clock do sistema (BOARD_SYSCLK_HZ), e não lido do SYST_CALIB.

## P8. SYST_CTRL leu 0x00010007, e não 0x00000007. Qual bit extra está ligado e o que ele significa? Esse bit tem um comportamento especial na leitura: qual? Por que isso atrapalha quem usa if (CTRL == 7)?

Os bits 2:0 (0x7) são CLKSOURCE, TICKINT e ENABLE, todos em 1. O bit extra é o bit 16 (0x00010000), o **COUNTFLAG**, que indica que o contador chegou a zero desde a última vez que o registrador foi lido. Ele tem um comportamento especial: é zerado automaticamente quando o SYST_CTRL é lido (e também quando o SYST_CVR é escrito), ou seja, a própria leitura altera o registrador. Por isso, um teste como if (CTRL == 7) é instável: o resultado depende de o contador ter passado por zero desde a última leitura, então às vezes o valor lido é 0x00000007 e às vezes 0x00010007, e a comparação falha aleatoriamente mesmo com o SysTick configurado corretamente. Além disso, a leitura feita pela comparação apaga o COUNTFLAG, o que pode atrapalhar outra parte do código que dependa dele. O correto é testar só os bits de interesse com uma máscara, como if ((CTRL & 0x7) == 0x7).

## P9. (a) Pelos Dados 5, a razão ticks / ms é 0,9636. Qual é a frequência real do clock em MHz e o erro percentual em relação a 16 MHz? (b) Quanto tempo real dura delay(1000) nessa placa? (c) O que esse erro faz com o millis() depois de uma hora de funcionamento? (d) Esse erro vem do clock ou do SysTick? Se o seu millis() der um valor diferente numa outra placa, o seu código está errado?

**(a)** Como o LOAD foi calculado para 16 MHz, a razão entre ticks contados e milissegundos reais é a razão entre a frequência real e a nominal: f = 16 MHz × 0,9636 = **15,418 MHz** (cerca de 15,42 MHz). O erro é (0,9636 − 1) × 100 = **−3,64%**: o clock está 3,64% mais lento que o nominal.

**(b)** O delay(1000) espera 1000 ticks, e cada tick dura 1 / 0,9636 ≈ 1,0378 ms reais. Logo, dura cerca de 1000 / 0,9636 ≈ **1037,8 ms**, ou seja, cerca de 38 ms a mais.

**(c)** Em uma hora (3.600.000 ms reais), o millis() conta 3.600.000 × 0,9636 = 3.468.960 ms. Ele fica atrasado em cerca de **131.040 ms, ou seja, pouco mais de 2 minutos e 11 segundos** por hora, e o erro continua crescendo com o tempo (é uma deriva, não um jitter).

**(d)** O erro vem do clock, não do SysTick. O SysTick conta corretamente os ciclos que recebe (LOAD + 1 = 16000 por tick); o problema é que o HSI, um oscilador RC interno, não está exatamente em 16 MHz. A frequência do HSI varia de chip para chip, com a temperatura e com a tensão (o datasheet especifica cerca de ±1% calibrado de fábrica a 25 °C, e mais em toda a faixa de temperatura; esta placa ficou fora disso). Se o millis() der um valor diferente numa outra placa, o código não está errado: é a diferença entre os osciladores de cada chip. Para ter um tempo preciso, a solução é usar o cristal externo HSE da placa (25 MHz na Blackpill), com o PLL, ou ajustar o HSITRIM para corrigir a frequência do HSI.

# Parte C — GPIO

## P10. O LED da placa está no PC13 e é ativo em nível baixo. Quais valores escrever no GPIOC_BSRR para (a) acender, (b) apagar? Mostre as constantes em hexadecimal e explique por que o BSRR tem 32 bits mas só controla 16 pinos.

**(a)** Para acender, o pino precisa ir a nível baixo (0), ou seja, é preciso usar o bit de reset do PC13, que fica na metade alta do BSRR: bit 16 + 13 = 29, valor **0x20000000** (1 << 29).

**(b)** Para apagar, o pino precisa ir a nível alto (1), usando o bit de set do PC13, na metade baixa: bit 13, valor **0x00002000** (1 << 13).

O BSRR (Bit Set/Reset Register) tem 32 bits porque precisa de dois bits para cada um dos 16 pinos da porta: os bits 15:0 (BSy) colocam o pino correspondente em 1, e os bits 31:16 (BRy) colocam o pino correspondente em 0. Escrever 0 em qualquer bit não faz nada, então uma escrita afeta só os pinos cujos bits foram escritos com 1, sem precisar ler o estado atual da porta. Se os bits de set e reset do mesmo pino forem escritos ao mesmo tempo, o set tem prioridade. É um registrador somente de escrita.

## P11. O driver de GPIO deste projeto escreve no BSRR em vez de ler o ODR, alterar o bit e gravar de volta. (a) Qual é a vantagem? (b) Descreva um cenário, com o main e uma interrupção, em que a versão com ODR perde uma atualização. (c) Por que o BSRR não tem esse problema?

**(a)** A escrita no BSRR é atômica: uma única instrução de escrita altera só o pino desejado, sem precisar ler o registrador nem preservar os outros bits. Além de evitar condições de corrida com interrupções, é mais rápida (uma instrução de store em vez de leitura, operação e escrita) e não exige desabilitar interrupções.

**(b)** Suponha que o main acende um LED no PC13 com GPIOC_ODR &= ~(1 << 13), e uma interrupção de timer alterna um sinal no PC14 com GPIOC_ODR ^= (1 << 14). O main lê o ODR, com o PC14 em 0. Antes de o main escrever, a interrupção chega, lê o ODR, liga o PC14 e escreve de volta. Ao retornar, o main termina a operação escrevendo o valor que tinha lido antes, com o PC13 em 0 mas com o PC14 também em 0. A alteração feita pela interrupção se perdeu: o PC14 voltou a 0 sem que ninguém tenha pedido.

**(c)** Com o BSRR não existe a leitura no meio do caminho: o main escreve apenas (1 << 29) para colocar o PC13 em 0, e essa escrita não toca no bit do PC14. A interrupção, do mesmo modo, escreve só o bit do seu pino. Como cada escrita é uma única operação no barramento e os bits com 0 não alteram nada, a ordem em que o main e a interrupção escrevem não importa, e nenhuma atualização se perde.

## P12. No GPIOA_MODER com clock ligado, o valor 0xA8000000 aparece. Quais pinos estão em que modo? (Dica: dois bits por pino, 10 = função alternativa; o depurador usa PA13 e PA14 (SWD) e o PA15 (JTAG).) O que acontece se o seu programa reconfigurar PA13 ou PA14 como saída?

Em binário, os bits mais altos de 0xA8000000 são 1010 1000 0000..., e cada pino usa 2 bits (pino n nos bits 2n+1:2n). Os bits 31:30 = 10: **PA15 em função alternativa** (JTDI, do JTAG). Os bits 29:28 = 10: **PA14 em função alternativa** (SWCLK). Os bits 27:26 = 10: **PA13 em função alternativa** (SWDIO). Todos os outros bits são 0, então **PA0 a PA12 estão em modo de entrada** (00). Esse é o valor de reset do GPIOA_MODER, configurado assim para que o depurador funcione desde o reset. Se o programa reconfigurar o PA13 ou o PA14 como saída (ou entrada comum), esses pinos deixam de ser conectados ao circuito de depuração, e a comunicação SWD com o ST-LINK é cortada: o depurador perde a conexão, não é possível parar o processador, colocar breakpoints nem regravar a placa normalmente. Para recuperar, é preciso conectar com o processador segurado em reset ("connect under reset", usando o pino NRST) ou entrar no bootloader da ST com o BOOT0 e apagar a Flash, antes que o programa reconfigure os pinos de novo.
