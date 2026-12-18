# Lista de exercícios — Arquitetura Cortex-M: exceções, pilha e prioridades

Dados usados em várias questões (firmware do lab-13, compilado com o arm-none-eabi-gcc do README):

```
Primeiras 16 palavras do binario (tabela de vetores), endereco 0x08000000:

08000000: 20020000 08000055 080000d9 080000d9
08000010: 080000d9 080000d9 080000d9 00000000
08000020: 00000000 00000000 00000000 080000d9
08000030: 080000d9 00000000 080000d9 0800058d

Enderecos de simbolos (arm-none-eabi-nm):
08000054 T reset_handler        080000d8 T default_handler
0800058c T systick_handler      08000162 T delay

CPUID  (0xE000ED00) = 0x410FC241
VTOR   (0xE000ED08) = 0x00000000
```

# Parte A — O núcleo e a tabela de vetores

## A1. Decodifique o CPUID = 0x410FC241: implementador, variante, arquitetura, número da parte e revisão. Que núcleo é esse? O que significa "r0p1"?

Separando os campos do registrador CPUID: bits 31:24 (implementador) = 0x41, que é o código ASCII da letra "A", indicando a ARM; bits 23:20 (variante) = 0x0; bits 19:16 (arquitetura) = 0xF, valor fixo usado pelos núcleos ARMv7-M; bits 15:4 (número da parte) = 0xC24, que identifica o Cortex-M4; e bits 3:0 (revisão) = 0x1. Portanto é um Cortex-M4 da ARM. "r0p1" é a notação da ARM para a versão do núcleo: "r" seguido da variante (r0 = revisão maior 0) e "p" seguido da revisão (p1 = patch 1), ou seja, Cortex-M4 r0p1. Essa versão importa porque as erratas (bugs conhecidos do núcleo) são documentadas por revisão.

## A2. O Cortex-M tem dois modos de operação (Thread e Handler) e dois ponteiros de pilha (MSP e PSP). (a) Em que modo o main() executa? E uma rotina de interrupção? (b) Qual pilha está em uso logo depois do reset? (c) Por que um sistema com RTOS costuma usar uma pilha para as interrupções e outra para cada tarefa?

**(a)** O main() executa em Thread Mode (o modo do código "normal", privilegiado após o reset), e uma rotina de interrupção executa em Handler Mode, que é sempre privilegiado.

**(b)** Logo depois do reset, a pilha em uso é a MSP (Main Stack Pointer), cujo valor inicial o hardware lê da primeira palavra da tabela de vetores.

**(c)** Num RTOS, cada tarefa tem sua própria pilha, apontada pelo PSP, e o kernel e as interrupções usam a pilha principal, apontada pelo MSP (o Handler Mode usa sempre o MSP). Assim, a troca de contexto se resume a salvar os registradores na pilha da tarefa atual e trocar o valor do PSP; as pilhas das tarefas não precisam reservar espaço para o pior caso de interrupções aninhadas, que ficam todas na pilha do MSP, o que economiza RAM; e há isolamento, já que um estouro de pilha numa tarefa não corrompe a pilha do kernel e das interrupções.

## A3. Na tabela de vetores, a palavra de índice 0 não é um endereço de código. O que ela é? Qual é o seu valor na tabela acima, e de onde o startup.c tira esse número?

A palavra de índice 0 é o valor inicial do Stack Pointer (MSP), que o hardware carrega no reset, antes de executar qualquer instrução. Na tabela acima ela vale 0x20020000. O startup.c obtém esse número da constante STACK_START, definida como o fim da SRAM: SRAM_START (0x20000000) + SRAM_SIZE (128 KB = 0x20000) = 0x20020000. Esse é o primeiro endereço depois da SRAM; como a pilha do Cortex-M decrementa o SP antes de cada gravação, o primeiro dado empilhado fica em 0x2001FFFC, dentro da SRAM.

## A4. O índice 1 da tabela vale 0x08000055, mas o símbolo reset_handler está em 0x08000054. Explique a diferença. O que aconteceria se a tabela guardasse 0x08000054?

A diferença de 1 é o bit 0 do endereço, que indica o estado Thumb. Como as instruções ficam sempre em endereços pares, o bit 0 não é usado para o endereço em si: quando um endereço é carregado no PC a partir da tabela de vetores (ou por BX/BLX), o bit 0 é copiado para o bit T do EPSR e zerado antes da busca. O Cortex-M só executa Thumb, então todo endereço de código na tabela precisa ter o bit 0 igual a 1, e o linker soma esse 1 automaticamente ao guardar o endereço de uma função Thumb. Se a tabela guardasse 0x08000054, o bit T ficaria em 0, o que equivale a pedir o estado ARM, que o Cortex-M não tem; ao tentar executar a primeira instrução, o processador geraria uma falha de estado inválido (INVSTATE). Como isso acontece logo no reset, a falha escala para HardFault e o firmware nem chega a iniciar.

## A5. Complete a tabela abaixo usando o dump (índice = posição da palavra; offset = 4 × índice). Por que tantas entradas têm o mesmo valor? Para quais entradas o valor é 0, e por quê?

| Índice | Offset | Exceção | Valor no dump | Aponta para |
|---|---|---|---|---|
| 1 | 0x04 | Reset | 0x08000055 | reset_handler (0x08000054) |
| 2 | 0x08 | NMI | 0x080000d9 | default_handler (0x080000d8) |
| 3 | 0x0C | HardFault | 0x080000d9 | default_handler (0x080000d8) |
| 11 | 0x2C | SVCall | 0x080000d9 | default_handler (0x080000d8) |
| 14 | 0x38 | PendSV | 0x080000d9 | default_handler (0x080000d8) |
| 15 | 0x3C | SysTick | 0x0800058d | systick_handler (0x0800058c) |

Muitas entradas têm o mesmo valor (0x080000d9) porque, no startup.c, os tratadores que o programa não implementa (nmi_handler, hardfault_handler, memmanage_handler, busfault_handler, usagefault_handler, svc_handler, debugmon_handler, pendsv_handler) são declarados como apelidos fracos (weak, alias) do default_handler. Como nenhum arquivo define uma versão própria deles, todos resolvem para o mesmo endereço, o do default_handler, mais o bit Thumb. As entradas com valor 0 são as de índice 7, 8, 9, 10 e 13 (offsets 0x1C, 0x20, 0x24, 0x28 e 0x34), que são posições reservadas pela arquitetura ARMv7-M, sem nenhuma exceção associada. Elas precisam existir na tabela, com 0, para que as entradas seguintes fiquem nos índices corretos.

## A6. O índice 15 (SysTick) guarda 0x0800058d, e systick_handler está em 0x0800058c. Antes de você escrever o handler do SysTick, essa entrada guardava 0x080000d9. Explique o mecanismo que fez a troca acontecer sem alterar o startup.c (palavras-chave: weak, alias, símbolo forte).

No startup.c, o systick_handler é declarado com `__attribute__((weak, alias("default_handler")))`. O alias faz o nome systick_handler ser outro nome para o mesmo endereço do default_handler, e o weak torna essa definição fraca, ou seja, uma definição "padrão" que pode ser substituída. A tabela de vetores guarda (uint32_t)systick_handler, e não diretamente o default_handler. Enquanto nenhum outro arquivo definia systick_handler, o linker usava a definição fraca, e a entrada valia 0x080000d9. Quando o handler foi escrito em outro arquivo, como uma função comum (void systick_handler(void) { ... }), ela passou a ser uma definição forte do mesmo símbolo. Na ligação, a regra é que uma definição forte prevalece sobre uma fraca, sem erro de duplicidade; então o linker resolveu systick_handler para o endereço da nova função (0x0800058c) e a tabela, que referencia esse símbolo, passou a guardar 0x0800058d (com o bit Thumb). Por isso a troca aconteceu sem nenhuma alteração no startup.c.

## A7. VTOR = 0 mas o firmware está gravado em 0x08000000. Como a CPU encontra a tabela? (Dica: leia o comentário do startup.c sobre o espelhamento da FLASH.) Para que serve o registrador VTOR e o que seria preciso fazer para colocar a tabela na SRAM?

Com o pino BOOT0 em 0, o STM32 espelha (faz o alias) da Flash principal no endereço 0x00000000: ler 0x00000000 é o mesmo que ler 0x08000000. Como o VTOR vale 0, a CPU procura a tabela em 0x00000000 e, por causa do espelhamento, encontra a tabela que foi gravada no início da Flash. O VTOR (Vector Table Offset Register) indica o endereço base da tabela de vetores usado pelo processador para encontrar os tratadores das exceções. Ele permite mudar a tabela de lugar em tempo de execução, o que é usado, por exemplo, por bootloaders, que saltam para uma aplicação gravada mais adiante na Flash e apontam o VTOR para a tabela dela, ou para trocar tratadores dinamicamente. Para colocar a tabela na SRAM, seria preciso reservar uma área de SRAM com o alinhamento exigido (a base precisa ser alinhada a uma potência de 2 maior ou igual ao tamanho da tabela; para as 102 entradas do STM32F411, 512 bytes), copiar a tabela da Flash para essa área (ou montá-la), alterar as entradas desejadas e então escrever o endereço da área no VTOR (SCB->VTOR = endereço), seguido de DSB e ISB. Outra opção seria fazer o boot pela SRAM com BOOT0 = 1 e BOOT1 = 1, que espelha a SRAM em 0x00000000, ou remapear a memória pelo registrador SYSCFG_MEMRMP.

## A8. Sobre a ordem dos bytes. O objdump -s -j .isr_vectors mostra os bytes na ordem em que estão na memória, em grupos de 4. Os dois primeiros grupos da tabela deste lab são: `8000000 00000220 55000008`. (a) Que valores de 32 bits são esses dois grupos (o SP inicial e o endereço do reset)? (b) O que quer dizer little-endian? Em que endereço fica cada byte da palavra do SP? (c) Por que o xxd -e e o mdw do OpenOCD mostram 20020000 para esse mesmo conteúdo? (d) Cite uma situação em C em que a ordem dos bytes aparece.

**(a)** O primeiro grupo, com os bytes 00 00 02 20, é a palavra 0x20020000 (o SP inicial), e o segundo, com os bytes 55 00 00 08, é a palavra 0x08000055 (o endereço do reset_handler com o bit Thumb). Para ler cada palavra, inverte-se a ordem dos bytes do grupo.

**(b)** Little-endian significa que o byte menos significativo de uma palavra fica no endereço mais baixo, e o mais significativo no endereço mais alto. Para a palavra 0x20020000 em 0x08000000: o byte 0x00 (bits 7:0) fica em 0x08000000, o byte 0x00 (bits 15:8) em 0x08000001, o byte 0x02 (bits 23:16) em 0x08000002 e o byte 0x20 (bits 31:24) em 0x08000003. O Cortex-M usa little-endian por padrão.

**(c)** O objdump -s mostra os bytes crus, na ordem dos endereços. Já o xxd -e (que agrupa os bytes como palavras little-endian) e o comando mdw (memory display word) do OpenOCD leem 4 bytes e os interpretam como uma palavra de 32 bits na ordem little-endian, exibindo o valor numérico já montado, 0x20020000. É o mesmo conteúdo na memória, visto byte a byte ou como palavra.

**(d)** A ordem dos bytes aparece quando se acessa um mesmo dado com tipos de tamanhos diferentes, por exemplo com um ponteiro uint8_t * apontando para um uint32_t (uint32_t x = 0x12345678; uint8_t *p = (uint8_t *)&x; p[0] vale 0x78 no ARM e no x86), ou com uma union de uint32_t e uint8_t[4]. Também aparece ao enviar ou receber dados binários por comunicação serial ou rede (protocolos de rede usam big-endian, e por isso existem funções como htonl), ao gravar e ler arquivos binários entre sistemas diferentes, e ao copiar uma estrutura para um buffer de bytes com memcpy.

# Parte B — O que acontece quando uma interrupção chega

## B1. Dentro do systick_handler, parado na primeira instrução, o gdb mostrou o que está abaixo. Quem escreveu as 8 palavras a partir de sp: o seu código ou a CPU? Em que ordem elas aparecem? Identifique r0, r1, r2, r3, r12, lr, pc e xPSR empilhados.

```
pc   0x0800058c      sp   0x2001ffa0      lr   0xfffffff9

0x2001ffa0:  0x00000000  0x00000000  0x000001f5  0x00000000
0x2001ffb0:  0x00000000  0x0800015d  0x08000188  0x21000000
```

Quem escreveu foi a CPU: o gdb parou na primeira instrução do handler, antes de qualquer código dele executar, e mesmo assim as 8 palavras já estavam na pilha. É o empilhamento automático (stacking) que o hardware do Cortex-M faz ao entrar numa exceção. Elas aparecem, do endereço mais baixo (o atual sp) para o mais alto, na ordem r0, r1, r2, r3, r12, lr, pc e xPSR:

| Endereço | Registrador | Valor |
|---|---|---|
| 0x2001ffa0 | r0 | 0x00000000 |
| 0x2001ffa4 | r1 | 0x00000000 |
| 0x2001ffa8 | r2 | 0x000001f5 |
| 0x2001ffac | r3 | 0x00000000 |
| 0x2001ffb0 | r12 | 0x00000000 |
| 0x2001ffb4 | lr | 0x0800015d |
| 0x2001ffb8 | pc | 0x08000188 |
| 0x2001ffbc | xPSR | 0x21000000 |

## B2. O pc empilhado é 0x08000188; a tabela de símbolos (nm) mostra que delay começa em 0x08000162. (a) Quantos bytes depois do início de delay está esse ponto? (b) Esse endereço é o da instrução que a CPU já executou ou o da que ainda vai executar? (c) O que acontecerá quando o handler terminar?

**(a)** 0x08000188 − 0x08000162 = 0x26 = 38 bytes depois do início de delay.

**(b)** É o endereço da instrução que a CPU ainda vai executar. O pc empilhado é o endereço de retorno: a instrução que estava em andamento (ou a anterior) já foi concluída, e a de 0x08000188 é a próxima.

**(c)** Quando o handler terminar com o retorno de exceção, a CPU desempilha as 8 palavras, restaurando r0–r3, r12, lr e xPSR, carrega 0x08000188 no pc e continua a execução do delay exatamente nesse ponto, como se nada tivesse acontecido.

## B3. O r2 empilhado vale 0x1f5. (a) Converta para decimal. (b) O programa estava dentro de delay(500). Que relação tem esse número com o 500? (Dica: releia o delay() que você escreveu no passo 4.)

**(a)** 0x1f5 = 1 × 256 + 15 × 16 + 5 = **501**.

**(b)** 501 é o tempo de espera, em ticks, que o delay(500) calculou: o valor pedido mais 1. O delay() acrescenta 1 tick para garantir uma espera de pelo menos 500 ms completos, porque a chamada pode acontecer no meio de um tick e o primeiro incremento de g_ticks pode chegar logo em seguida. Esse valor fica guardado na variável local de espera (wait, em [r7, #12]) e era carregado em r2 a cada volta do laço para comparar com o tempo decorrido.

## B4. lr = 0xFFFFFFF9 dentro do handler. Isso não é um endereço de código. (a) Como se chama esse valor? (b) O que a CPU faz quando o handler executa bx lr com ele? (c) Os valores possíveis incluem 0xFFFFFFF1, 0xFFFFFFF9 e 0xFFFFFFFD: o que cada um escolhe na volta?

**(a)** É o valor EXC_RETURN, que a CPU coloca no lr ao entrar numa exceção.

**(b)** Ao executar bx lr (ou um pop que carregue esse valor no pc), a CPU reconhece que o endereço pertence à faixa reservada 0xFFFFFFxx e, em vez de saltar para ele, faz o retorno de exceção: desempilha as 8 palavras da pilha indicada, restaura os registradores e o xPSR, volta para o modo indicado e continua no pc desempilhado.

**(c)** 0xFFFFFFF1 retorna para o Handler Mode usando o MSP (volta para outra exceção que tinha sido interrompida, no caso de interrupções aninhadas); 0xFFFFFFF9 retorna para o Thread Mode usando o MSP (o caso deste firmware, sem RTOS); 0xFFFFFFFD retorna para o Thread Mode usando o PSP (o caso das tarefas de um RTOS). Com a FPU ativa e contexto de ponto flutuante empilhado, os valores equivalentes são 0xFFFFFFE1, 0xFFFFFFE9 e 0xFFFFFFED.

## B5. Dentro do handler, $xPSR = 0x2100000f; o xPSR empilhado era 0x21000000. (a) O que é o campo IPSR (bits 8:0) e por que vale 15 dentro do handler e 0 antes? (b) O bit 24 (T) está ligado nos dois valores: por quê é obrigatório no Cortex-M?

**(a)** O IPSR (Interrupt Program Status Register) guarda o número da exceção que está sendo tratada no momento. Vale 15 dentro do handler porque o SysTick é a exceção número 15, e vale 0 antes porque o processador estava em Thread Mode, executando o código normal, sem nenhuma exceção ativa. O valor 0x21000000 também mostra o bit 29 (C, carry) ligado, resultado da última comparação feita no laço do delay.

**(b)** O bit T indica o estado Thumb. O Cortex-M só executa instruções Thumb, então esse bit precisa estar sempre em 1; se ele for zerado (por exemplo, ao desviar para um endereço com bit 0 igual a 0, ou se o xPSR empilhado estiver corrompido), a próxima instrução gera uma falha de estado inválido (UsageFault/HardFault).

## B6. Quantos bytes de pilha uma única entrada em interrupção consome só com o quadro empilhado pela CPU? Se o handler de uma interrupção de baixa prioridade for interrompido por outra de alta, o que acontece com a pilha? Por que o ASSERT de pilha mínima do linker script existe?

O quadro básico tem 8 palavras de 4 bytes, ou seja, 32 bytes (podendo ter mais 4 bytes de alinhamento, já que a pilha é alinhada a 8 bytes na entrada, e 104 bytes se o contexto da FPU for empilhado). Se o handler de baixa prioridade for interrompido por outro de alta, um novo quadro é empilhado sobre o anterior, na mesma pilha (MSP), além do espaço que o próprio código de cada handler usa para variáveis locais e registradores salvos. Cada nível de aninhamento consome mais pilha, e no pior caso todas as interrupções de prioridades diferentes podem estar aninhadas ao mesmo tempo. Como não há proteção de hardware nem sistema operacional, um estouro de pilha sobrescreve silenciosamente as variáveis da .bss e da .data que ficam abaixo dela. O ASSERT do linker script existe para verificar, na hora da ligação, se depois das variáveis ainda sobra na RAM pelo menos o espaço mínimo reservado para a pilha; se não sobrar, a ligação falha com uma mensagem, em vez de o problema aparecer como um travamento aleatório em execução.

## B7. O handler systick_handler é uma função C comum (void systick_handler(void)), sem atributo especial. Isso não vale em todas as arquiteturas. O que o Cortex-M faz em hardware (empilhar e restaurar registradores, valor mágico em lr) que torna isso possível?

Pela convenção de chamada AAPCS, uma função C pode alterar livremente r0–r3, r12, lr e as flags do xPSR, mas precisa preservar r4–r11 e o sp. O Cortex-M, ao entrar na exceção, empilha automaticamente exatamente os registradores que uma função C pode destruir (r0–r3, r12, lr, pc e xPSR) e coloca no lr o valor EXC_RETURN. Assim, o handler pode ser compilado como uma função comum: se ele usar r4–r11, o próprio código gerado pelo compilador os salva e restaura, como em qualquer função; e quando ele "retorna" com bx lr, o valor EXC_RETURN no lr faz a CPU executar o retorno de exceção em hardware, desempilhando o quadro e voltando ao ponto interrompido. Em outras arquiteturas (como os ARM clássicos ou o AVR), o tratador precisa de um atributo especial (interrupt ou ISR) para que o compilador gere código extra que salva todos os registradores e usa uma instrução de retorno de interrupção diferente.

## B8 (desafio opcional, fora da prova). Disassembly do laço de espera de delay() e de millis(). (a) O lr empilhado vale 0x0800015d, que está dentro de millis (começa em 0x08000154), embora a CPU tenha sido interrompida em delay. Explique. (Dica: o que o lr guarda, e o que o pop {r7, pc} de millis faz ou não faz com ele. Por que o bit 0 do valor é 1?) (b) Que instrução carregou o 0x1f5 em r2, e por que r2 ainda o guardava quando a interrupção chegou, se a instrução em 0x188 escreve em r2?

```
delay():                                   millis():
 8000184: bl   8000154 <millis>             8000154: push {r7, lr}
 8000188: mov  r2, r0                       8000156: add  r7, sp, #0
 800018a: ldr  r3, [r7, #8]   ; start       8000158: bl   <armv7m_systick_gettick>
 800018c: subs r3, r2, r3                   800015c: mov  r3, r0
 800018e: ldr  r2, [r7, #12]  ; wait        800015e: mov  r0, r3
 8000190: cmp  r2, r3                       8000160: pop  {r7, pc}
 8000192: bhi.n 8000184
```

**(a)** O lr guarda o endereço de retorno da última instrução BL executada. A última foi o bl armv7m_systick_gettick em 0x08000158, dentro de millis, e o endereço de retorno dela é a instrução seguinte, 0x0800015c, mais o bit Thumb: 0x0800015d. Depois disso, millis terminou com pop {r7, pc}, que restaura o pc a partir da pilha (voltando para delay em 0x08000188) mas não altera o lr. Por isso o lr continuou com o valor antigo e foi empilhado assim quando a interrupção chegou em 0x08000188. O bit 0 é 1 porque a instrução BL grava no lr o endereço de retorno com o bit Thumb ligado, para que um retorno com bx lr continue no estado Thumb.

**(b)** O 0x1f5 foi carregado em r2 pela instrução ldr r2, [r7, #12] em 0x0800018e, que lê a variável wait (501) na volta anterior do laço. Depois disso vieram cmp e bhi, que voltaram para 0x08000184 e chamaram millis. As funções millis e armv7m_systick_gettick não usam r2, então ele ficou intacto. A interrupção chegou com o pc empilhado em 0x08000188, ou seja, antes de a instrução mov r2, r0 desse endereço ser executada; por isso r2 ainda guardava o valor de wait.

# Parte C — Prioridades e máscaras

## C1. Escrevendo 0xFFFFFFFF no registrador NVIC_IPR0 (0xE000E400), a leitura de volta deu 0xF0F0F0F0. (a) Quantos bits de prioridade o chip implementa? (b) Quantos níveis de prioridade isso dá? (c) Em qual parte do byte ficam os bits implementados?

**(a)** O IPR0 tem um byte de prioridade para cada uma das interrupções IRQ 0 a 3. Cada byte voltou como 0xF0, ou seja, só 4 bits aceitaram o valor 1: o chip implementa **4 bits** de prioridade.

**(b)** 2⁴ = **16 níveis** de prioridade (de 0 a 15).

**(c)** Nos **4 bits mais significativos** do byte (bits 7:4); os bits 3:0 não existem e sempre leem 0. Por isso a prioridade n é escrita como n << 4.

## C2. O mesmo teste em SHPR3 (0xE000ED20, que contém as prioridades de PendSV e SysTick) leu 0xF0F000F0. Em qual byte está a prioridade do SysTick? Antes do teste, o SHPR3 lia 0x00000000: o que isso diz sobre a prioridade do SysTick depois do reset? É a mais alta ou a mais baixa possível? Qual a regra: número menor é prioridade maior ou menor?

O SHPR3 tem um byte por exceção: bits 7:0 para a DebugMonitor (exceção 12), bits 15:8 reservados (exceção 13, que não existe, e por isso voltou 0x00), bits 23:16 para o PendSV (exceção 14) e bits 31:24 para o SysTick (exceção 15). Então a prioridade do SysTick está no byte mais significativo, bits 31:24. Como o registrador lia 0x00000000 antes do teste, depois do reset o SysTick tem prioridade 0, que é a mais alta entre as prioridades configuráveis (só Reset, NMI e HardFault, com prioridades fixas negativas, ficam acima). A regra no Cortex-M é que número menor significa prioridade maior (mais urgente).

## C3. Reset, NMI e HardFault têm prioridades fixas (-3, -2, -1). Por que elas não podem ser alteradas nem mascaradas pelo PRIMASK?

Porque elas tratam situações que o sistema precisa atender sempre, em qualquer estado. O Reset reinicia o processador e precisa funcionar mesmo com o software travado. A NMI é usada para eventos críticos de hardware (como falha do clock externo, detectada pelo CSS do STM32, ou um watchdog) e, por definição, não pode ser mascarada. A HardFault é o tratamento de último recurso para falhas graves (acesso inválido, instrução inválida, falha dentro de outra exceção); se ela pudesse ser bloqueada ou ter prioridade menor que outra interrupção, um erro dentro de um tratador poderia deixar o sistema sem nenhuma forma de reação. As prioridades negativas e fixas garantem que nenhum software, por erro ou por configuração, consiga impedir ou atrasar essas exceções, e o PRIMASK só bloqueia as exceções de prioridade configurável (0 ou mais). A HardFault só é bloqueada pelo FAULTMASK, e a NMI por nada.

## C4. Explique PRIMASK, FAULTMASK e BASEPRI: o que cada um bloqueia. Em qual situação seria útil BASEPRI em vez de PRIMASK?

O PRIMASK, quando em 1, bloqueia todas as exceções de prioridade configurável (interrupções, SysTick, PendSV, SVCall), deixando passar apenas Reset, NMI e HardFault; é o "desabilitar interrupções" global (instrução cpsid i). O FAULTMASK, quando em 1, eleva a prioridade atual para -1 e bloqueia também a HardFault, deixando passar apenas a NMI (e o Reset); é usado por tratadores de falha que precisam executar sem interrupção (cpsid f), e é zerado automaticamente ao sair de uma exceção. O BASEPRI bloqueia apenas as exceções com prioridade numericamente maior ou igual ao valor nele (as de prioridade igual ou menor), deixando passar as de prioridade mais alta; com valor 0, não bloqueia nada. O BASEPRI é útil quando se quer proteger uma seção crítica contra algumas interrupções sem atrasar as mais urgentes. Por exemplo, num controle de motor, a interrupção do PWM e da malha de corrente precisa ser atendida com latência mínima, enquanto o main e as interrupções de comunicação compartilham um buffer; com o BASEPRI se bloqueiam só as interrupções de comunicação durante o acesso ao buffer, sem afetar o controle do motor. É assim que o FreeRTOS faz suas seções críticas no Cortex-M (configMAX_SYSCALL_INTERRUPT_PRIORITY).

## C5. Duas interrupções: A com prioridade numérica 2 e B com prioridade numérica 5. (a) A chega durante o handler de B: o que acontece? (b) B chega durante o handler de A: o que acontece? (c) As duas chegam no mesmo instante com o processador ocioso: qual executa primeiro? (d) O que são "preemption priority" e "sub-priority", e por que "prioridade igual" muda a resposta?

**(a)** Como A tem número menor (2 < 5), ela é mais prioritária: o handler de B é interrompido (preempção), o contexto é empilhado, A é executada e, ao terminar, o handler de B continua de onde parou.

**(b)** B fica pendente: ela não pode interromper A, que é mais prioritária. Quando A termina, B é executada em seguida, normalmente por tail-chaining (sem desempilhar e empilhar de novo o contexto).

**(c)** A executa primeiro, por ter a maior prioridade (menor número); B fica pendente e é atendida logo depois.

**(d)** O campo de prioridade pode ser dividido em duas partes pelo campo PRIGROUP do registrador AIRCR. A prioridade de preempção (preemption priority, ou prioridade de grupo) decide se uma exceção pode interromper outra que está em execução: só uma prioridade de grupo estritamente maior (número menor) causa preempção. A subprioridade (sub-priority) não causa preempção: ela só decide qual exceção executa primeiro entre as que estão pendentes ao mesmo tempo com a mesma prioridade de grupo. "Prioridade igual" muda as respostas porque, com a mesma prioridade de grupo, nenhuma interrompe a outra: a que chegar durante o handler da outra fica esperando, mesmo que tenha subprioridade melhor. Se chegarem juntas, decide a subprioridade e, se esta também for igual, executa primeiro a de menor número de exceção (a de menor posição na tabela de vetores).

# Parte D — Programando com interrupções

## D1. Uma interrupção escreve g_pronto = 1 e o main espera com while (!g_pronto);. Compilado com -O2, o programa trava. Explique por quê, e como o volatile corrige.

Ao compilar o main, o compilador analisa só o fluxo daquela função e não sabe que uma interrupção pode alterar g_pronto a qualquer momento. Dentro do laço while (!g_pronto); nada modifica a variável, então, com -O2, ele conclui que o valor não muda durante o laço: lê g_pronto da memória uma única vez (ou mantém o valor num registrador) e transforma o laço num laço infinito que nunca mais consulta a memória. Quando a interrupção escreve 1 na variável, a memória muda, mas o main não vê a mudança e trava. Declarando volatile int g_pronto;, o compilador é obrigado a ler a variável da memória a cada verificação do laço e a não fazer suposições sobre o seu valor, então o main enxerga a escrita feita pela interrupção e sai do laço.

## D2. O contador g_ticks tem 32 bits e é lido pelo main em uma única instrução. Se fosse de 64 bits, a leitura em uma CPU de 32 bits levaria duas instruções. Descreva uma sequência de eventos em que o main leia um valor que nunca existiu (metade antiga, metade nova). Como evitar?

Suponha g_ticks = 0x00000000FFFFFFFF. O main lê primeiro a metade baixa e obtém 0xFFFFFFFF. Antes de ler a metade alta, chega a interrupção do SysTick, que incrementa o contador para 0x0000000100000000. Ao voltar, o main lê a metade alta, agora 0x00000001. O valor montado pelo main é 0x00000001FFFFFFFF, que nunca existiu: está cerca de 4,3 bilhões de ticks (quase 50 dias) à frente do valor real. (Com a ordem inversa de leitura, o erro seria para trás.) Para evitar, a leitura precisa ser atômica em relação à interrupção. Uma forma é desabilitar as interrupções durante a leitura (salvar o PRIMASK, cpsid i, ler as duas metades, restaurar o PRIMASK). Outra, sem desabilitar interrupções, é ler a parte alta, depois a baixa, depois a alta de novo, e repetir enquanto as duas leituras da parte alta forem diferentes, garantindo que não houve um incremento no meio.

## D3. Por que chamar delay() dentro de systick_handler travaria o sistema? (Pense na prioridade do SysTick e em quem incrementa g_ticks.)

O delay() espera em laço até que g_ticks avance o número de ticks pedido, e quem incrementa g_ticks é justamente o systick_handler. Se o delay for chamado dentro do systick_handler, o processador fica preso no laço dentro do handler. Para g_ticks avançar, seria preciso uma nova execução do systick_handler, mas uma exceção não pode interromper a si mesma nem ser interrompida por outra de mesma prioridade: a nova interrupção do SysTick só fica pendente, esperando o handler atual terminar. O handler atual, por sua vez, espera um incremento que nunca acontece. O resultado é um travamento (deadlock). Além disso, como o SysTick tem prioridade 0 depois do reset, todas as outras interrupções de prioridade menor também ficariam bloqueadas.

## D4. O handler do SysTick só incrementa um contador. Em que situações vale a pena fazer mais dentro da interrupção, e quando é melhor apenas sinalizar o main (por uma flag volatile) e deixar o trabalho para ele?

Vale a pena fazer o trabalho dentro da interrupção quando ele é curto e precisa acontecer com tempo preciso ou imediatamente: ler o dado de um periférico antes que o próximo o sobrescreva (por exemplo, guardar o byte recebido pela UART num buffer circular), limpar flags do periférico, atualizar a saída de uma malha de controle ou gerar uma forma de onda com temporização exata, atualizar contadores de tempo e acionar algo de segurança (desligar um motor ao detectar sobrecorrente). É melhor apenas sinalizar o main quando o trabalho é demorado ou pode esperar: processar uma mensagem inteira, fazer cálculos pesados ou com ponto flutuante, escrever num display, chamar funções que bloqueiam ou que não são reentrantes (como printf e malloc) ou que esperam por outras interrupções. Manter os handlers curtos reduz a latência das outras interrupções (principalmente as de prioridade igual ou menor), diminui o uso da pilha e evita problemas de concorrência; o trabalho pesado fica no main, que é interrompível.

## D5. modifyreg32() (leitura, máscara, escrita) não é atômica. Dê um cenário concreto em que uma interrupção modifica o mesmo registrador entre a leitura e a escrita e a alteração dela se perde. Cite duas formas de evitar (uma por hardware, uma por software).

Suponha que o main liga o LED do PA5 com modifyreg32(GPIOA_ODR, 0, 1 << 5), enquanto uma interrupção de timer alterna o PA6 no mesmo registrador. O main lê o GPIOA_ODR (com o PA6 em 0), e antes de escrever chega a interrupção, que lê o ODR, liga o PA6 e escreve de volta. Quando o main continua, ele escreve o valor que tinha lido, agora com o bit 5 ligado mas com o bit 6 em 0: a alteração feita pela interrupção se perde e o PA6 volta a 0. Por hardware, isso se evita usando registradores de acesso atômico: no GPIO do STM32, o BSRR permite ligar ou desligar pinos com uma única escrita que só afeta os bits indicados (putreg32(1 << 5, GPIOA_BSRR) liga o PA5 sem ler nem alterar o resto); o bit-banding do Cortex-M3/M4 também permite alterar um único bit com uma escrita. Por software, protege-se a sequência de leitura, modificação e escrita com uma seção crítica, desabilitando as interrupções (salvando o PRIMASK e usando cpsid i, ou usando BASEPRI) antes da leitura e restaurando depois da escrita; outra opção é usar as instruções exclusivas LDREX/STREX, repetindo a operação se ela tiver sido interrompida.

## D6. g_ticks é incrementado a cada 1 ms e tem 32 bits. Depois de quanto tempo millis() dá a volta? Por que a subtração sem sinal millis() - start continua correta nesse momento, e a comparação millis() < start + ms não?

O contador dá a volta depois de 2³² ms = 4.294.967.296 ms, cerca de 4.294.967 segundos, ou aproximadamente 49,7 dias. A subtração sem sinal continua correta porque a aritmética de unsigned em C é feita módulo 2³²: se start = 0xFFFFFF00 e, depois de passar pela volta, millis() = 0x00000100, então millis() − start = 0x00000100 − 0xFFFFFF00 = 0x200 (512) em aritmética de 32 bits, que é exatamente o tempo que passou, desde que o intervalo medido seja menor que 49,7 dias. Já em millis() < start + ms, a soma start + ms pode dar a volta e virar um número pequeno: com start = 0xFFFFFF00 e ms = 500, start + ms = 0x000000F4 (244); logo no início, millis() vale perto de 0xFFFFFF00, que não é menor que 244, e a espera termina imediatamente, sem esperar nada. No caso inverso, quando millis() dá a volta antes de start + ms, a comparação pode ficar verdadeira por quase 50 dias. Por isso, a forma correta é sempre comparar a diferença: (uint32_t)(millis() − start) < ms.

# Parte E — O SysTick

Dados medidos (firmware do lab-13):

```
SYST_RVR (recarga) = 0x00003E7F        SHPR3 (prioridade do SysTick, antes de configurar) = 0x00000000

Interrupcoes desabilitadas (PRIMASK = 1) por ~1100 ms, medidos pelo relogio do PC. O proprio firmware leu o
g_ticks imediatamente antes de mascarar e imediatamente depois de religar (nao e erro de leitura externa):
  g_ticks: 501 antes  ->  502 depois   (avancou 1; pelo relogio deveria ter avancado ~1060)
  depois de religar, um delay(100) terminou com g_ticks = 603: voltou a contar no ritmo normal, sem recuperar o tempo perdido

Escrever 0x1234 em SYST_CVR (com o SysTick parado) deixou CVR = 0x0

init que voce escreveu no passo 3:
  putreg32(0, ARMV7M_SYSTICK_CTRL);   putreg32(reload - 1, ARMV7M_SYSTICK_LOAD);
  putreg32(0, ARMV7M_SYSTICK_VAL);    g_ticks = 0;
  putreg32(CLKSOURCE | TICKINT | ENABLE, ARMV7M_SYSTICK_CTRL);
```

## S1. Que tipo de contador é o SysTick (largura e sentido da contagem)? Quais são seus quatro registradores e que exceção ele gera (número e posição na tabela de vetores)?

O SysTick é um contador decrescente (conta para baixo) de 24 bits, que faz parte do núcleo Cortex-M. Seus quatro registradores são: SYST_CSR (CTRL), de controle e estado, com os bits ENABLE (liga o contador), TICKINT (habilita a exceção), CLKSOURCE (escolhe o clock do processador ou um clock de referência) e COUNTFLAG (indica que o contador chegou a zero); SYST_RVR (LOAD), com o valor de recarga; SYST_CVR (VAL), com o valor atual da contagem; e SYST_CALIB, somente leitura, com informações de calibração (TENMS, SKEW e NOREF). Ele gera a exceção SysTick, número 15, que fica na posição 15 da tabela de vetores, no offset 0x3C.

## S2. Descreva o ciclo com ENABLE ligado: o que acontece quando o contador chega a zero? Quantos ciclos de clock dura um período se RVR = N - 1? Quando o COUNTFLAG sobe e o que o TICKINT muda?

Com ENABLE em 1, o CVR é decrementado de 1 a cada ciclo do clock escolhido. Quando chega a zero, no ciclo seguinte ele é recarregado automaticamente com o valor do RVR e continua contando, sem intervenção do software. Como a contagem vai de N − 1 até 0, passando por N valores, um período dura exatamente N ciclos de clock; por isso se escreve RVR = N − 1 (para 1 ms a 16 MHz, N = 16000 e RVR = 15999 = 0x3E7F, como nos dados). O COUNTFLAG sobe para 1 quando o contador passa de 1 para 0, e é zerado quando o CSR é lido ou quando o CVR é escrito. O TICKINT define se essa passagem por zero também gera a exceção SysTick: com TICKINT = 1, a exceção fica pendente e o handler é executado a cada período; com TICKINT = 0, o contador funciona do mesmo jeito, mas só o COUNTFLAG indica o fim de cada período, e o software precisa consultá-lo (polling).

## S3. Pelos Dados, com as interrupções mascaradas o g_ticks avançou só 1. (a) Por que? (Dica: quantos bits de pendência tem a exceção SysTick?) (b) O contador de hardware (CVR) também perdeu tempo? (c) O millis() volta a ficar certo depois que as interrupções são religadas? (d) Cite duas formas de não perder tempo.

**(a)** A exceção SysTick tem um único bit de pendência (PENDSTSET, no ICSR). Durante os cerca de 1100 ms com PRIMASK = 1, o contador chegou a zero cerca de 1060 vezes, mas cada vez apenas ligou o mesmo bit, que já estava ligado; o hardware não conta quantas vezes a exceção ficou pendente. Quando as interrupções foram religadas, o handler executou uma única vez, e o g_ticks avançou só 1.

**(b)** Não. O CVR continuou contando e recarregando normalmente durante todo o tempo, porque o PRIMASK só impede a execução do handler, não o funcionamento do contador. O que se perdeu foram as execuções do handler, ou seja, os incrementos de g_ticks.

**(c)** Não. Depois de religar, o g_ticks volta a contar no ritmo normal (o delay(100) terminou em 603, cerca de 100 ticks depois de 502), mas os cerca de 1060 ms perdidos não são recuperados: o millis() fica permanentemente atrasado em relação ao tempo real.

**(d)** Uma forma é manter as seções críticas curtas, bem menores que 1 ms, para que nunca haja mais de um tick pendente; ou, em vez de PRIMASK, usar BASEPRI para bloquear só as interrupções menos prioritárias, deixando o SysTick ativo. Outra forma é não depender da contagem de interrupções para medir o tempo: usar um timer de hardware de 32 bits com prescaler (como o TIM2) correndo livremente, ou o contador de ciclos DWT_CYCCNT, e calcular o tempo pela leitura do contador, que não para mesmo com as interrupções mascaradas.

## S4. A interrupção só começa a executar algumas dezenas de ciclos depois de o contador chegar a zero (latência). Isso faz o millis() atrasar cada vez mais? Explique a diferença entre jitter e deriva.

Não. A recarga do contador é feita pelo hardware no instante em que ele chega a zero, independentemente de quando o handler executa. Então o período entre as passagens por zero é sempre exatamente N ciclos, e a latência só desloca o momento em que cada incremento de g_ticks acontece, sem acumular. Se a latência variar (por exemplo, quando outra interrupção estiver executando), cada incremento acontece um pouco mais cedo ou mais tarde, mas o número total de ticks ao longo do tempo continua correto. Isso é o jitter: uma variação de curto prazo, limitada e que não se acumula, em torno do instante ideal de cada evento. A deriva (drift) é um erro que se acumula com o tempo, fazendo a contagem se afastar cada vez mais do tempo real, como aconteceria se o período fosse sempre um pouco maior ou menor que o ideal (por exemplo, por um clock com frequência diferente da nominal, ou se a recarga fosse feita por software no handler, somando a latência a cada período).

## S5. Depois do reset o SysTick tem prioridade 0 (SHPR3 = 0). (a) O que isso significa para o systick_handler frente às outras interrupções? (b) Por que um RTOS costuma pôr o SysTick na prioridade mais baixa, e o que isso custa na precisão do tempo? (c) Se o handler gastasse 500 us a cada 1 ms, qual seria o efeito?

**(a)** Prioridade 0 é a maior prioridade configurável: o systick_handler interrompe qualquer outra interrupção de prioridade 1 a 15 e só é bloqueado por outras de prioridade 0 (que ele também não interrompe) e pelas exceções fixas (Reset, NMI, HardFault). Enquanto ele executa, as outras interrupções esperam.

**(b)** No RTOS, o handler do SysTick é o tick do sistema operacional: ele atualiza os temporizadores das tarefas e pode pedir uma troca de contexto. Colocá-lo na prioridade mais baixa (junto com o PendSV, onde a troca de contexto é feita) garante que ele nunca atrase as interrupções de hardware, que são mais urgentes, e que a troca de contexto só aconteça quando nenhuma interrupção estiver em andamento, evitando trocar de tarefa no meio de um handler. O custo é o jitter: o tick pode ser atrasado enquanto outras interrupções executam, então o instante em que uma tarefa acorda fica menos preciso. Como a recarga é feita pelo hardware, não há deriva, a não ser que o atraso passe de um período inteiro e um tick seja perdido.

**(c)** O handler consumiria 50% do tempo da CPU, sobrando só metade para o main, que ficaria duas vezes mais lento. Como ele tem prioridade 0, todas as outras interrupções poderiam esperar até 500 µs para serem atendidas, o que pode causar perda de dados (como bytes da UART) e atrasos inaceitáveis. Qualquer aumento no tempo do handler, ou uma interrupção extra, poderia fazê-lo passar de 1 ms, e aí os ticks começariam a ser perdidos (já que há só um bit de pendência), com o millis() atrasando e o sistema ficando praticamente travado no handler.

## S6. É possível usar o SysTick sem interrupção (TICKINT = 0)? Descreva um delay() só com polling do COUNTFLAG. Qual a vantagem e quais as limitações (tamanho do contador e comportamento do COUNTFLAG na leitura)?

Sim. Com TICKINT = 0 e ENABLE = 1, o contador funciona normalmente e o COUNTFLAG indica cada passagem por zero, sem gerar exceção. Um delay() em milissegundos configura o SysTick para períodos de 1 ms e conta quantas vezes o COUNTFLAG subiu:

```c
void delay_polling(uint32_t ms)
{
  putreg32(0, SYST_CSR);                        /* para o contador */
  putreg32(16000 - 1, SYST_RVR);                /* 1 ms a 16 MHz */
  putreg32(0, SYST_CVR);                        /* zera CVR e COUNTFLAG */
  putreg32(SYST_CSR_CLKSOURCE | SYST_CSR_ENABLE, SYST_CSR);   /* sem TICKINT */

  while (ms > 0)
    {
      if (getreg32(SYST_CSR) & SYST_CSR_COUNTFLAG)   /* a leitura zera o flag */
        {
          ms--;
        }
    }

  putreg32(0, SYST_CSR);
}
```

As vantagens são a simplicidade, a ausência de handler, de variáveis compartilhadas e de questões de prioridade, e o fato de funcionar mesmo com as interrupções desabilitadas (útil no início da inicialização ou num bootloader). As limitações são: o contador tem só 24 bits, então um único período vai no máximo a 2²⁴ ciclos (cerca de 1,05 s a 16 MHz), e esperas maiores exigem contar vários períodos; a CPU fica ocupada no laço, sem fazer mais nada; não existe uma base de tempo contínua como o millis(); e o COUNTFLAG é zerado na leitura do CSR, então qualquer outra leitura do CSR (por outra parte do código, por uma interrupção ou até pelo depurador) "consome" a passagem por zero e faz o delay perder um período. Também não é possível usar o SysTick ao mesmo tempo para outra finalidade, como o tick de um RTOS.

## S7. Compare o SysTick com um timer de uso geral do STM32 (o TIM2): quem define cada um, capacidades e se precisa de bit no RCC. Para um RTOS que roda em chips de vários fabricantes, qual é a escolha natural para o tick? Por quê?

O SysTick é definido pela ARM, faz parte do núcleo Cortex-M e existe, igual, em todos os microcontroladores Cortex-M (M0+, M3, M4, M7...), no mesmo endereço (0xE000E010). É simples: um contador decrescente de 24 bits com recarga, sem prescaler (só a escolha entre o clock do processador e um clock de referência), sem saídas nem entradas, gerando uma única exceção; como está no núcleo, não precisa de bit de habilitação no RCC. O TIM2 é definido pela ST, é um periférico do STM32 no barramento APB1, com endereço e registradores específicos da ST. É bem mais completo: contador de 32 bits, crescente, decrescente ou centralizado, prescaler de 16 bits, quatro canais de captura e comparação, geração de PWM, modo de encoder, disparo de DMA e sincronização com outros timers. Precisa que o clock seja ligado no RCC (bit TIM2EN do RCC_APB1ENR) antes de ser usado. Para um RTOS que roda em chips de vários fabricantes, a escolha natural para o tick é o SysTick, porque ele existe em todos os Cortex-M, com os mesmos registradores e o mesmo endereço, e foi criado pela ARM exatamente para isso; assim, o código do porte do RTOS para Cortex-M funciona em qualquer fabricante sem alteração, e os timers do fabricante ficam livres para a aplicação.

## S8. No init dos Dados, por que se escreve em VAL antes de ligar o contador? O que a escrita faz (veja os Dados)? E por que CTRL recebe zero antes de tudo?

Depois do reset, o valor do CVR (VAL) é indefinido, e pode também ter sobrado de uma configuração anterior. Qualquer escrita no CVR, com qualquer valor, zera o contador e o COUNTFLAG: pelos Dados, escrever 0x1234 deixou CVR = 0, ou seja, não é possível carregar um valor arbitrário. Com o CVR em 0, quando o contador é ligado, ele é recarregado imediatamente com o valor do RVR, e o primeiro período já tem o tamanho correto (sem um primeiro tick com duração aleatória), além de não haver um COUNTFLAG antigo ligado. O CTRL recebe zero antes de tudo para desligar o contador e a exceção enquanto o SysTick é configurado: assim, nenhuma interrupção é gerada com valores parciais ou antigos de recarga, e o contador não fica contando durante a configuração. Só no final, com tudo pronto (recarga, contador zerado e g_ticks = 0), o CTRL recebe CLKSOURCE, TICKINT e ENABLE de uma vez.

# Parte F — Camadas e a API do Arduino

Dados: a estrutura do projeto ao fim do passo 4, o resultado de uma verificação e um programa.

```
main.c   app/src/blinky.c
hal/inc/arduino.h  hal/inc/hal_init.h   hal/src/delay.c  hal/src/init.c
armv7m/inc/armv7m.h  armv7m_nvic.h  armv7m_systick.h      armv7m/src/armv7m_systick.c
bsp/inc/board.h  (BOARD_SYSCLK_HZ = 16000000)             stm32/inc/..  stm32/src/..

$ grep -rnE '#include "(stm32|bsp|hal|app)' armv7m/
$                                  <- nenhuma linha

hal/src/delay.c inclui:   "armv7m_systick.h"  e  "arduino.h"
hal/src/init.c  inclui:   "armv7m_systick.h"  "board.h"  "hal_init.h"
```

```c
/* blink sem delay() */
static uint32_t ultimo = 0;
static int      aceso  = 0;

void loop(void)
{
  if ((uint32_t)(millis() - ultimo) >= 500)
    {
      ultimo += 500;
      aceso = !aceso;
      digitalWrite(0, aceso ? LOW : HIGH);
    }
}
```

## F1. (a) Para cada pasta (armv7m/, stm32/, bsp/, hal/, app/), diga de quem é o código: do núcleo ARM, do chip da ST, da placa, da API ou da aplicação. (b) O que a verificação com grep garante, e por que isso importa se amanhã você trocar o chip por outro Cortex-M4 de outro fabricante? (c) O delay.c inclui o armv7m_systick.h mas nenhum header do stm32/: a camada hal/ pode depender de armv7m/? E o contrário? Em qual camada fica a frequência de 16 MHz (BOARD_SYSCLK_HZ), e por que não em armv7m/?

**(a)** armv7m/ é o código do núcleo ARM (Cortex-M4, arquitetura ARMv7-M): NVIC, SysTick e registradores do núcleo. stm32/ é o código do chip da ST: registradores e drivers dos periféricos do STM32F411 (RCC, GPIO, USART). bsp/ (Board Support Package) é o código da placa: o que depende da Blackpill, como o pino do LED e a frequência de clock usada. hal/ é a API: a interface no estilo Arduino (millis, delay, digitalWrite, init). app/ é a aplicação: o blinky.c, que usa só a API.

**(b)** O grep procura, dentro de armv7m/, algum #include de cabeçalhos das camadas stm32, bsp, hal ou app, e não encontrou nenhum. Isso garante que o código do núcleo não depende de nada específico do chip, da placa, da API ou da aplicação. Se amanhã o chip for trocado por outro Cortex-M4 de outro fabricante (por exemplo, um NXP ou um Nordic), a pasta armv7m/ pode ser reaproveitada sem alteração, porque o NVIC e o SysTick são os mesmos em qualquer Cortex-M4; só as camadas stm32/ e bsp/ precisam ser reescritas.

**(c)** Sim, a hal/ pode depender da armv7m/: as dependências devem apontar sempre das camadas mais altas (mais próximas da aplicação) para as mais baixas (mais próximas do hardware), e a API usa os serviços do núcleo. O contrário não pode: se a armv7m/ dependesse da hal/, o código do núcleo ficaria preso a esta API e não poderia ser reaproveitado com outra, e ainda poderiam surgir dependências circulares. A frequência de 16 MHz (BOARD_SYSCLK_HZ) fica na camada bsp/ (board.h), porque ela não é uma propriedade do núcleo Cortex-M4: depende do chip (o STM32F411 começa no HSI de 16 MHz) e de como a placa é configurada (com o cristal de 25 MHz da Blackpill e o PLL, poderia ser 100 MHz). O mesmo núcleo pode rodar em frequências diferentes em placas diferentes, então colocar esse valor na armv7m/ amarraria o código do núcleo a uma placa específica.

## F2. Diga em que camada cada item deveria ficar, e por quê: millis(), delay(), armv7m_systick_init(), systick_handler, init() (a que configura o tick de 1 ms) e a conta BOARD_SYSCLK_HZ / 1000.

O millis() fica na hal/, porque faz parte da API do Arduino que a aplicação usa: ele apenas devolve o valor obtido do núcleo, com a semântica de milissegundos da API. O delay() também fica na hal/, pela mesma razão, e é implementado sobre o millis() (ou sobre a leitura de ticks), sem acessar o hardware. A armv7m_systick_init() fica na armv7m/, porque configura os registradores do SysTick, que pertencem ao núcleo e são iguais em qualquer Cortex-M; ela recebe o valor de recarga como parâmetro, sem saber a frequência da placa. O systick_handler fica na armv7m/ (no armv7m_systick.c), porque é o tratador da exceção do núcleo e é ele quem incrementa o contador de ticks interno dessa camada. O init() que configura o tick de 1 ms fica na hal/ (hal/src/init.c), porque é a inicialização da API, chamada antes do setup(), que junta o núcleo e a placa. A conta BOARD_SYSCLK_HZ / 1000 fica no init() da hal/, usando a constante que vem da bsp/: a hal/ sabe que a API trabalha em milissegundos (por isso o 1000), a bsp/ sabe a frequência da placa, e a armv7m/ só recebe o número de ciclos resultante.

## F3. O test_delay.c roda no PC, sem SysTick nem placa. (a) O que o teste substitui, e que propriedade da divisão em camadas torna isso possível? (b) Por que não seria possível se o delay() lesse o g_ticks ou o registrador VAL diretamente? (c) Cite duas coisas que esse teste não consegue provar (e que só a placa mostra).

**(a)** O teste substitui a fonte de tempo: no lugar da função do núcleo que devolve os ticks (armv7m_systick_gettick(), usada pelo millis()), ele liga ao delay() uma versão falsa (um stub ou mock) que devolve valores controlados pelo teste, por exemplo avançando o tempo a cada chamada ou simulando a volta do contador. Isso é possível porque a hal/ só depende da armv7m/ por meio de uma interface de função bem definida, sem acessar o hardware nem as variáveis internas da camada de baixo; basta compilar o delay.c no PC junto com outra implementação dessa interface.

**(b)** O g_ticks é uma variável static dentro do armv7m_systick.c, e só existe no firmware, atualizada por uma interrupção do Cortex-M; se o delay() a acessasse diretamente, o teste precisaria da definição real dela e de algo que a incrementasse, e não haveria um ponto para trocar a fonte de tempo. O registrador VAL fica no endereço 0xE000E018, que só existe no Cortex-M; no PC, ler esse endereço causaria uma falha de segmentação. Em ambos os casos o delay() ficaria preso ao hardware, sem uma interface que pudesse ser substituída no teste.

**(c)** O teste não prova que o tempo real está correto: que a frequência do clock é de fato 16 MHz e que o tick dura 1 ms (os Dados 5 da outra lista mostram um clock 3,6% mais lento na placa). Também não prova que a interrupção do SysTick realmente acontece e incrementa o contador (configuração do registrador, tabela de vetores, prioridade), nem os efeitos de concorrência e otimização no hardware real, como a necessidade do volatile, a atomicidade das leituras e a interação com outras interrupções e com interrupções mascaradas.

## F4. A API do Arduino declara unsigned long millis(void) e void delay(unsigned long ms); o nosso projeto declara uint32_t. (a) O que millis() promete (em que unidade, desde quando, o que acontece depois de ~49 dias)? (b) O que delay() promete, e o que a CPU faz enquanto ele espera? (c) Num PC Linux de 64 bits, unsigned long tem 64 bits. Que problema isso traria para o teste do delay() que roda no PC, e por que uint32_t resolve?

**(a)** O millis() promete devolver o número de milissegundos desde que o programa começou (desde a inicialização feita pelo init(), antes do setup()), como um inteiro sem sinal de 32 bits. Depois de 2³² ms, cerca de 49,7 dias, o valor dá a volta e recomeça do zero; por isso as comparações de tempo devem ser feitas com subtração sem sinal.

**(b)** O delay(ms) promete pausar a execução do programa por pelo menos ms milissegundos. Enquanto espera, a CPU fica num laço de espera ativa (busy-wait), consultando o millis() repetidamente sem fazer nenhum trabalho útil para o programa principal; as interrupções continuam sendo atendidas normalmente, inclusive a do SysTick, que faz o tempo avançar.

**(c)** No Arduino com AVR ou ARM, unsigned long tem 32 bits; num PC Linux de 64 bits, tem 64 bits. Se o delay() usasse unsigned long, o teste no PC faria as contas com 64 bits: a volta do contador só aconteceria depois de 2⁶⁴ ms, e um teste que simulasse a volta em 2³² (como no firmware) não reproduziria o comportamento real; a subtração millis() − start, que no firmware funciona módulo 2³², daria resultados diferentes no PC. O teste passaria no PC e o código poderia falhar na placa, ou vice-versa. Com uint32_t, o tamanho é exatamente 32 bits nas duas plataformas, e a aritmética, inclusive a volta do contador, é idêntica no PC e no microcontrolador, então o teste no PC realmente verifica o comportamento do firmware.

## F5. Pelo programa dos Dados (o padrão "blink sem delay()"): (a) Por que a condição é (uint32_t)(millis() - ultimo) >= 500 e não millis() >= ultimo + 500? O que acontece com a segunda versão quando o contador dá a volta? (b) O que a CPU pode fazer entre duas verificações que ela não pode fazer dentro de um delay(500)? (c) Qual é a diferença, a longo prazo, entre ultimo += 500 e ultimo = millis()? (d) Mesmo sem delay(), o que ainda atrasa o LED?

**(a)** A subtração sem sinal de 32 bits dá o tempo decorrido corretamente mesmo quando o contador dá a volta, porque a aritmética é módulo 2³². Na segunda versão, quando ultimo está perto de 2³², a soma ultimo + 500 dá a volta e vira um número pequeno; então millis() >= ultimo + 500 fica verdadeira imediatamente (o LED pisca várias vezes seguidas sem esperar) ou, se millis() já tiver dado a volta, falsa por quase 50 dias, e o LED para de piscar.

**(b)** Entre duas verificações, a função loop() retorna e o programa pode executar outras tarefas: ler botões e sensores, receber e responder mensagens pela serial, atualizar um display, controlar outros LEDs ou motores com períodos diferentes. Dentro de um delay(500), a CPU fica presa no laço de espera e o programa principal não faz mais nada por meio segundo (só as interrupções continuam).

**(c)** Com ultimo += 500, os instantes de troca ficam numa grade fixa (500, 1000, 1500 ms...): se uma verificação acontecer com atraso, o atraso não se acumula, porque a próxima troca continua marcada a partir do instante ideal, e a frequência média do pisca é exatamente 1 Hz ao longo de horas. Com ultimo = millis(), cada período começa a ser contado a partir do instante em que a troca realmente aconteceu, então qualquer atraso de verificação se soma ao período, e o pisca vai acumulando atraso (deriva) com o tempo. A desvantagem do += é que, se o loop ficar travado por muito tempo, ele "recupera" os períodos perdidos com várias trocas seguidas.

**(d)** O tempo de execução do resto do loop() (se outra tarefa demorar, a verificação acontece depois do instante ideal), a latência de interrupções e o tempo gasto em handlers, a resolução de 1 ms do millis() (a troca acontece no primeiro tick depois dos 500 ms), o jitter da interrupção do SysTick e, principalmente, o erro do clock: com o HSI da placa medido 3,6% mais lento, cada "500 ms" dura na verdade cerca de 519 ms reais.

## F6. Descreva, na ordem, o caminho de um tick até o blinky.c: hardware do SysTick, exceção, tabela de vetores, handler, variável, millis(), aplicação. Para cada etapa, diga em qual camada ela está. (a) Entre quais duas camadas só passa uma variável volatile, e quem escreve e quem lê? (b) Por que o g_ticks é static e só é lido por armv7m_systick_gettick()? Que problema teria a HAL declarar extern uint32_t g_ticks?

O caminho é: (1) o contador do SysTick chega a zero e recarrega, no hardware do núcleo Cortex-M, configurado pela camada armv7m/ (armv7m_systick_init(), chamada pelo init() da hal/ com o valor calculado a partir da bsp/); (2) o núcleo gera a exceção 15 (SysTick), mecanismo do núcleo, ligado à armv7m/; (3) o processador busca o endereço do tratador na tabela de vetores (g_vectors, no startup do chip, na camada stm32/), na posição 15; (4) executa o systick_handler, na armv7m/; (5) o handler incrementa a variável g_ticks, na armv7m/; (6) o millis(), na hal/, chama armv7m_systick_gettick() para ler os ticks e os devolve como milissegundos; (7) o blinky.c, na app/, chama millis() no loop() e decide quando trocar o LED.

**(a)** A variável volatile g_ticks é a única coisa que passa entre o contexto da interrupção e o contexto do programa: ela é escrita pelo systick_handler (executando em Handler Mode, a partir da exceção) e lida por armv7m_systick_gettick() (executando em Thread Mode, chamada pelo millis() da hal/). Ou seja, ela é a ponte entre a parte do tick dirigida pelo hardware (exceção e handler) e a função de leitura que a hal/ chama, ambas na camada armv7m/; do ponto de vista das camadas, o que chega à hal/ não é a variável, e sim a função de leitura.

**(b)** O g_ticks é static para ficar encapsulado: ele só é visível dentro do armv7m_systick.c, e o único modo de ler o tempo é a função armv7m_systick_gettick(). Isso esconde como o tempo é implementado (com uma variável, um timer de hardware ou outra fonte), permite mudar essa implementação sem afetar as camadas de cima, garante que ninguém de fora escreva na variável por engano, e concentra num só lugar os cuidados de concorrência (se o contador passasse a ter 64 bits, a leitura atômica seria feita só nessa função). É também o que permite trocar a fonte de tempo no teste do PC. Se a hal/ declarasse extern uint32_t g_ticks, ela passaria a depender de um detalhe interno da armv7m/: qualquer mudança no nome, no tipo ou na forma de contar o tempo quebraria a hal/; a hal/ poderia alterar o contador; o teste no PC não conseguiria substituir a fonte de tempo; e, se a declaração extern esquecesse o volatile, o compilador poderia otimizar as leituras e o delay() travaria.
