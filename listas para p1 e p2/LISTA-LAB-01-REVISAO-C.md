# Lista Lab 01 — Revisão de C

# Questões de Múltipla Escolha

## 1. Qual dos seguintes tipos de dados em C é usado para armazenar um único caractere?

**(c)** char

## 2. Qual das seguintes alternativas descreve corretamente um ponteiro em C?

**(b)** Uma variável que armazena o endereço de memória de outra variável.

## 3. Qual das seguintes opções é uma forma correta de declarar um ponteiro em C?

**(b)** int *p;

## 4. Qual operador é usado para acessar o valor apontado por um ponteiro?

**(b)** *

## 5. Dado o seguinte código, qual é o valor de *p?

```c
int x = 10;
int *p = &x;
```

**(b)** O valor de x (10).

## 6. Qual é o resultado do seguinte código?

```c
int arr[] = {1, 2, 3, 4, 5};
int *ptr = arr;
ptr += 2;
printf("%d", *ptr);
```

**(c)** 3

## 7. O que é "aritmética de ponteiros" em C?

**(b)** Uma forma de incrementar ou decrementar um ponteiro para que ele aponte para o próximo elemento de um array.

## 8. Qual é o principal propósito das diretivas de pré-compilação em C?

**(c)** Manipular o código fonte antes da compilação.

## 9. Qual diretiva é usada para incluir um arquivo de cabeçalho em um programa C?

**(a)** #include

## 10. Qual diretiva é usada para definir uma constante simbólica?

**(b)** #define

## 11. Qual diretiva é usada para compilação condicional, permitindo que trechos de código sejam compilados ou ignorados com base em uma condição?

**(d)** Todas as alternativas acima.

## 12. O que a diretiva #undef faz?

**(b)** Remove a definição de uma macro existente.

## 13. Qual das seguintes opções descreve corretamente o uso de #ifdef?

**(b)** Inclui um bloco de código se uma macro estiver definida.

## 14. Qual diretiva é usada para indicar o fim de um bloco de código condicional iniciado com #if, #ifdef ou #ifndef?

**(b)** #endif

## 15. O que a diretiva #error faz?

**(b)** Exibe uma mensagem de erro especificada e interrompe a compilação.

## 16. Qual diretiva é usada para definir uma macro que recebe argumentos?

**(a)** #define macro(arg1, arg2)

## 17. Qual modificador de tipo impede que o valor de uma variável seja alterado após a inicialização?

**(c)** const

## 18. Qual escopo de variável é visível em todo o arquivo em que é declarada, mas não em outros arquivos por padrão?

**(a)** Global

## 19. Qual modificador de tipo indica ao compilador que uma variável pode ser alterada por algo fora do controle do programa (por exemplo, por uma interrupção)?

**(d)** volatile

## 20. Qual das opções a seguir declara uma variável que persiste entre chamadas de função?

**(c)** static int x;

## 21. Qual dos seguintes modificadores de tipo é usado para criar um alias para um tipo de dado existente?

**(a)** typedef

## 22. Qual das opções a seguir melhor descreve uma variável declarada com o especificador de armazenamento extern?

**(c)** Uma variável que é definida em outro arquivo de código fonte.

## 23. Qual fase da compilação é responsável por remover comentários e incluir arquivos de cabeçalho?

**(c)** Pré-processamento

## 24. Qual das seguintes etapas ocorre primeiro durante o processo de compilação em C?

**(c)** Pré-processamento

## 25. Qual das seguintes extensões de arquivo é tipicamente o resultado da etapa de pré-processamento em C?

**(c)** .i

## 26. Qual tipo de arquivo é normalmente criado pelo compilador após a fase de compilação propriamente dita (antes do linking)?

**(b)** Arquivo objeto (com extensão .o ou .obj).

## 27. Qual das seguintes tarefas NÃO é realizada pelo compilador durante a fase de compilação?

**(c)** Resolução de referências externas (funções em outras bibliotecas).

## 28. O que é um "linker" em termos de compilação de C?

**(b)** Um programa que combina arquivos objeto, bibliotecas e resolve referências para criar um executável.

## 29. Qual das opções a seguir descreve corretamente o propósito da fase de "linking" (ligação) no processo de compilação em C?

**(c)** Combinar arquivos de objeto e bibliotecas para criar um executável.

## 30. O que são "bibliotecas estáticas" e como elas são incorporadas durante o linking?

**(b)** Bibliotecas que são incluídas no executável final durante o linking.

## 31. O que acontece se o linker não conseguir resolver todas as referências durante o processo de linking?

**(c)** O linker retorna um erro e a compilação falha.

## 32. Em qual etapa do processo de compilação a realocação de endereços é normalmente realizada?

**(d)** Linking.

## 33. O que distingue um arquivo objeto "realocável" de um "não realocável"?

**(b)** Arquivos realocáveis podem ter seus endereços de memória ajustados durante o linking, enquanto os não realocáveis têm endereços fixos.

## 34. O que representa o "stack" (pilha) em um sistema de computadores?

**(b)** Uma estrutura de dados que segue a política de Last In First Out (LIFO), onde os últimos dados adicionados são os primeiros a serem removidos.

## 35. Na linguagem C, como o empilhamento de dados é utilizado durante chamadas de função?

**(b)** Os parâmetros da função são armazenados na pilha, permitindo que a função acesse dados temporários e mantenha o controle do endereço de retorno.

# Questões Discursivas

## 1. O que são cabeçalhos (arquivos .h) em C e por que eles são importantes?

Os arquivos de cabeçalho (.h) contêm as declarações que um módulo do programa oferece aos outros: protótipos de funções, declarações de variáveis externas (extern), definições de tipos (typedef, struct, enum), macros e constantes (#define). Eles são incluídos nos arquivos .c com a diretiva #include, e o pré-processador copia o conteúdo do cabeçalho para dentro do arquivo antes da compilação. São importantes porque permitem dividir o programa em vários arquivos compilados separadamente: cada .c que usa uma função só precisa conhecer a declaração dela (o que o compilador precisa para gerar a chamada e verificar os tipos dos argumentos), enquanto a implementação fica em outro arquivo e é juntada pelo linker. Também garantem consistência, porque todos os arquivos usam a mesma declaração, e organizam o código, separando a interface de um módulo (o que ele oferece) da implementação (como ele faz). Em sistemas embarcados, cabeçalhos também são usados para descrever os registradores do hardware (endereços e bits) e para configurações do projeto. Para evitar que um cabeçalho seja incluído duas vezes no mesmo arquivo, usa-se a proteção com #ifndef/#define/#endif (include guard) ou #pragma once.

## 2. Explique a diferença entre as variáveis locais e globais em C.

Uma variável local é declarada dentro de uma função ou de um bloco ({ }) e só é visível ali dentro. Ela existe apenas enquanto a função está em execução: é criada (normalmente na pilha ou num registrador) quando a função é chamada e deixa de existir quando ela retorna, e não é inicializada automaticamente, então começa com lixo se o programa não lhe der um valor. Uma variável global é declarada fora de qualquer função; é visível em todo o arquivo a partir da declaração e pode ser usada em outros arquivos com extern. Ela existe durante toda a execução do programa, tem endereço fixo (fica na seção .data se tiver valor inicial diferente de zero ou na .bss se não tiver) e, se não for inicializada, a linguagem garante que comece com zero. Variáveis locais são preferíveis na maioria dos casos, porque deixam o código mais modular e evitam que uma função altere dados de outra por engano; globais são úteis para dados que precisam ser compartilhados por várias funções ou que precisam persistir, como as variáveis compartilhadas entre o main e uma interrupção em sistemas embarcados (que, nesse caso, devem ser volatile). Uma variável local declarada como static é um caso intermediário: continua visível só dentro da função, mas existe durante todo o programa e guarda o valor entre as chamadas.

## 3. O que são operadores relacionais na linguagem C e quais são os principais tipos?

Operadores relacionais comparam dois valores e produzem um resultado inteiro: 1 se a comparação for verdadeira e 0 se for falsa. São usados principalmente em condições de if, while e for. Os principais são: == (igual a), != (diferente de), > (maior que), < (menor que), >= (maior ou igual a) e <= (menor ou igual a). Por exemplo, com a = 5 e b = 3, a > b vale 1 e a == b vale 0. Um erro comum é usar = (atribuição) no lugar de == (comparação) dentro de um if, o que atribui o valor em vez de comparar. Também é preciso cuidado ao comparar números com e sem sinal, porque o C converte o valor com sinal para sem sinal, e -1 < 1u pode dar falso.

## 4. Como os operadores lógicos && e || funcionam na linguagem C?

O operador && (E lógico) resulta em 1 se as duas expressões forem verdadeiras (diferentes de zero) e em 0 caso contrário. O operador || (OU lógico) resulta em 1 se pelo menos uma das expressões for verdadeira e em 0 se as duas forem falsas. Os dois são avaliados da esquerda para a direita com curto-circuito: no &&, se a primeira expressão for falsa, a segunda nem é avaliada, porque o resultado já é falso; no ||, se a primeira for verdadeira, a segunda não é avaliada. Isso é útil para proteger acessos, como em if (p != NULL && p->valor > 0), em que p->valor só é acessado se o ponteiro for válido. Eles não devem ser confundidos com os operadores bit a bit & e |, que operam sobre cada bit dos valores e não fazem curto-circuito. Existe ainda o ! (NÃO lógico), que transforma qualquer valor diferente de zero em 0 e o zero em 1.

## 5. O que são operadores bit a bit (bitwise) e quais são os principais operadores utilizados na C?

Operadores bit a bit atuam sobre cada bit da representação binária de valores inteiros, individualmente. São essenciais em sistemas embarcados, porque os registradores dos periféricos são controlados bit a bit. Os principais são: & (AND: o bit resultante é 1 só se os dois bits forem 1, usado para limpar ou testar bits), | (OR: o bit é 1 se pelo menos um dos bits for 1, usado para ligar bits), ^ (XOR: o bit é 1 se os bits forem diferentes, usado para inverter bits), ~ (NOT: inverte todos os bits, usado para criar máscaras), << (deslocamento à esquerda: move os bits para a esquerda, preenchendo com zeros, equivale a multiplicar por potências de 2) e >> (deslocamento à direita: move os bits para a direita, equivale a dividir por potências de 2 em números sem sinal). Também existem as formas compostas &=, |=, ^=, <<= e >>=. Por exemplo, 0b1100 & 0b1010 = 0b1000, 0b1100 | 0b1010 = 0b1110, 0b1100 ^ 0b1010 = 0b0110 e 1 << 3 = 0b1000.

## 6. Escreva um trecho de programa em linguagem C mostrando como utilizar o operador & (AND bit a bit). Para isso, declare as variáveis inteiras a = 5 e b = 3 e armazene o resultado da operação na variável c. Qual o valor armazenado na variável c.

```c
#include <stdio.h>

int main(void)
{
  int a = 5;      /* 0101 em binário */
  int b = 3;      /* 0011 em binário */
  int c = a & b;  /* 0001 em binário */

  printf("c = %d\n", c);
  return 0;
}
```

O valor armazenado em c é **1**. O AND compara bit a bit: 0101 & 0011 = 0001, porque o único bit que vale 1 nos dois números é o bit 0.

## 7. Escreva um trecho de programa em linguagem C mostrando como utilizar o operador | (OR bit a bit). Para isso, declare as variáveis inteiras a = 5 e b = 3 e armazene o resultado da operação na variável c. Qual o valor armazenado na variável c.

```c
#include <stdio.h>

int main(void)
{
  int a = 5;      /* 0101 em binário */
  int b = 3;      /* 0011 em binário */
  int c = a | b;  /* 0111 em binário */

  printf("c = %d\n", c);
  return 0;
}
```

O valor armazenado em c é **7**. O OR coloca 1 em cada bit que for 1 em pelo menos um dos números: 0101 | 0011 = 0111.

## 8. O que acontece quando um número é deslocado para a esquerda (usando <<) em C, e como isso se relaciona com a multiplicação?

O operador << move todos os bits do número para a esquerda pelo número de posições indicado, descartando os bits que saem pela esquerda e preenchendo com zeros pela direita. Como cada posição em binário vale o dobro da anterior, deslocar n posições para a esquerda equivale a multiplicar o número por 2 elevado a n, desde que nenhum bit significativo seja perdido. Por exemplo, 5 << 1 = 10 (0101 vira 1010), 5 << 3 = 40 e 1 << n gera uma máscara com apenas o bit n ligado, que é como os bits de registradores são normalmente referenciados (1 << 13 para o pino 13). Compiladores usam deslocamentos no lugar de multiplicações por potências de 2 porque são mais rápidos. É preciso cuidado com os limites: se o resultado não couber no tipo, bits são perdidos; deslocar um número negativo ou deslocar por um valor maior ou igual ao número de bits do tipo é comportamento indefinido; e 1 << 31 com int (com sinal) também é problemático, então se usa 1U << 31.

## 9. Como os operadores bit a bit da linguagem C podem ser utilizados para modificar o conteúdo de registradores. Escreva trechos de código para definir um bit (ajustar em nível lógico 1), limpar um bit (ajustar em nível lógico 0), alternar o estado de um bit, e verificar o estado de um bit.

Os registradores de periféricos são acessados por ponteiros para endereços fixos, e cada bit ou grupo de bits controla uma função. Para alterar apenas um bit sem modificar os outros, combina-se uma máscara (criada com <<) com os operadores |, &, ~ e ^, fazendo uma leitura, modificação e escrita do registrador:

```c
#include <stdint.h>

#define REG (*(volatile uint32_t *)0x40020814)  /* exemplo: GPIOC_ODR */
#define BIT 13

void exemplos(void)
{
  REG |= (1U << BIT);           /* define o bit 13 (coloca em 1) */

  REG &= ~(1U << BIT);          /* limpa o bit 13 (coloca em 0) */

  REG ^= (1U << BIT);           /* alterna o estado do bit 13 */

  if (REG & (1U << BIT))        /* verifica o estado do bit 13 */
    {
      /* bit 13 está em 1 */
    }
  else
    {
      /* bit 13 está em 0 */
    }
}
```

Para campos com mais de um bit, limpa-se o campo com uma máscara e depois escreve-se o novo valor, por exemplo REG = (REG & ~(3U << 26)) | (1U << 26) para colocar o valor 01 nos bits 27:26. O volatile no ponteiro é necessário para que o compilador realmente faça cada acesso ao registrador. Como essas operações são de leitura, modificação e escrita, elas não são atômicas: se uma interrupção alterar o mesmo registrador no meio, a alteração pode se perder, e por isso alguns periféricos oferecem registradores específicos para isso, como o BSRR do GPIO do STM32, que liga ou desliga pinos com uma única escrita.

## 10. Considerando o trecho de código abaixo, responda: (a) Qual é o problema fundamental com o código acima em relação ao ponteiro ptr? (b) Quais são as possíveis consequências de executar este código? Seja específico sobre os tipos de erros que podem ocorrer. (c) Proponha uma correção para o código, explicando o que sua correção faz para evitar o problema.

```c
#include <stdio.h>
#include <stdlib.h>

int main() {
    int *ptr;
    *ptr = 10;
    printf("Valor: %d\n", *ptr);
    return 0;
}
```

**(a)** O ponteiro ptr é declarado, mas nunca recebe um endereço válido. Como é uma variável local, seu valor inicial é indeterminado (lixo), e a linha *ptr = 10 tenta escrever o valor 10 num endereço desconhecido. É o chamado ponteiro não inicializado (ou "wild pointer"), e o comportamento do programa é indefinido.

**(b)** As consequências dependem do lixo que estiver em ptr. Num sistema com sistema operacional, o mais comum é uma falha de segmentação (segmentation fault), quando o endereço não pertence ao processo ou é somente leitura, e o programa é encerrado pelo sistema. Se o endereço for válido por acaso, o programa pode parecer funcionar, mas o 10 é escrito sobre outra variável ou estrutura do programa, corrompendo dados de forma silenciosa e causando erros difíceis de rastrear, inclusive em outros pontos do código; também pode corromper a pilha e causar falhas no retorno de funções. Num microcontrolador sem proteção de memória, a escrita pode alterar a RAM, um registrador de periférico ou gerar uma HardFault. O compilador pode até avisar (-Wuninitialized) ou, com otimizações, gerar um código diferente do esperado, já que o comportamento é indefinido.

**(c)** O ponteiro precisa apontar para uma memória válida antes de ser usado. Uma correção é fazê-lo apontar para uma variável existente; outra é alocar memória dinamicamente, verificando se a alocação deu certo e liberando depois:

```c
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
  int valor;
  int *ptr = &valor;          /* aponta para uma variável válida */
  *ptr = 10;
  printf("Valor: %d\n", *ptr);

  int *ptr2 = malloc(sizeof(int));   /* alternativa: alocação dinâmica */
  if (ptr2 == NULL)
    {
      return 1;               /* falha na alocação */
    }
  *ptr2 = 10;
  printf("Valor: %d\n", *ptr2);
  free(ptr2);

  return 0;
}
```

Na primeira forma, ptr recebe o endereço de valor, então a escrita vai para uma área reservada para isso. Na segunda, malloc reserva espaço para um int e devolve seu endereço; a verificação de NULL trata o caso de falta de memória e o free devolve a memória ao final. Também é boa prática inicializar ponteiros com NULL quando ainda não há um endereço, porque o acesso a NULL falha de forma previsível em vez de corromper dados aleatórios. Em sistemas embarcados, a primeira forma costuma ser a preferida, já que a alocação dinâmica é evitada.

## 11. O que são modificadores de tipo e armazenamento da linguagem C? Inclua trechos de código ilustrando a utilização destes modificadores.

Os modificadores de tipo alteram o tamanho, o sinal ou o comportamento de um tipo básico: signed e unsigned definem se o tipo tem sinal (um unsigned char vai de 0 a 255, um signed char de -128 a 127); short e long alteram o tamanho dos inteiros; e os qualificadores const e volatile mudam como a variável pode ser usada (const impede a alteração pelo programa e volatile avisa o compilador que o valor pode mudar fora do controle do programa, obrigando-o a ler e escrever na memória a cada acesso). Os especificadores de armazenamento definem onde a variável fica, quanto tempo existe e quem pode vê-la: auto é o padrão das variáveis locais (existem só durante a função); register sugere que a variável fique num registrador (hoje os compiladores ignoram a sugestão); static, numa variável local, faz ela existir durante todo o programa e manter o valor entre chamadas, e numa global ou função, restringe a visibilidade ao próprio arquivo; extern declara uma variável ou função definida em outro arquivo, sem reservar memória.

```c
#include <stdint.h>

unsigned int contador_positivo;        /* sem sinal: só valores >= 0 */
long int valor_grande;                 /* inteiro com tamanho estendido */
short int valor_pequeno;               /* inteiro com tamanho reduzido */

const float PI = 3.14159f;             /* não pode ser alterada */
volatile uint32_t g_flag_isr;          /* alterada por uma interrupção */

extern int g_config;                   /* definida em outro arquivo .c */

static int g_privado;                  /* global visível só neste arquivo */

static void funcao_interna(void)       /* função visível só neste arquivo */
{
}

int conta_chamadas(void)
{
  auto int temporario = 0;             /* local comum (auto é o padrão) */
  register int i;                      /* sugestão de uso de registrador */
  static int chamadas = 0;             /* mantém o valor entre chamadas */

  for (i = 0; i < 10; i++)
    {
      temporario += i;
    }

  chamadas++;
  return chamadas;
}
```

## 12. Qual a função da palavra reservada volatile em linguagem C. Cite exemplos da sua utilização em sistemas embarcados.

O qualificador volatile informa ao compilador que o valor de uma variável pode mudar a qualquer momento por algo que ele não enxerga no código, como o hardware ou uma interrupção. Com isso, o compilador é obrigado a ler a variável da memória toda vez que ela aparece no código e a escrever toda vez que ela é alterada, sem guardar o valor num registrador, sem eliminar acessos que pareçam desnecessários e sem reordená-los entre si. Sem volatile, com otimização ligada, o compilador pode ler a variável uma vez antes de um laço e nunca mais, ou eliminar escritas cujo resultado ele acha que ninguém usa. Em sistemas embarcados, os usos típicos são: registradores de periféricos, como #define GPIOC_ODR (*(volatile uint32_t *)0x40020814), para que cada leitura de um registrador de estado realmente consulte o hardware e cada escrita realmente aconteça; variáveis compartilhadas entre uma interrupção e o programa principal, como um contador de ticks (volatile uint32_t g_ticks;) incrementado pelo SysTick ou uma flag (volatile int g_pronto;) que o main espera em while (!g_pronto); variáveis alteradas por DMA; e variáveis compartilhadas entre tarefas de um RTOS. Um laço de atraso feito com contador (for (volatile int i = 0; i < 100000; i++);) também usa volatile para que o compilador não remova o laço. É importante notar que volatile não torna as operações atômicas: g_contador++ continua sendo leitura, soma e escrita, e pode ser interrompido no meio.

## 13. Descreva a estrutura geral de um arquivo ELF e explique a função das principais seções e tabelas (cabeçalho ELF, tabela de seções, tabela de símbolos, tabela de realocação). Como essas seções e tabelas contribuem para o processo de linking e carregamento do programa?

O ELF (Executable and Linkable Format) é o formato usado em Linux e em toolchains como o arm-none-eabi-gcc para arquivos objeto, executáveis e bibliotecas compartilhadas. Ele começa com o cabeçalho ELF, que identifica o arquivo (o "número mágico" 0x7F 'E' 'L' 'F'), a classe (32 ou 64 bits), a ordem dos bytes, o tipo (objeto realocável, executável ou biblioteca compartilhada), a arquitetura (x86-64, ARM), o endereço do ponto de entrada e a posição das outras tabelas no arquivo. A tabela de cabeçalhos de programa (program headers) descreve os segmentos, isto é, os blocos que devem ser carregados na memória para executar o programa, com o endereço e as permissões de cada um; ela é usada pelo carregador. A tabela de seções (section headers) descreve as seções, usadas pelo linker e pelas ferramentas: .text (código), .data (variáveis inicializadas), .bss (variáveis zeradas, que não ocupam espaço no arquivo), .rodata (constantes), .symtab, .strtab, .rel/.rela e as seções de depuração (.debug_*), com o endereço (VMA/LMA), o tamanho e os atributos de cada uma. A tabela de símbolos (.symtab) lista os nomes de funções e variáveis com o endereço, o tamanho, o tipo e se são locais, globais, fracos ou indefinidos (usados mas definidos em outro arquivo). A tabela de realocação (.rel.text, .rela.text) lista os pontos do código e dos dados que dependem de endereços ainda desconhecidos, como uma chamada a uma função de outro arquivo, e diz como corrigi-los. No linking, o linker usa as tabelas de seções para juntar as seções de mesmo tipo de todos os objetos, usa as tabelas de símbolos para associar cada referência indefinida à sua definição, e usa as tabelas de realocação para preencher os endereços finais no código. No carregamento, o carregador do sistema operacional (ou o gravador, no caso de um microcontrolador, a partir do .bin gerado do ELF) usa os cabeçalhos de programa para copiar cada segmento para o endereço certo e começa a execução no ponto de entrada indicado no cabeçalho.

## 14. Explique a diferença entre arquivos ELF executáveis (executables), arquivos objeto (object files) e bibliotecas compartilhadas (shared libraries). Quais são as características distintas de cada tipo e como eles são usados no processo de desenvolvimento e execução de software?

Os três usam o formato ELF, mas com papéis diferentes. O arquivo objeto (.o), ou objeto realocável, é o resultado da compilação de um único arquivo .c: contém o código e os dados daquele módulo, mas com endereços provisórios (cada seção começa em 0), referências a funções e variáveis de outros arquivos ainda não resolvidas, e uma tabela de realocação que indica onde esses endereços precisam ser preenchidos. Ele não pode ser executado; serve de entrada para o linker, e um conjunto deles pode ser agrupado numa biblioteca estática (.a). O executável é o resultado do linking: todas as referências estão resolvidas, cada seção tem seu endereço definitivo e o cabeçalho indica o ponto de entrada; ele contém os cabeçalhos de programa que o carregador usa para colocá-lo na memória e executá-lo. Pode ser estático (com todo o código de bibliotecas embutido) ou dinâmico (dependendo de bibliotecas compartilhadas). A biblioteca compartilhada (.so no Linux, equivalente às DLLs do Windows) contém código compilado de forma independente de posição (PIC) para poder ser carregado em qualquer endereço, e é ligada ao programa só no momento da execução, pelo carregador dinâmico (ld-linux). Assim, uma única cópia da biblioteca, como a libc.so.6, pode ser usada por vários programas ao mesmo tempo, economizando disco e memória, e pode ser atualizada sem recompilar os programas; o custo é um pequeno atraso no carregamento e nas chamadas (via PLT). No desenvolvimento, compila-se cada .c em .o, liga-se os .o com as bibliotecas para gerar o executável e, na execução, o sistema carrega o executável e as bibliotecas compartilhadas de que ele depende. Em microcontroladores sem sistema operacional, não há bibliotecas compartilhadas: o executável é sempre ligado estaticamente.

## 15. Em sistemas embarcados, é crucial usar tipos de dados de tamanho fixo (como uint8_t, uint16_t e uint32_t) para garantir a portabilidade e o uso eficiente da memória. Escreva um programa em C que defina uma estrutura para representar os dados de um sensor de temperatura. A estrutura deve conter os seguintes campos: status: Status do sensor (8 bits); temperature: Temperatura em graus Celsius (16 bits); humidity: Umidade relativa (16 bits); sensor_id: Identificador único do sensor (32 bits). Use os tipos de dados de tamanho fixo apropriados para cada campo. Em seguida, calcule o tamanho total da estrutura usando o operador sizeof. Discuta como o alinhamento de memória pode afetar o tamanho da estrutura e como você pode usar diretivas de compilação (como #pragma pack) para controlar o alinhamento. Explique por que é importante usar tipos de dados de tamanho fixo em sistemas embarcados e como o alinhamento de memória pode afetar o tamanho das estruturas. Discuta as vantagens e desvantagens de usar #pragma pack para controlar o alinhamento.

```c
#include <stdint.h>
#include <stdio.h>

typedef struct
{
  uint8_t  status;        /* 8 bits  */
  int16_t  temperature;   /* 16 bits, com sinal: pode ser negativa */
  uint16_t humidity;      /* 16 bits */
  uint32_t sensor_id;     /* 32 bits */
} sensor_t;

#pragma pack(push, 1)
typedef struct
{
  uint8_t  status;
  int16_t  temperature;
  uint16_t humidity;
  uint32_t sensor_id;
} sensor_packed_t;
#pragma pack(pop)

int main(void)
{
  printf("sizeof(sensor_t)        = %zu\n", sizeof(sensor_t));
  printf("sizeof(sensor_packed_t) = %zu\n", sizeof(sensor_packed_t));
  return 0;
}
```

Saída (tanto no PC x86-64 quanto no ARM Cortex-M4):

```
sizeof(sensor_t)        = 12
sizeof(sensor_packed_t) = 9
```

Somando os campos, seriam 1 + 2 + 2 + 4 = 9 bytes, mas a estrutura normal ocupa 12. Isso acontece por causa do alinhamento: o compilador coloca cada campo num endereço múltiplo do seu tamanho, porque muitos processadores acessam dados alinhados mais rápido, e alguns nem conseguem acessar dados desalinhados. Assim, status fica no byte 0, o compilador insere 1 byte de preenchimento (padding) para temperature começar no byte 2, humidity fica no byte 4, mais 2 bytes de preenchimento para sensor_id começar no byte 8 (múltiplo de 4), e sensor_id ocupa os bytes 8 a 11, totalizando 12. Com #pragma pack(1), o compilador remove o preenchimento e a estrutura fica com 9 bytes. Outra forma de economizar sem desalinhar é reordenar os campos do maior para o menor (sensor_id, temperature, humidity, status), o que deixa só preenchimento no final.

Os tipos de tamanho fixo são importantes porque o tamanho de int, short e long depende da arquitetura e do compilador (um int tem 16 bits em microcontroladores de 8 e 16 bits e 32 bits no ARM, e um long tem 64 bits no Linux x86-64 e 32 bits no ARM). Em sistemas embarcados, os dados precisam ter um tamanho exato para corresponder aos registradores do hardware, aos protocolos de comunicação e aos formatos de arquivos e pacotes, e também para não desperdiçar memória, que é escassa. Com uint8_t, int16_t e uint32_t, o mesmo código se comporta igual em qualquer plataforma. O alinhamento afeta o tamanho das estruturas porque o preenchimento depende da ordem dos campos e das regras da arquitetura, o que pode desperdiçar memória em vetores grandes de estruturas e fazer com que a mesma estrutura tenha tamanhos diferentes em plataformas diferentes.

As vantagens do #pragma pack são economizar memória e garantir um layout exato, byte a byte, o que é necessário para mapear pacotes de protocolos de comunicação, cabeçalhos de arquivos ou dados trocados entre sistemas diferentes. As desvantagens são que os acessos a campos desalinhados ficam mais lentos (o processador pode precisar de vários acessos ou o compilador gera código extra), alguns processadores (como o Cortex-M0 e certas instruções do Cortex-M4, como LDRD e LDM) geram uma falha ao acessar dados desalinhados, ponteiros para campos de uma estrutura empacotada podem causar acessos desalinhados inesperados, e a diretiva não é padrão do C, variando entre compiladores. Por isso, o recomendado é usar #pragma pack só onde o layout exato é necessário, como na comunicação, e manter as estruturas internas com o alinhamento natural.
