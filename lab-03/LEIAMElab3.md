# Lab 03 — Código de Inicialização e Linker Script

Ambiente utilizado: Ubuntu 24.04 no WSL2 e Arm GNU Toolchain 15.3.Rel1 (`arm-none-eabi-gcc` 15.3.1).

Como não participei da aula, parti do `embedded.c` do `lab-03` e usei como `startup.c` e `stm32f411-rom.ld` as versões do `lab-01` do repositório da disciplina, que correspondem ao resultado final da aula. Antes de começar, conferi que o projeto ligava e que a imagem estava como o README descreve:

```
$ arm-none-eabi-gcc -nostdlib -T stm32f411-rom.ld -Wl,-Map=embedded.map -Wl,--print-memory-usage startup.o embedded.o -o embedded.elf
Memory region         Used Size  Region Size  %age Used
           FLASH:         276 B       512 KB      0.05%
            SRAM:          12 B       128 KB      0.01%
$ od -A x -t x4 -N 8 embedded.bin
000000 20020000 08000041
000008
$ od -A x -t x4 -j 0x110 -N 4 embedded.bin
000110 0000000a
000114
```

O topo da pilha é `0x20020000`, o `reset_handler` está em `0x08000040` (com o bit Thumb, `0x08000041`) e o valor inicial de `g_a` (10) está gravado na Flash logo depois da `.text`, no deslocamento `0x110`.

---

## 1. Parte 1 — A tabela de vetores completa

**Previsão:** [ESCREVA AQUI A SUA PREVISÃO DE QUANTOS BYTES A .text IRIA CRESCER]

**Resultado.** Com o `startup.c` original, a `.text` tinha `0x110` = 272 bytes (os 276 B de Flash são esses 272 mais os 4 bytes do valor inicial de `g_a`, que fica logo depois, em `0x110`). Completei a tabela com as IRQ 0 a 85 da Table 37 do RM0383: acrescentei os protótipos `weak` com `alias("default_handler")` e as 86 posições em `g_vectors`, com `0` nas posições reservadas. Depois de ligar de novo:

```
$ arm-none-eabi-gcc -nostdlib -T stm32f411-rom.ld -Wl,-Map=embedded.map -Wl,--print-memory-usage startup.o embedded.o -o embedded.elf
Memory region         Used Size  Region Size  %age Used
           FLASH:         620 B       512 KB      0.12%
            SRAM:          12 B       128 KB      0.01%
$ arm-none-eabi-objdump -h embedded.elf
Idx Name          Size      VMA       LMA       File off  Algn
  0 .text         00000268  08000000  08000000  00001000  2**2
  1 .data         00000004  20000000  08000268  00002000  2**2
  2 .bss          00000008  20000004  0800026c  00002004  2**2
$ arm-none-eabi-nm -n embedded.elf | head -3
08000000 T g_vectors
08000198 T reset_handler
0800021c W adc_irq_handler
$ od -A x -t x4 -j 0x188 -N 16 embedded.bin
000188 00000000 00000000 0800021d 0800021d
000198
```

A `.text` passou de `0x110` (272 bytes) para `0x268` (616 bytes), ou seja, cresceu **344 bytes**. Isso corresponde exatamente às 86 posições novas da tabela (IRQ 0 a 85), cada uma com 4 bytes: 86 × 4 = 344. As posições reservadas também contam, porque cada uma ocupa uma palavra com `0`; sem elas, todas as interrupções seguintes ficariam deslocadas. A tabela agora vai de `0x08000000` até `0x08000198` (16 + 86 = 102 palavras = 408 bytes), e o `od` mostra as quatro últimas palavras: `0` e `0` (IRQ 82 e 83, reservadas) e os tratadores do SPI4 e SPI5, que apontam para o `default_handler` (`0x0800021c` + 1).

O `reset_handler` mudou de endereço (`0x08000040` → `0x08000198`) porque o linker script coloca primeiro a seção `.isr_vectors` e só depois o código (`*(.text*)`). Como a tabela ficou maior, todo o código que vem depois dela foi empurrado para frente.

---

## 2. Parte 2 — Um tratador de verdade

**Previsão:** [ESCREVA AQUI SE VOCÊ ACHAVA QUE A POSIÇÃO DO SYSTICK CONTINUARIA APONTANDO PARA O default_handler]

Criei o `embedded-systick.c`, uma cópia do `embedded.c` com uma função `systick_handler` no final, e liguei com o `startup.c` sem nenhuma alteração:

```
$ arm-none-eabi-nm -n systick.elf | grep -E "default_handler|systick_handler"
0800021c T default_handler
08000268 T systick_handler
$ od -A x -t x4 -j 0x30 -N 16 systick.bin
000030 0800021d 00000000 0800021d 08000269
000040
```

No `startup.c`, o `systick_handler` é declarado como `weak` e `alias("default_handler")`: é um símbolo fraco, que por padrão é só outro nome para o `default_handler`. Quando o linker encontra uma definição forte com o mesmo nome em outro arquivo (o `embedded-systick.o`), ele usa a forte e descarta a fraca. O `nm` mostra isso: o `systick_handler` agora tem a letra `T` (definição forte) e endereço próprio (`0x08000268`), diferente do `default_handler` (`0x0800021c`). Como a tabela guarda `(uint32_t)systick_handler`, a posição do SysTick (deslocamento `0x3c`, a última do `od`) passou a ter `0x08000269`, o endereço da nova função com o bit Thumb. As outras posições continuam com `0x0800021d` (o `default_handler`), e o `0` é a posição reservada `0x34`.

Se o `embedded-systick.c` e outro arquivo definissem, os dois, uma função `systick_handler` comum (forte), o linker daria erro de definição múltipla (`multiple definition of 'systick_handler'`). Ele aceita várias definições fracas e uma forte, mas nunca duas fortes, porque não teria como escolher qual delas usar.

---

## 3. Parte 3 — Onde fica cada variável

**Tabela de previsões (feita antes de compilar):**

| Item | Seção | Memória |
|---|---|---|
| `g_d` | [PREVISÃO] | [PREVISÃO] |
| `g_msg` | [PREVISÃO] | [PREVISÃO] |
| `"ola"` | [PREVISÃO] | [PREVISÃO] |
| `calls` | [PREVISÃO] | [PREVISÃO] |
| `local` | [PREVISÃO] | [PREVISÃO] |

**Resultados:**

```
$ arm-none-eabi-nm variaveis.o
00000000 T add
00000008 b calls.0
00000000 D g_a
00000000 B g_b
00000004 B g_c
00000000 R g_d
00000004 D g_msg
00000028 T main
$ arm-none-eabi-objdump -h variaveis.o
Idx Name          Size      VMA       LMA       File off  Algn
  0 .text         00000060  00000000  00000000  00000034  2**2
  1 .data         00000008  00000000  00000000  00000094  2**2
  2 .bss          0000000c  00000000  00000000  0000009c  2**2
  3 .rodata       00000008  00000000  00000000  0000009c  2**2
$ arm-none-eabi-gcc -nostdlib -T stm32f411-rom.ld -Wl,--print-memory-usage startup.o variaveis.o -o variaveis.elf
Memory region         Used Size  Region Size  %age Used
           FLASH:         660 B       512 KB      0.13%
            SRAM:          20 B       128 KB      0.02%
$ arm-none-eabi-nm -n variaveis.elf
...
08000224 T add
0800024c T main
08000284 T g_d
0800028c A _la_data
20000000 D _sdata
20000000 D g_a
20000004 D g_msg
20000008 D _edata
20000008 B _sbss
20000008 B g_b
2000000c B g_c
20000010 b calls.0
20000014 B _ebss
```

**Tabela corrigida:**

| Item | Seção | Memória |
|---|---|---|
| `g_d` | `.rodata` (dentro da `.text` no `.elf`) | Flash (`0x08000284`) |
| `g_msg` | `.data` | SRAM (`0x20000004`), com o valor inicial guardado na Flash |
| `"ola"` | `.rodata` | Flash (logo depois de `g_d`) |
| `calls` | `.bss` | SRAM (`0x20000010`) |
| `local` | pilha | SRAM (perto do topo, `0x20020000`) |

**`g_d` com `R` no `.o` e `T` no `.elf`.** No objeto, `g_d` está na seção `.rodata`, e o `nm` mostra `R` (read-only data). Mas no linker script a regra `*(.rodata*)` fica dentro da seção de saída `.text`, junto com o código. Depois da ligação, `g_d` passou a pertencer à `.text` do executável, e como o `nm` classifica cada símbolo pela seção em que ele terminou, mostra `T`.

**`g_msg` e `"ola"` em lugares diferentes.** `const char *g_msg` é um ponteiro para caracteres constantes, mas o ponteiro em si pode ser alterado. Por isso `g_msg` vai para a `.data`, na SRAM (`0x20000004`), e o valor inicial dele (o endereço da string) fica na Flash para o `startup.c` copiar. Já o texto `"ola"` é constante e vai para a `.rodata`, na Flash. No objeto, a `.rodata` tem 8 bytes: 4 do `g_d` e 4 do `"ola\0"`. Para o próprio ponteiro também ir para a Flash, a declaração precisaria ser `const char * const g_msg = "ola";`, que torna o ponteiro constante.

**`calls.0` com `b` minúsculo.** A letra minúscula indica um símbolo local: por ser `static`, `calls` só é visível dentro do próprio arquivo, e o linker não o usa para resolver referências de outros arquivos. O sufixo `.0` é acrescentado pelo compilador para distinguir variáveis estáticas locais que tenham o mesmo nome em funções diferentes.

**`local` não aparece em nenhuma listagem.** Ela é uma variável local comum, criada na pilha (na SRAM, perto do topo `0x20020000`) quando o `main` começa, e acessada por endereços relativos ao `sp`/`r7`. Como não tem endereço fixo, não tem seção nem símbolo.

**SRAM de 12 para 20 bytes.** Os 8 bytes a mais são o `g_msg` (4 bytes na `.data`) e o `calls` (4 bytes na `.bss`). O `g_d` e o `"ola"` não contam porque estão na Flash, e a `local` fica na pilha, que não entra nessa contagem.

---

## 4. Parte 4 — O tratador de reset em código de máquina

**Previsão para o `-O2`:** [ESCREVA AQUI O QUE VOCÊ ACHAVA QUE O COMPILADOR COLOCARIA NO LUGAR DOS LAÇOS]

Laço de cópia da `.data` com `-O0`:

```
  1c:   687a            ldr     r2, [r7, #4]
  1e:   1c53            adds    r3, r2, #1
  20:   607b            str     r3, [r7, #4]
  22:   68bb            ldr     r3, [r7, #8]
  24:   1c59            adds    r1, r3, #1
  26:   60b9            str     r1, [r7, #8]
  28:   7812            ldrb    r2, [r2, #0]
  2a:   701a            strb    r2, [r3, #0]
  2c:   68fb            ldr     r3, [r7, #12]
  2e:   3301            adds    r3, #1
  30:   60fb            str     r3, [r7, #12]
  32:   68fa            ldr     r2, [r7, #12]
  34:   683b            ldr     r3, [r7, #0]
  36:   429a            cmp     r2, r3
  38:   d3f0            bcc.n   1c <reset_handler+0x1c>
  ...
  64:   f7ff fffe       bl      0 <main>
```

Mesmo laço com `-O1`:

```
  10:   f813 1b01       ldrb.w  r1, [r3], #1
  14:   f802 1b01       strb.w  r1, [r2], #1
  18:   4298            cmp     r0, r3
  1a:   d1f9            bne.n   10 <reset_handler+0xe>
  ...
  2e:   f7ff fffe       bl      0 <main>
  32:   bd08            pop     {r3, pc}
```

Com `-O0`, o laço tem **15 instruções**; com `-O1`, tem **4**. No `-O0`, as variáveis `i`, `src` e `dst` ficam na pilha (`[r7, #4]`, `[r7, #8]`, `[r7, #12]`) e são lidas e gravadas de volta a cada iteração, o que dá 8 acessos à pilha por volta. No `-O1`, elas ficam em registradores, o contador `i` desaparece (o laço passa a comparar o ponteiro de origem com o endereço final, `cmp r0, r3`) e o incremento dos ponteiros é feito pela própria instrução de leitura e escrita, com o modo pós-indexado (`ldrb.w r1, [r3], #1` lê o byte e depois soma 1 a `r3`), que é a tradução direta de `*dst++ = *src++`.

Com `-O2`, os laços sumiram e foram trocados por chamadas:

```
  10:   f7ff fffe       bl      0 <memcpy>
  ...
  1e:   f7ff fffe       bl      0 <memset>
  22:   e8bd 4008       ldmia.w sp!, {r3, lr}
  26:   f7ff bffe       b.w     0 <main>
```

```
$ arm-none-eabi-gcc -nostdlib -T stm32f411-rom.ld startup-o2.o embedded.o -o o2.elf
ld: startup-o2.o: in function `reset_handler':
startup.c:322:(.text+0x10): undefined reference to `memcpy'
ld: (memcpy): Unknown destination type (ARM/Thumb) in startup-o2.o
startup.c:322:(.text+0x10): dangerous relocation: unsupported relocation
ld: startup.c:332:(.text+0x1e): undefined reference to `memset'
ld: (memset): Unknown destination type (ARM/Thumb) in startup-o2.o
startup.c:332:(.text+0x1e): dangerous relocation: unsupported relocation
collect2: error: ld returned 1 exit status
```

O compilador reconheceu que o primeiro laço faz o mesmo que a `memcpy` (copiar bytes) e o segundo o mesmo que a `memset` (preencher com zero), e trocou os laços por chamadas a essas funções. Só que, com `-nostdlib`, a biblioteca C não é ligada e essas funções não existem, então o linker não encontra o código delas. As mensagens `Unknown destination type` e `dangerous relocation` aparecem porque, sem a função, o linker nem sabe se o destino seria código ARM ou Thumb. O manual do GCC explica isso na seção "Language Standards Supported by GCC" (página Standards): mesmo num ambiente freestanding, sem biblioteca C, o GCC pode gerar chamadas a `memcpy`, `memmove`, `memset` e `memcmp`, e quem programa é responsável por fornecê-las.

Com `-fno-tree-loop-distribute-patterns`, essa substituição é desligada e os laços voltam, otimizados como no `-O1`:

```
  10:   f813 1b01       ldrb.w  r1, [r3], #1
  14:   f802 1b01       strb.w  r1, [r2], #1
  18:   4298            cmp     r0, r3
  1a:   d1f9            bne.n   10 <reset_handler+0xc>
  ...
  26:   f803 1b01       strb.w  r1, [r3], #1
  2a:   4293            cmp     r3, r2
  2c:   d1fb            bne.n   26 <reset_handler+0x22>
  2e:   f7ff bffe       b.w     0 <main>
```

E a ligação funcionou sem erro.

**A chamada ao `main`.** Com `-O0` e `-O1` ela é feita com `bl main`, uma chamada normal, que guarda o endereço de retorno no `lr`. Com `-O2` ela vira `b.w main`, um desvio simples: como chamar o `main` é a última coisa que o `reset_handler` faz, o compilador aplica a otimização de chamada de cauda (tail call) e salta direto, sem precisar voltar. Na versão com `memcpy`/`memset`, ele ainda precisava salvar e restaurar o `lr` (`push {r3, lr}` e `ldmia.w sp!, {r3, lr}`) por causa dessas duas chamadas. Com `-fno-tree-loop-distribute-patterns`, como não há mais nenhuma chamada antes do `main`, o `reset_handler` nem precisa mexer no `lr`, e o `push` e o `ldmia` desaparecem.

---

## 5. Parte 5 — Quebrando o linker script e o startup de propósito

### A `.data` sem `AT>`

**Previsão:** [ESCREVA AQUI A SUA PREVISÃO SOBRE O LMA DA .data]

```
$ arm-none-eabi-objdump -h sem-at.elf | grep -A1 -E "\.text|\.data"
  0 .text         00000268  08000000  08000000  00001000  2**2
  1 .data         00000004  20000000  20000000  00002000  2**2
$ arm-none-eabi-objcopy -O binary sem-at.elf sem-at.bin && ls -l sem-at.bin
-rwxr-xr-x 1 ryan ryan 402653188 Dec 17 20:16 sem-at.bin
```

Sem o `AT> FLASH`, o LMA da `.data` passou de `0x08000268` para `0x20000000`, igual ao VMA: o linker passou a considerar que o valor inicial de `g_a` deve ser carregado direto na SRAM. Como o `objcopy -O binary` gera uma imagem contínua do menor ao maior endereço carregável, o arquivo foi de `0x08000000` até `0x20000004`, com os `0x18000000` bytes do meio preenchidos com zeros: 402.653.188 bytes, cerca de 384 MB.

Na placa isso não funcionaria por dois motivos. Primeiro, a imagem não cabe nos 512 KB de Flash. Segundo, mesmo que só a parte da Flash fosse gravada, o valor 10 de `g_a` não estaria nela: como `_la_data` agora vale `0x20000000`, o `startup.c` copiaria a `.data` da SRAM para ela mesma, e `g_a` começaria com o lixo que a SRAM tem ao ligar.

### O símbolo sem o `&`

**Previsão:** [ESCREVA AQUI SE VOCÊ ACHAVA QUE O COMPILADOR IRIA RECLAMAR]

O compilador não emitiu nenhum aviso, nem com `-Wall`. A diferença aparece na desmontagem:

```
Versão correta (startup-o0.o):
   e:   4b19            ldr     r3, [pc, #100]  @ (74 <reset_handler+0x74>)
  10:   60bb            str     r3, [r7, #8]

Versão sem o & (sem-e-comercial.o):
   e:   4b1a            ldr     r3, [pc, #104]  @ (78 <reset_handler+0x78>)
  10:   681b            ldr     r3, [r3, #0]
  12:   60bb            str     r3, [r7, #8]
```

O primeiro `ldr` carrega da literal pool o endereço de `_sdata` (`0x20000000`). Na versão correta, esse endereço já é o valor de `dst`. Na versão sem o `&`, a segunda instrução, `ldr r3, [r3, #0]`, vai além: lê o conteúdo da memória no endereço `0x20000000` e usa esse conteúdo como `dst`. Isso acontece porque, para o C, `_sdata` é uma variável `uint32_t`, então escrever `_sdata` significa "o valor guardado ali", e não o endereço.

Isso é particularmente grave logo após o reset, porque a SRAM acabou de ser ligada e contém lixo. Então `dst` recebe um endereço aleatório, e o laço de cópia grava os dados da `.data` nesse endereço qualquer. Isso pode corromper outra região da memória, escrever num registrador de periférico ou gerar uma HardFault, e o `g_a` de verdade nunca é inicializado.

### A tabela de vetores sem `KEEP`

**Previsão:** [ESCREVA AQUI O QUE VOCÊ ACHAVA QUE IRIA MUDAR]

```
$ arm-none-eabi-gcc -nostdlib -T stm32f411-rom.ld -Wl,--gc-sections -Wl,--print-memory-usage startup-gc.o embedded-gc.o -o gc.elf
Memory region         Used Size  Region Size  %age Used
           FLASH:         624 B       512 KB      0.12%
            SRAM:          12 B       128 KB      0.01%
$ arm-none-eabi-gcc -nostdlib -T sem-keep.ld -Wl,--gc-sections -Wl,--print-memory-usage startup-gc.o embedded-gc.o -o sem-keep.elf
Memory region         Used Size  Region Size  %age Used
           FLASH:         208 B       512 KB      0.04%
            SRAM:          12 B       128 KB      0.01%
$ arm-none-eabi-nm -n sem-keep.elf
08000000 T reset_handler
08000084 T add
080000a0 T main
080000cc A _la_data
20000000 D _sdata
20000000 D g_a
20000004 D _edata
20000004 B _sbss
20000004 B g_b
20000008 B g_c
2000000c B _ebss
$ arm-none-eabi-objcopy -O binary sem-keep.elf sem-keep.bin && od -A x -t x4 -N 8 sem-keep.bin
000000 b084b580 4a1aaf00
000008
```

Sem o `KEEP`, a Flash usada caiu de 624 B para 208 B, e o `g_vectors` sumiu do `nm`: o linker descartou a tabela de vetores inteira (e também o `default_handler`, que só era usado por ela). Com `--gc-sections`, o linker remove toda seção que não é referenciada por nenhum código, e ninguém no programa referencia `g_vectors`: quem lê a tabela é o hardware, no reset. O `KEEP` serve justamente para impedir que essa seção seja descartada.

Com a tabela fora, o `reset_handler` foi parar em `0x08000000`, e as duas primeiras palavras da imagem passaram a ser as primeiras instruções dele (`push {r7, lr}`, `sub sp, #16`, `add r7, sp, #0`...). Se essa imagem fosse gravada, o processador leria `0xb084b580` como topo da pilha, um endereço fora da SRAM, e `0x4a1aaf00` como endereço do tratador de reset, um endereço inválido e com o bit 0 igual a 0, o que indica o estado ARM, que o Cortex-M não tem. O processador falharia logo na primeira instrução.

O `reset_handler` sobreviveu à coleta, mesmo sem nenhuma função chamá-lo, porque o linker script começa com `ENTRY(reset_handler)`. O ponto de entrada é sempre tratado como usado pelo `--gc-sections`, e tudo o que ele chama (`main`, que chama `add`) também é mantido.

---

## 6. Parte 6 — Reservando um setor da Flash

Para reservar o setor 7 (`0x08060000` a `0x0807FFFF`, 128 KB), reduzi a região FLASH de 512K para 384K no `reserva.ld`, de modo que ela termina em `0x0805FFFF`:

```
MEMORY
{
  FLASH (rx)  : ORIGIN = 0x08000000, LENGTH = 384K
  SRAM  (rwx) : ORIGIN = 0x20000000, LENGTH = 128K
}
```

```
$ arm-none-eabi-gcc -nostdlib -T reserva.ld -Wl,--print-memory-usage startup.o embedded.o -o reserva.elf
Memory region         Used Size  Region Size  %age Used
           FLASH:         620 B       384 KB      0.16%
            SRAM:          12 B       128 KB      0.01%
```

Com a tabela `g_table` de 400 KB:

```
$ arm-none-eabi-gcc -nostdlib -T stm32f411-rom.ld -Wl,--print-memory-usage startup.o embedded.o tabela.o -o tabela.elf
Memory region         Used Size  Region Size  %age Used
           FLASH:      410220 B       512 KB     78.24%
            SRAM:          12 B       128 KB      0.01%
$ arm-none-eabi-gcc -nostdlib -T reserva.ld -Wl,--print-memory-usage startup.o embedded.o tabela.o -o tabela-reserva.elf
ld: tabela-reserva.elf section `.text' will not fit in region `FLASH'
ld: region `FLASH' overflowed by 17004 bytes
Memory region         Used Size  Region Size  %age Used
           FLASH:      410220 B       384 KB    104.32%
            SRAM:          12 B       128 KB      0.01%
collect2: error: ld returned 1 exit status
```

Com o linker script original, o programa cabe (78,24% da Flash). Com o `reserva.ld`, a região FLASH tem só 393.216 bytes (384 × 1024), e o programa precisa de 410.220, então sobram 17.004 bytes de fora e o linker recusa a ligação. O roteiro fala em 16.660 bytes; a diferença de 344 bytes é exatamente o crescimento da tabela de vetores da Parte 1.

Mesmo sem nenhuma parte do programa usar `g_table`, ela ocupa espaço, porque sem as opções de coleta o linker inclui tudo o que recebe. A solução é a mesma ideia da Parte 5, agora usada a favor: compilar a tabela com `-fdata-sections`, que a coloca numa seção própria (`.rodata.g_table`), e ligar com `--gc-sections`, para o linker descartar as seções que ninguém usa:

```
$ arm-none-eabi-gcc -c -g -mcpu=cortex-m4 -mthumb -O0 -Wall -fdata-sections tabela.c -o tabela-gc.o
$ arm-none-eabi-gcc -nostdlib -T reserva.ld -Wl,--gc-sections -Wl,--print-memory-usage startup.o embedded.o tabela-gc.o -o tabela-reserva.elf
Memory region         Used Size  Region Size  %age Used
           FLASH:         620 B       384 KB      0.16%
            SRAM:          12 B       128 KB      0.01%
```

A tabela foi descartada e a Flash voltou para 620 B. A tabela de vetores não foi afetada porque está protegida pelo `KEEP`, e o `reset_handler` e o resto do código foram mantidos a partir do `ENTRY(reset_handler)`.

---

## 7. Parte 7 — O `embedded.map` e a diferença entre variável e símbolo

```
Memory Configuration

Name             Origin             Length             Attributes
FLASH            0x08000000         0x00080000         xr
SRAM             0x20000000         0x00020000         xrw
*default*        0x00000000         0xffffffff
```

A Memory Configuration repete o bloco `MEMORY` do `stm32f411-rom.ld`: FLASH em `0x08000000` com `0x80000` bytes (512 KB) e SRAM em `0x20000000` com `0x20000` bytes (128 KB). São os mesmos tamanhos que o `--print-memory-usage` mostra na coluna Region Size.

```
16:.text           0x08000000      0x268
17: *(.isr_vectors)
18: .isr_vectors   0x08000000      0x198 startup.o
21: .text          0x08000198       0x8c startup.o
90: .text          0x08000224       0x44 embedded.o
114:.data           0x20000000        0x4 load address 0x08000268
115:                0x20000000                        _sdata = .
116: *(.data*)
117: .data          0x20000000        0x0 startup.o
118: .data          0x20000000        0x4 embedded.o
127:.bss            0x20000004        0x8 load address 0x0800026c
131: .bss           0x20000004        0x8 embedded.o
```

Na parte Linker script and memory map, a seção de saída `.text` começa com a `.isr_vectors` do `startup.o` em `0x08000000` (`0x198` = 408 bytes, a tabela completa), seguida da `.text` do `startup.o` em `0x08000198` e da `.text` do `embedded.o` em `0x08000224`, na mesma ordem das regras do linker script. A `.data` aparece em `0x20000000` com `load address 0x08000268`, que é o LMA na Flash.

**Por que `int g_a = 10;` reserva memória e cria um símbolo, e `_sdata = .;` só cria o símbolo?** A declaração em C faz o compilador reservar 4 bytes na `.data`, com o valor 10, e criar um símbolo `g_a` com o endereço desses bytes. No linker script, `_sdata = .;` só dá um nome ao endereço atual do contador de posição (`.`), sem reservar nenhum byte. O símbolo é só um rótulo para um endereço; não há nada guardado "nele".

**E se `_sdata` fosse declarado como `extern uint32_t _sdata[10];`?** O programa continuaria funcionando. Como `_sdata` é só um endereço, declará-lo como vetor não reserva nada, apenas muda o tipo que o C enxerga. A expressão `&_sdata` passaria a ter o tipo "ponteiro para vetor de 10 `uint32_t`", mas o valor numérico continuaria `0x20000000`, e depois do cast para `uint8_t *` o resultado seria o mesmo. Com vetor, o `&` passa até a ser opcional, porque o nome de um vetor já representa o endereço dele. Por isso é comum declarar esses símbolos como `extern uint32_t _sdata[];`, o que evita o erro do experimento sem `&` da Parte 5.

**Onde fica `_sdata` no `embedded.map`?** Ele aparece na linha 115 como `_sdata = .`, dentro da seção de saída `.data`, mas não como uma seção de entrada de algum arquivo objeto. As contribuições reais, como `.data 0x20000000 0x4 embedded.o`, têm arquivo de origem e tamanho; a linha do `_sdata` não tem nem arquivo nem tamanho, só o endereço `0x20000000`. Isso confirma que o símbolo não "mora" em nenhum lugar da memória: ele existe apenas na tabela de símbolos do executável, como um endereço. É por isso que o código precisa do `&` para obter esse endereço, como visto na Parte 5.
