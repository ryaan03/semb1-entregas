# Lab 02 — Do C ao Binário no PC

Ambiente utilizado: Ubuntu 24.04 no WSL2, GCC 13.3.0 (nativo) e Arm GNU Toolchain 15.3.Rel1 (para a Questão 6). Como o meu GCC nativo é a versão 13 e o roteiro usa a 15, alguns endereços e tamanhos ficaram um pouco diferentes, mas as conclusões são as mesmas.

---

## 1. Previsão, resultado e quem inicializou `g_a` e `g_b`

**Previsão feita em aula:** não participei da previsão em aula. Antes de executar o programa, imaginei que ele imprimiria 10, porque `g_a` vale 10 e `g_b`, por ser global sem valor inicial, deveria valer 0. Mas não sabia explicar quem colocava esses valores na memória antes do `main()`, que é o que os experimentos abaixo mostram.

**Resultado:** o programa imprimiu `g_a + g_b = 10`. Isso acontece porque `g_a` começa com 10 e `g_b`, por ser uma variável global sem inicializador, começa obrigatoriamente com 0. A linguagem C garante que variáveis globais e `static` sem valor inicial valem zero.

**Em que seção ficou cada variável.** No assembly gerado com `gcc -S`, encontrei:

```
g_a:
        .long   10
        .globl  g_b
        .bss
        .align 4
        .type   g_b, @object
        .size   g_b, 4
g_b:
        .zero   4
```

O compilador colocou `g_a` na `.data`, com o valor 10 gravado logo abaixo (`.long 10`), e `g_b` na `.bss`, apenas com 4 bytes reservados (`.zero 4`). O `nm` do executável confirma (`D` = `.data`, `B` = `.bss`):

```
$ nm program | grep -E " (g_a|g_b|add|main)$"
0000000000001149 T add
0000000000004010 D g_a
0000000000004018 B g_b
0000000000001161 T main
```

A diferença faz sentido: `g_a` precisa carregar o valor inicial dentro do arquivo, enquanto `g_b` só precisa de espaço, que vai começar zerado. Não há por que guardar zeros no executável.

**Versão com `int g_b = 5;`.** Fiz uma cópia (`gb5.c`) e troquei a declaração. Com isso, `g_b` passou para a `.data`:

```
$ size gb5
   text    data     bss     dec     hex filename
   1472     608       8    2088     828 gb5
$ nm gb5 | grep -E " (g_a|g_b)$"
0000000000004010 D g_a
0000000000004014 D g_b
```

Para comparar, o tamanho das seções no objeto e no executável original:

```
$ size program.o program
   text    data     bss     dec     hex filename
    218       4       4     226      e2 program.o
   1472     604      12    2088     828 program
```

No `program.o`, a `.data` tem 4 bytes (`g_a`) e a `.bss` tem 4 (`g_b`). No executável as duas cresceram, porque o runtime e a biblioteca acrescentaram variáveis próprias. Comparando o `program` com o `gb5`, a `.data` cresceu 4 bytes (604 → 608) e a `.bss` diminuiu 4 (12 → 8), porque agora `g_b` também tem um valor inicial que precisa ser guardado no arquivo. No `nm`, ela passou de `B` para `D`.

**Versão local (`int b;` dentro do `main`).** O compilador avisou que `b` estava sendo usada sem valor:

```
$ gcc -Wall local.c -o local
local.c: In function 'main':
local.c:15:3: warning: 'b' is used uninitialized [-Wuninitialized]
$ ./local
g_a + b = 32775
$ nm local | grep -E " (g_a|b)$"
0000000000004010 D g_a
```

Aqui o meu resultado foi diferente do roteiro. O roteiro diz que o programa imprimiria 10 por coincidência, mas no meu PC saiu 32775. Isso mostra bem que variável local **não é inicializada** pela linguagem: o valor é o que já estava naquela posição da pilha. Reparei que 32775 − 10 = 32765, que em hexadecimal é `0x7FFD`. Endereços de pilha no Linux x86-64 costumam começar com `0x00007ffd...`, então acredito que `b` pegou a parte alta de um endereço que o código executado antes do `main` deixou na pilha.

Além disso, `b` não aparece no `nm`, porque ela não está em nenhuma seção: é criada na pilha quando o `main` começa e deixa de existir quando ele termina.

**Versão `static` local (`static int b;`).**

```
$ gcc -Wall static.c -o static
$ ./static
g_a + b = 10
$ nm static | grep " b"
0000000000004018 b b.0
0000000000004014 b completed.0
```

O aviso sumiu e o resultado voltou a ser 10, agora com zero garantido, porque `b` foi para a `.bss`. O `static` mudou o tempo de vida da variável (ela existe durante todo o programa), mas não o escopo (continua visível só dentro do `main`). A letra `b` minúscula indica um símbolo local ao arquivo, e o `.0` é um sufixo que o compilador acrescenta para diferenciar de outras variáveis `b` estáticas. O `completed.0` não é meu: é uma variável estática do próprio runtime (`crtbeginS.o`), que apareceu porque o `grep` pegou tudo que começa com `b`.

**Quem fez `g_a = 10` e `g_b = 0`?** Não foi o meu código. Quando executo `./program`, antes de chegar no `_start`, o **carregador do sistema operacional** lê o executável, copia a `.data` para a memória (trazendo o 10 de `g_a`) e reserva a `.bss` já zerada (onde está `g_b`). Depois, o **runtime** (`_start` e `__libc_start_main`) prepara o resto e chama o `main`. Os valores estavam guardados no arquivo; o sistema operacional os colocou na memória.

---

## 2. Por que o `no-crt` falha com segmentation fault

Primeiro verifiquei que o ponto de entrada do programa não é o `main`, e sim o `_start`:

```
$ readelf -h program | grep -i -E "entry|entrada"
  Entry point address:               0x1060
$ nm program | grep -E " (_start|main)$"
0000000000001060 T _start
0000000000001161 T main
```

Na desmontagem do `_start`:

```
0000000000001060 <_start>:
    1060:       f3 0f 1e fa             endbr64
    1064:       31 ed                   xor    %ebp,%ebp
    1066:       49 89 d1                mov    %rdx,%r9
    1069:       5e                      pop    %rsi
    106a:       48 89 e2                mov    %rsp,%rdx
    106d:       48 83 e4 f0             and    $0xfffffffffffffff0,%rsp
    1071:       50                      push   %rax
    1072:       54                      push   %rsp
    1073:       45 31 c0                xor    %r8d,%r8d
    1076:       31 c9                   xor    %ecx,%ecx
    1078:       48 8d 3d e2 00 00 00    lea    0xe2(%rip),%rdi        # 1161 <main>
    107f:       ff 15 53 2f 00 00       call   *0x2f53(%rip)        # 3fd8 <__libc_start_main@GLIBC_2.34>
    1085:       f4                      hlt
```

O que o `_start` faz:
- zera o `%ebp`, marcando o fundo da pilha;
- pega o `argc` e o `argv` que o kernel deixou na pilha (`pop %rsi`, `mov %rsp,%rdx`);
- alinha a pilha em 16 bytes (`and $0x...fff0,%rsp`), como a convenção de chamada exige;
- coloca o endereço do `main` em `%rdi` (`lea ... <main>`);
- chama o `__libc_start_main`, que inicializa a biblioteca C e a entrada e saída, chama o `main` e, quando ele retorna, entrega o valor de retorno ao sistema operacional.

Comprovei isso mudando o `return 0;` para `return 42;`:

```
$ ./program; echo $?
g_a + g_b = 10
0
$ ./ret42; echo $?
g_a + g_b = 10
42
```

O `_start` fica no runtime, que o gcc entrega ao linker sem eu pedir:

```
$ gcc -v program.c -o program 2>&1 | grep collect2 | tr ' ' '\n' | grep crt
/usr/lib/gcc/x86_64-linux-gnu/13/../../../x86_64-linux-gnu/Scrt1.o
/usr/lib/gcc/x86_64-linux-gnu/13/../../../x86_64-linux-gnu/crti.o
/usr/lib/gcc/x86_64-linux-gnu/13/crtbeginS.o
/usr/lib/gcc/x86_64-linux-gnu/13/crtendS.o
/usr/lib/gcc/x86_64-linux-gnu/13/../../../x86_64-linux-gnu/crtn.o
```

Ligando sem esses arquivos:

```
$ gcc -nostartfiles program.c -o no-crt
/usr/bin/ld: warning: cannot find entry symbol _start; defaulting to 0000000000001030
$ ./no-crt
Segmentation fault (core dumped)
$ echo $?
139
```

Passo a passo do que acontece:
1. Sem o `Scrt1.o`, não existe `_start`. O linker avisa e escolhe um endereço qualquer (`0x1030`) como ponto de entrada.
2. O kernel começa a executar nesse endereço. Ninguém alinhou a pilha, preparou `argc` e `argv` ou inicializou a libc.
3. Mesmo que a execução chegasse ao `main`, ele não teria sido chamado com `call`, então não há endereço de retorno válido na pilha. Quando o `main` executa `ret`, o processador salta para um endereço inválido.
4. O processo acessa memória inválida e o kernel o encerra com o sinal SIGSEGV (número 11). O código de saída 139 é 128 + 11.

Ou seja, o que faltou foi justamente o trabalho do `_start`: preparar o ambiente, chamar o `main` do jeito certo e encerrar o processo quando ele retorna. No microcontrolador não existe sistema operacional nem esse runtime do PC, então quem vai fazer esse papel é o `startup.c`.

---

## 3. `strace`: `program` vs `program-static`

Contei as linhas de saída do `strace` de cada versão:

```
$ strace ./program 2>&1 >/dev/null | wc -l
37
$ strace ./program-static 2>&1 >/dev/null | wc -l
19
```

Descontando a última linha (`+++ exited with 0 +++`), que não é uma syscall, a versão dinâmica fez cerca de 36 syscalls e a estática cerca de 18.

As últimas linhas de cada uma são iguais:

```
$ strace ./program 2>&1 | tail -n 4
write(1, "g_a + g_b = 10\n", 15g_a + g_b = 10
)        = 15
exit_group(0)                           = ?
+++ exited with 0 +++

$ strace ./program-static 2>&1 | tail -n 4
write(1, "g_a + g_b = 10\n", 15g_a + g_b = 10
)        = 15
exit_group(0)                           = ?
+++ exited with 0 +++
```

O texto do programa aparece misturado à linha do `write` porque os dois escrevem no mesmo terminal.

O resumo do `strace -c` mostra quais syscalls a versão dinâmica fez:

```
$ strace -c ./program
g_a + g_b = 10
% time     seconds  usecs/call     calls    errors syscall
------ ----------- ----------- --------- --------- ----------------
  0.00    0.000000           0         1           read
  0.00    0.000000           0         1           write
  0.00    0.000000           0         2           close
  0.00    0.000000           0         3           fstat
  0.00    0.000000           0         8           mmap
  0.00    0.000000           0         3           mprotect
  0.00    0.000000           0         1           munmap
  0.00    0.000000           0         3           brk
  0.00    0.000000           0         2           pread64
  0.00    0.000000           0         1         1 access
  0.00    0.000000           0         1           execve
  0.00    0.000000           0         1           arch_prctl
  0.00    0.000000           0         1           set_tid_address
  0.00    0.000000           0         2           openat
  0.00    0.000000           0         1           set_robust_list
  0.00    0.000000           0         1           prlimit64
  0.00    0.000000           0         1           getrandom
  0.00    0.000000           0         1           rseq
------ ----------- ----------- --------- --------- ----------------
100.00    0.000000           0        34         1 total
```

A tabela soma 34 chamadas, porque o `strace -c` não conta o `exit_group`, que nunca retorna. Das 34, só o `write` é do meu código; quase todo o resto (`mmap`, `mprotect`, `openat`, `pread64`, `fstat`) é do carregador dinâmico.

A diferença vem do carregador dinâmico. O `program` depende da `libc.so.6`, então antes do `main` o `ld-linux` precisa abrir a biblioteca (`openat`), ler o arquivo (`read`), mapeá-la na memória (`mmap`) e ajustar as permissões das regiões (`mprotect`), entre outras. O `program-static` já tem o código da libc dentro do próprio executável, então quase nada disso é necessário.

As syscalls que correspondem diretamente a linhas do `program.c` são:
- `write(1, "g_a + g_b = 10\n", 15) = 15`, que vem do `printf`. Toda a formatação (interpretar o `%d`, converter o número em texto) é feita pela biblioteca dentro do processo; no final ela só pede ao kernel que escreva 15 bytes no descritor 1, a saída padrão;
- `exit_group(0)`, que vem do `return 0;` do `main`.

---

## 4. `_write`, `_read`, `_sbrk`, `_exit` e as syscalls

Na aula, a ligação do `program.c` para o Cortex-M4 falhou pedindo funções como `_write`, `_read`, `_sbrk` e `_exit`. Comparando com o `strace`, os nomes batem com as syscalls que vi no PC:

| Função pedida pela newlib | Syscall equivalente no Linux | Para que serve |
|---|---|---|
| `_write` | `write` | escrever dados (o `printf` termina aqui) |
| `_read` | `read` | ler dados |
| `_sbrk` | `brk` | aumentar o heap (usado pelo `malloc`) |
| `_exit` | `exit_group` | encerrar o programa |

O que elas têm em comum é que todas são pontos em que a biblioteca C precisa de algo que **ela mesma não consegue fazer**: escrever num dispositivo, ler de um dispositivo, conseguir mais memória ou encerrar o programa. No Linux, a libc resolve isso pedindo ao kernel, por meio de syscalls.

A newlib não pode implementar essas funções sozinha porque ela não sabe em que hardware vai rodar e, no microcontrolador, não existe kernel para atender o pedido. "Escrever" pode significar mandar bytes por uma UART, por USB, para um display ou para lugar nenhum; isso depende da placa e da aplicação. Por isso a newlib deixa essas funções em aberto e quem programa precisa fornecê-las. Elas são a fronteira entre a biblioteca e o hardware, assim como as syscalls são a fronteira entre a libc e o kernel no PC.

---

## 5. Como `_write`, `_sbrk` e `_exit` poderiam funcionar num microcontrolador

**`_write(int fd, char *buf, int len)`**
- Comportamento esperado: escrever `len` bytes do buffer `buf` no descritor `fd` e retornar quantos bytes foram escritos.
- No microcontrolador: enviar cada byte por um periférico, por exemplo uma UART ligada a um conversor USB-serial. Assim o `printf` passa a aparecer num terminal serial no PC. Outra opção é usar o ITM/SWO e mandar a saída pelo próprio depurador. O livro do Yiu mostra um `_write` para o GCC na Seção 18.2.4 (p. 590) e como redirecionar o `printf` para um periférico na Seção 18.4 (pp. 595–604).

**`_sbrk(int incr)`**
- Comportamento esperado: aumentar o heap em `incr` bytes e retornar o endereço do início da área nova. É a base do `malloc`.
- No microcontrolador: manter um ponteiro estático que começa no fim da `.bss` (um símbolo definido no linker script, como `_end`) e, a cada chamada, avançar esse ponteiro `incr` bytes. Antes de avançar, verificar se o heap não vai invadir a pilha, que cresce do topo da SRAM para baixo; se invadir, retornar erro (`-1`) em vez de corromper a memória.

**`_exit(int status)`**
- Comportamento esperado: encerrar o programa e devolver `status` ao sistema operacional.
- No microcontrolador: não há sistema operacional para receber o código nem outro lugar para onde voltar. A implementação mais simples é um laço infinito (`while (1) {}`). Também dá para executar uma instrução de breakpoint (`bkpt`), para o depurador parar ali e mostrar que o programa terminou, ou reiniciar o microcontrolador.

---

## 6. Função com seis argumentos no ARM

Escrevi a função:

```c
int soma6(int a, int b, int c, int d, int e, int f)
{
  return a + b + c + d + e + f;
}
```

e compilei com `arm-none-eabi-gcc -S -O1 -mcpu=cortex-m4 -mthumb seis.c -o seis.s`. O trecho principal do assembly gerado foi:

```
soma6:
        @ args = 8, pretend = 0, frame = 0
        @ frame_needed = 0, uses_anonymous_args = 0
        @ link register save eliminated.
        add     r0, r0, r1
        add     r0, r0, r2
        add     r0, r0, r3
        ldr     r3, [sp]
        add     r0, r0, r3
        ldr     r3, [sp, #4]
        add     r0, r0, r3
        bx      lr
```

Os quatro primeiros argumentos (`a`, `b`, `c`, `d`) chegam nos registradores `r0`, `r1`, `r2` e `r3`, e as três primeiras instruções já os somam. O quinto e o sexto argumentos não cabem nos registradores de argumento, então quem chama a função os coloca na **pilha** antes do `bl`. Ao entrar na função, o quinto (`e`) está em `[sp]` e o sexto (`f`) em `[sp, #4]`, 4 bytes acima, porque cada `int` ocupa 4 bytes. O comentário `@ args = 8` gerado pelo compilador confirma que 8 bytes de argumentos vieram pela pilha.

Isso segue a convenção de chamada do ARM (AAPCS). O resultado volta em `r0`, e `bx lr` retorna para quem chamou. Também reparei que o compilador reaproveitou o `r3` como temporário depois de usar o argumento `d`, e que não precisou salvar o `lr` porque `soma6` não chama nenhuma outra função. Como acessar a pilha é mais lento que usar registradores, funções com até quatro argumentos são mais eficientes no ARM.

---

## 7. A função `cos` e a opção `-lm`

Compilando sem `-lm`:

```
$ gcc cosine.c -o cosine
/usr/bin/ld: /tmp/ccLhxBem.o: in function `main':
cosine.c:(.text+0x27): undefined reference to `cos'
collect2: error: ld returned 1 exit status
```

O erro não veio do compilador, e sim do linker (`ld`). A compilação funcionou porque o `#include <math.h>` fornece a declaração de `cos`: o compilador sabia que a função existe e como chamá-la, e gerou a chamada normalmente. Só que o arquivo objeto ficou com uma referência pendente para `cos`, e o linker não encontrou o código dessa função em nenhum dos arquivos que recebeu.

Com `-lm`, funcionou:

```
$ gcc cosine.c -o cosine -lm
$ ./cosine
0.540302
```

A opção `-lm` pede ao linker que inclua a biblioteca `libm` (math library), que é onde está a implementação de `cos`. Na glibc, as funções matemáticas ficam numa biblioteca separada da `libc`, e por isso o gcc não a inclui automaticamente. O valor impresso, 0.540302, é cos(1 rad).

Esse resultado repete o que vi no experimento com `-nostdlib`: o cabeçalho só traz a declaração, e o código fica na biblioteca. Sem o cabeçalho, o erro é de compilação; sem a biblioteca, o erro é de ligação.
