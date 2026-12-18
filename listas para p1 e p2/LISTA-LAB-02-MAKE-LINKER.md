# Lista Lab 02 — Make e Linker Script

## 1. Qual é a principal função do utilitário make?

**(b)** Automatizar o processo de compilação e construção de projetos de software.

## 2. Qual arquivo o make normalmente procura para encontrar as regras de construção?

**(c)** Makefile ou makefile

## 3. Em um Makefile, qual símbolo é usado para indicar um comentário?

**(c)** #

## 4. Em uma regra do Makefile, qual parte especifica o arquivo ou arquivos que serão gerados ou atualizados?

**(b)** Alvo (Target)

## 5. Qual das seguintes opções descreve corretamente o conceito de "dependência" em um Makefile?

**(b)** Os arquivos que o alvo (target) depende para ser construído ou atualizado.

## 6. Qual variável automática em um Makefile representa o nome completo do alvo (target) atual?

**(a)** $@

## 7. Qual variável automática em um Makefile representa o nome do primeiro pré-requisito (dependência)?

**(b)** $<

## 8. Qual variável automática em um Makefile contém a lista de todos os pré-requisitos (dependências) que são mais novos que o alvo (target), com duplicatas removidas?

**(d)** $?

## 9. Qual variável automática é especialmente útil quando você precisa incluir todos os pré-requisitos em uma linha de comando, mesmo que alguns já estejam atualizados?

**(c)** $^

## 10. Se você tem uma regra como "programa: arquivo1.o arquivo2.o arquivo3.o", qual seria o valor de $@ dentro da receita para essa regra?

**(d)** programa

## 11. Identifique as regras explícitas do Makefile abaixo. Explique o que cada regra faz e como ela contribui para a construção do executável programa. Detalhe o papel das dependências e comandos em cada regra. Além disso, explique como a substituição de "gcc -o programa main.o funcoes.o" por "gcc -o $@ $^" alteraria a regra e quais as vantagens dessa mudança.

```makefile
programa: main.o funcoes.o
	gcc -o programa main.o funcoes.o

main.o: main.c
	gcc -c main.c

funcoes.o: funcoes.c funcoes.h
	gcc -c funcoes.c
```

O Makefile tem três regras explícitas, ou seja, regras que nomeiam diretamente o alvo e suas dependências. A primeira, programa: main.o funcoes.o, é a regra de ligação: o alvo é o executável programa, que depende dos dois arquivos objeto, e a receita chama o gcc para ligá-los. Por ser a primeira regra do arquivo, é o alvo padrão executado quando se digita só make. A segunda, main.o: main.c, compila main.c em main.o com gcc -c (compilar sem ligar), e é refeita sempre que main.c for mais novo que main.o. A terceira, funcoes.o: funcoes.c funcoes.h, compila funcoes.c em funcoes.o, e depende também de funcoes.h para que o objeto seja recompilado quando o cabeçalho mudar. O make monta uma árvore de dependências: para construir programa, verifica primeiro main.o e funcoes.o, refaz apenas os que estiverem desatualizados em relação às suas fontes (comparando as datas de modificação) e, se algum objeto mudou, liga o programa de novo. Assim, mudar só funcoes.c recompila só funcoes.o e refaz a ligação, sem recompilar main.c. Um detalhe: main.c provavelmente também inclui funcoes.h, então o ideal seria main.o: main.c funcoes.h, senão uma mudança no cabeçalho não recompila main.o.

Trocar a receita por gcc -o $@ $^ não muda o resultado: $@ é substituído pelo nome do alvo (programa) e $^ pela lista de todos os pré-requisitos sem duplicatas (main.o funcoes.o), então o comando executado é o mesmo. A vantagem é não repetir nomes: se um novo objeto for acrescentado à linha de dependências, ou o executável mudar de nome, basta alterar a primeira linha da regra, e a receita continua correta, evitando erros de esquecer de atualizar um dos lugares. Também deixa a receita genérica, podendo ser reaproveitada em outras regras ou combinada com variáveis.

## 12. O Makefile abaixo utiliza uma regra implícita. Explique o que são regras implícitas e como o make as utiliza. Detalhe o significado de .SUFFIXES, %, $@ e $< neste contexto. Forneça um exemplo de como esta regra implícita seria aplicada para compilar um arquivo chamado modulo.c em modulo.o, e quais comandos seriam executados pelo make.

```makefile
.SUFFIXES: .c .o

%.o: %.c
	gcc -c $< -o $@
```

Regras implícitas são regras genéricas, que dizem como construir um tipo de arquivo a partir de outro, sem nomear cada arquivo. Quando o make precisa de um alvo que não tem uma regra explícita, ele procura uma regra implícita cujo padrão combine com o nome do alvo e verifica se o pré-requisito correspondente existe. O make já traz várias regras implícitas embutidas (por exemplo, para gerar .o a partir de .c com $(CC) e $(CFLAGS)), e o Makefile pode definir as suas, como neste caso. A diretiva .SUFFIXES declara a lista de sufixos conhecidos usados pelas regras de sufixo, a forma antiga de regra implícita (como .c.o:); aqui ela declara .c e .o. A regra %.o: %.c é uma regra de padrão (pattern rule), a forma moderna: o % casa com qualquer sequência de caracteres (o "radical" do nome), e o mesmo radical é usado nos dois lados, então ela significa "qualquer arquivo X.o pode ser gerado a partir de X.c". Na receita, $< é o primeiro pré-requisito (o .c) e $@ é o alvo (o .o). Para compilar modulo.c em modulo.o, ao pedir make modulo.o (ou quando outra regra depender de modulo.o), o make casa modulo.o com %.o, o radical é modulo, o pré-requisito é modulo.c, e se modulo.o não existir ou for mais antigo que modulo.c ele executa:

```
gcc -c modulo.c -o modulo.o
```

## 13. Suponha que você queira generalizar o Makefile abaixo para compilar vários arquivos .c em um diretório lib/. Discuta se seria mais vantajoso usar regras explícitas ou implícitas para compilar os arquivos em lib/. Apresente as vantagens e desvantagens de cada abordagem, considerando a manutenção do Makefile e a flexibilidade para adicionar ou remover arquivos da compilação. Se optar por regras implícitas, mostre como você modificaria o Makefile para implementar essa abordagem.

```makefile
programa: main.o lib/funcoes.o
	gcc -o programa main.o lib/funcoes.o

main.o: main.c
	gcc -c main.c

lib/funcoes.o: lib/funcoes.c lib/funcoes.h
	gcc -c lib/funcoes.c
```

Com regras explícitas, cada arquivo tem a sua regra, com as dependências exatas e, se necessário, opções específicas. A vantagem é o controle total e a clareza para projetos pequenos; a desvantagem é a manutenção: para cada arquivo novo em lib/ é preciso acrescentar uma regra e atualizar a lista do executável, as receitas se repetem, e é fácil esquecer uma dependência ou errar um nome. Com regras implícitas (de padrão), uma única regra compila qualquer .c em .o, e a lista de arquivos pode até ser gerada automaticamente. A vantagem é que adicionar ou remover arquivos não exige mexer no Makefile, as opções de compilação ficam num lugar só e o arquivo fica curto; as desvantagens são que casos especiais precisam de regras próprias, o Makefile fica um pouco menos óbvio para quem não conhece o make, e as dependências de cabeçalhos precisam ser geradas automaticamente (com -MMD -MP) para não se perderem. Para um diretório com vários arquivos, as regras implícitas são mais vantajosas. Uma versão possível:

```makefile
CC      = gcc
CFLAGS  = -Wall -O2 -Ilib
SRCS    = main.c $(wildcard lib/*.c)
OBJS    = $(SRCS:.c=.o)
DEPS    = $(OBJS:.o=.d)

programa: $(OBJS)
	$(CC) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

-include $(DEPS)

clean:
	rm -f programa $(OBJS) $(DEPS)

.PHONY: clean
```

O wildcard encontra todos os .c de lib/, a substituição $(SRCS:.c=.o) gera a lista de objetos, a regra %.o: %.c compila cada um (inclusive lib/funcoes.c em lib/funcoes.o, porque o % casa também com o diretório) e as opções -MMD -MP geram arquivos .d com as dependências de cabeçalhos, incluídos com -include. Para acrescentar um módulo basta criar o arquivo em lib/.

## 14. Considerando o trecho arquivo Makefile abaixo responda:

```makefile
# Ferramentas do toolchain
CC = arm-none-eabi-gcc
RM = rm -rf

# Diretorios arquivos objeto e de lista de dependencias serao salvos
OBJDIR = build DEPDIR = .deps

# Arquivos a serem compilados
SRCS = src/startup.c \
       src/main.c

#Flags do compilador
CFLAGS = -mcpu=cortex-m4 -mthumb -Wall -O0
DEPFLAGS = -MMD -MP -MF $(DEPDIR)/$*.d

# Gera lista de arquivos objeto e cria diretorio onde serao salvos
OBJS = $(patsubst %.c, $(OBJDIR)/%.o, $(SRCS))
$(shell mkdir -p $(dir $(OBJS)) > /dev/null)

# Gera lista de arquivos de lista dependencia e cria diretorio onde serao salvos
DEPS = $(patsubst %, $(DEPDIR)/%.d, $(SRCS))
$(shell mkdir -p $(dir $(DEPS)) > /dev/null)

# Regra para gerar arquivos objetos realocaveis
$(OBJDIR)/%.o: %.c $(DEPDIR)/%.d
	$(CC) -c $(CFLAGS) $(DEPFLAGS) $< -o $@

# Cria um target vazio para cada arquivo de dependencia possivel
$(DEPS):

# Inclui conteudo dos arquivos de dependencia
include $(DEPS)

clean:
	$(RM) $(OBJDIR) $(DEPDIR)
```

### (a) Qual é a função do CC no Makefile e por que foi escolhido o arm-none-eabi-gcc como compilador?

CC é a variável que guarda o nome do compilador C usado nas receitas ($(CC)). Centralizar o nome numa variável permite trocar de compilador alterando uma única linha. Foi escolhido o arm-none-eabi-gcc porque o projeto é para um microcontrolador ARM Cortex-M4 (o STM32F411) e precisa de um compilador cruzado: ele roda no PC (x86-64), mas gera código para ARM. O nome indica a arquitetura de destino (arm), a ausência de sistema operacional (none, ou seja, bare-metal) e a interface binária usada (eabi, Embedded Application Binary Interface). O gcc comum do PC geraria código x86, que não roda no microcontrolador.

### (b) O que acontece se o comando RM for alterado para rm -f? Quais arquivos ou diretórios seriam afetados?

O rm -f remove apenas arquivos; sem a opção -r (recursiva), ele não apaga diretórios. Como a regra clean usa $(RM) $(OBJDIR) $(DEPDIR), e esses são diretórios (build e .deps), o comando falharia com a mensagem "Is a directory" (o -f só evita perguntas e erros de arquivos inexistentes) e nem os diretórios nem os arquivos .o e .d dentro deles seriam apagados. Com rm -rf, os diretórios são apagados junto com todo o conteúdo.

### (c) Qual é o objetivo de ter diretórios separados para arquivos objeto, OBJDIR, e arquivos de dependência, DEPDIR?

Separar os arquivos gerados dos arquivos-fonte mantém o diretório do código limpo, facilita a limpeza (basta apagar dois diretórios no clean), facilita ignorar esses arquivos no controle de versão (uma linha no .gitignore para cada diretório) e evita misturar tipos diferentes de arquivo. Os .o são resultado da compilação e os .d são listas de dependências de cabeçalhos usadas só pelo make, então mantê-los separados deixa a organização mais clara. Também permite ter, se necessário, várias configurações de build em diretórios diferentes. Um detalhe do trecho: a linha OBJDIR = build DEPDIR = .deps, do jeito que está, define OBJDIR com o texto inteiro "build DEPDIR = .deps" e deixa DEPDIR vazio; as duas atribuições precisam estar em linhas separadas.

### (d) Como o Makefile garante que os diretórios build e .deps são criados antes da compilação?

Pelas linhas $(shell mkdir -p $(dir $(OBJS)) > /dev/null) e $(shell mkdir -p $(dir $(DEPS)) > /dev/null). A função $(shell ...) executa o comando no momento em que o make lê o Makefile, antes de qualquer regra ser executada. A função $(dir ...) extrai o diretório de cada arquivo da lista (por exemplo, build/src/ para build/src/main.o), e o mkdir -p cria esses diretórios, incluindo os intermediários, sem dar erro se já existirem. Assim, quando a regra de compilação rodar, o diretório de destino de cada .o e .d já existe.

### (e) O que deve ser feito se um novo arquivo de código fonte precisar ser adicionado ao projeto?

Basta acrescentar o caminho do novo arquivo .c à variável SRCS (por exemplo, src/uart.c, com a barra invertida no final da linha anterior para continuar a lista). As listas OBJS e DEPS são geradas automaticamente a partir de SRCS, os diretórios são criados pelas linhas com mkdir e a regra de padrão $(OBJDIR)/%.o: %.c compila o novo arquivo sem precisar de uma regra própria. Para o arquivo entrar no executável, a regra de ligação (que não aparece no trecho) também deve usar $(OBJS).

### (f) Como o Makefile garante que todos os arquivos fonte listados em SRCS serão compilados?

A variável OBJS é gerada a partir de SRCS, com um objeto para cada fonte (build/src/startup.o e build/src/main.o). A regra de ligação do executável (que não aparece no trecho, mas viria em seguida) depende de $(OBJS), e para cada um desses objetos o make aplica a regra de padrão $(OBJDIR)/%.o: %.c, que compila o .c correspondente. Como todos os objetos são pré-requisitos do alvo final, o make verifica e, se necessário, compila cada um deles. No trecho apresentado não há essa regra final; como a primeira regra do arquivo seria a de padrão (que não é alvo padrão), seria preciso ter uma regra como all: $(OBJS) ou a do .elf no início para que make, sozinho, compilasse tudo.

### (g) O que cada uma das flags -mcpu=cortex-m4, -mthumb, -Wall e -O0 significa?

A -mcpu=cortex-m4 diz ao compilador para gerar código para o processador Cortex-M4, usando as instruções disponíveis nele e otimizando para ele. A -mthumb indica que o código deve usar o conjunto de instruções Thumb (Thumb-2), o único que o Cortex-M executa. A -Wall liga a maior parte dos avisos do compilador (variáveis não usadas, não inicializadas, conversões suspeitas, funções sem protótipo), ajudando a encontrar erros. A -O0 desliga as otimizações: o código gerado corresponde diretamente ao fonte, linha a linha, o que facilita a depuração, mas é maior e mais lento.

### (h) Quais poderiam ser as consequências de mudar a flag -O0 para -O2?

Com -O2, o compilador aplica a maior parte das otimizações: mantém variáveis em registradores, elimina código e acessos considerados desnecessários, reordena instruções, faz inlining de funções e pode substituir laços por chamadas como memcpy e memset. O código fica menor e muito mais rápido. Por outro lado, a depuração fica mais difícil (variáveis "optimized out", execução que pula linhas), e erros escondidos no código passam a aparecer: variáveis compartilhadas com interrupções ou registradores sem volatile podem ser lidas uma única vez, fazendo o programa travar em laços de espera; laços de atraso feitos com contadores podem ser removidos; e, num projeto sem biblioteca C (-nostdlib), a troca de laços por memcpy/memset pode gerar erros de ligação, como visto no Lab 03. O tempo de compilação também aumenta.

### (i) O que faz a linha $(patsubst %.c, $(OBJDIR)/%.o, $(SRCS)) e como ela influencia o processo de compilação?

A função patsubst substitui um padrão em cada palavra de uma lista. Aqui, para cada arquivo de SRCS que termina em .c, ela troca o .c por .o e acrescenta o prefixo $(OBJDIR)/, mantendo o caminho do meio. Assim, src/startup.c vira build/src/startup.o e src/main.c vira build/src/main.o. O resultado é guardado em OBJS, que define os arquivos objeto que o projeto precisa e onde eles ficam. É essa lista que é usada para criar os diretórios e que serve de pré-requisito para a ligação; cada item dela casa com a regra $(OBJDIR)/%.o: %.c, o que faz o make compilar os fontes e guardar os objetos no diretório build, sem misturá-los com o código.

### (j) Por que a regra de compilação $(OBJDIR)/%.o: %.c $(DEPDIR)/%.d inclui os arquivos de dependência como pré-requisitos?

Para garantir que o objeto seja recompilado se o arquivo de dependências correspondente não existir (por exemplo, se o diretório .deps foi apagado). Sem o .d, o make não saberia de quais cabeçalhos o objeto depende, e uma mudança num cabeçalho poderia não causar a recompilação. Como existe uma regra vazia para cada arquivo de $(DEPS), o make não reclama quando o .d ainda não existe: ele o trata como um alvo que "foi atualizado" e, por isso, recompila o objeto, e a compilação (com -MMD -MF) gera o .d de novo. É uma técnica conhecida para geração automática de dependências. Um detalhe do trecho: o DEPFLAGS grava em $(DEPDIR)/$*.d (por exemplo, .deps/src/main.d), mas a lista DEPS é gerada com o .c mantido no nome (.deps/src/main.c.d); para a técnica funcionar, os nomes precisam coincidir, por exemplo com DEPS = $(patsubst %.c, $(DEPDIR)/%.d, $(SRCS)).

### (k) Como a inclusão de dependências através da linha -include $(DEPS) melhora o processo de build?

Os arquivos .d gerados pelo compilador (com -MMD -MP) contêm regras como build/src/main.o: src/main.c src/board.h src/gpio.h, listando todos os cabeçalhos que cada fonte inclui. Ao incluí-los no Makefile, o make passa a conhecer essas dependências sem que elas sejam escritas à mão, e recompila automaticamente cada objeto quando qualquer cabeçalho usado por ele for alterado. Isso evita builds incorretos, em que um cabeçalho muda e parte do código continua compilada com a versão antiga, e evita a necessidade de fazer make clean a cada mudança. O hífen em -include faz o make ignorar, sem erro, os .d que ainda não existem (como na primeira compilação). A opção -MP acrescenta regras vazias para cada cabeçalho, o que evita erro quando um cabeçalho é apagado ou renomeado.

### (l) O que aconteceria se a linha include $(DEPS) não estivesse presente no Makefile?

O make só conheceria as dependências escritas diretamente nas regras, ou seja, cada objeto dependeria apenas do seu .c (e do .d). Se um cabeçalho fosse alterado (por exemplo, mudando o valor de uma constante ou o layout de uma estrutura), os objetos que o incluem não seriam recompilados, e o programa seria ligado com partes compiladas com versões diferentes do cabeçalho, gerando erros difíceis de encontrar ou comportamentos inesperados. Seria preciso lembrar de fazer make clean e recompilar tudo a cada mudança em cabeçalhos. Os arquivos .d continuariam sendo gerados, mas não seriam usados.

### (m) Qual é a razão para ter uma regra clean no Makefile?

A regra clean remove os arquivos gerados pelo build (objetos, dependências, executáveis), deixando apenas os arquivos-fonte. Ela é usada para forçar uma recompilação completa, por exemplo quando se mudam as opções de compilação (CFLAGS) ou o compilador, já que o make não percebe essas mudanças pelas datas dos arquivos; para resolver problemas de builds inconsistentes; para liberar espaço; e para preparar o diretório antes de compactar ou versionar o projeto. Como não gera um arquivo chamado clean, o ideal é declará-la como .PHONY: clean, para que funcione mesmo se existir um arquivo com esse nome.

### (n) O que o comando $(RM) $(OBJDIR) $(DEPDIR) realiza durante a execução da regra clean?

Com as variáveis substituídas, o comando executado é rm -rf build .deps. Ele apaga recursivamente (-r) os diretórios build e .deps com todo o conteúdo, ou seja, todos os arquivos objeto e todos os arquivos de dependências, sem pedir confirmação e sem dar erro se eles não existirem (-f). Os arquivos-fonte em src/ não são afetados.

### (o) Como o Makefile poderia ser modificado para lidar com erros durante o processo de compilação, garantindo que o usuário seja notificado adequadamente?

Por padrão, o make já para quando um comando retorna erro (código de saída diferente de zero) e mostra a mensagem do compilador. Algumas melhorias são: acrescentar a diretiva .DELETE_ON_ERROR:, que apaga o alvo se a receita falhar no meio, evitando que um .o corrompido seja considerado atualizado; mostrar mensagens claras em cada etapa com @echo; capturar a falha e imprimir uma mensagem própria, como em $(CC) ... || (echo "Erro ao compilar $<"; exit 1); usar -Werror nas flags para que avisos também interrompam o build; e verificar pré-requisitos com funções do make, como $(if $(shell which $(CC)),,$(error Compilador $(CC) não encontrado)), que interrompe o make com uma mensagem antes de começar. Também é útil registrar a saída num arquivo de log.

### (p) O que o uso de $(shell mkdir -p ...) em combinação com > /dev/null implica sobre a maneira como o Makefile lida com a criação de diretórios?

Implica que os diretórios são criados sempre, toda vez que o Makefile é lido, antes de qualquer regra e independentemente do alvo pedido (até no make clean), em vez de serem tratados como alvos com regras próprias. O mkdir -p torna a operação segura e idempotente: cria os diretórios intermediários e não dá erro se eles já existirem. O > /dev/null descarta a saída padrão do comando, para que nada seja inserido no Makefile, já que o resultado de $(shell) é colocado no lugar da chamada. As mensagens de erro (saída de erro) não são descartadas, então se o mkdir falhar (por exemplo, por falta de permissão) o usuário ainda vê o aviso, mas o make não para por causa disso. É uma solução simples, com o custo de executar o comando a cada leitura do Makefile.

## 15. Altere o Makefile acima para que a lista de arquivos a serem compilados seja gerada automaticamente.

Basta trocar a lista escrita à mão em SRCS por uma busca automática. Com a função wildcard (que não é recursiva) ou com o comando find (que busca também em subdiretórios):

```makefile
# Ferramentas do toolchain
CC = arm-none-eabi-gcc
RM = rm -rf

# Diretorios
OBJDIR = build
DEPDIR = .deps

# Arquivos a serem compilados: todos os .c de src/ (gerado automaticamente)
SRCS = $(wildcard src/*.c)
# alternativa recursiva, incluindo subdiretorios de src/:
# SRCS = $(shell find src -name '*.c')

# Flags do compilador
CFLAGS = -mcpu=cortex-m4 -mthumb -Wall -O0
DEPFLAGS = -MMD -MP -MF $(DEPDIR)/$*.d

OBJS = $(patsubst %.c, $(OBJDIR)/%.o, $(SRCS))
$(shell mkdir -p $(dir $(OBJS)) > /dev/null)

DEPS = $(patsubst %.c, $(DEPDIR)/%.d, $(SRCS))
$(shell mkdir -p $(dir $(DEPS)) > /dev/null)

$(OBJDIR)/%.o: %.c $(DEPDIR)/%.d
	$(CC) -c $(CFLAGS) $(DEPFLAGS) $< -o $@

$(DEPS):

-include $(DEPS)

clean:
	$(RM) $(OBJDIR) $(DEPDIR)

.PHONY: clean
```

Agora, qualquer arquivo .c colocado em src/ entra automaticamente na compilação, sem alterar o Makefile. Aproveitei para separar OBJDIR e DEPDIR em duas linhas, corrigir a geração de DEPS para os nomes coincidirem com os gerados por DEPFLAGS, usar -include e declarar o clean como .PHONY.

## 16. Qual é a principal função de um linker script em um projeto de microcontrolador STM32?

**(b)** Alocar seções de código e dados na memória do microcontrolador.

## 17. Qual seção em um linker script é usada para definir a localização do código executável?

**(c)** .text

## 18. Qual é o propósito da diretiva ORIGIN em um linker script?

**(b)** Especificar o endereço inicial de uma região de memória.

## 19. Qual das seguintes opções descreve corretamente a seção .bss?

**(c)** Contém dados não inicializados que serão zerados na inicialização do programa.

## 20. Qual ferramenta é comumente usada para criar o arquivo binário final a partir dos arquivos objeto e do linker script?

**(c)** Linker

## 21. Explique a importância de um linker script ao trabalhar com microcontroladores STM32. Detalhe como ele influencia o processo de construção do firmware e a alocação de memória.

Num PC, o sistema operacional carrega o programa e o linker usa um script padrão. Num microcontrolador não há sistema operacional, e o programa precisa ser montado exatamente para as memórias reais do chip: a Flash começa em 0x08000000 e a SRAM em 0x20000000 no STM32, com tamanhos que variam de modelo para modelo. O linker script é o arquivo que descreve isso ao linker. No bloco MEMORY ele declara as regiões de memória (origem, tamanho e permissões) e no bloco SECTIONS diz em que ordem e em qual região cada seção vai: a tabela de vetores no início da Flash (onde o processador a procura no reset), o código e as constantes na Flash, as variáveis na SRAM, com o valor inicial da .data guardado na Flash (endereço de carga) e copiado para a SRAM no startup. Ele também define símbolos que o código de inicialização usa (início e fim da .data e da .bss, topo da pilha) e o ponto de entrada (ENTRY). Na construção do firmware, o linker usa o script para dar os endereços definitivos a todas as funções e variáveis, verificar se tudo cabe nas memórias (gerando erro de estouro se não couber) e gerar o .elf, de onde se extrai o .bin gravado na Flash. Um linker script errado gera um firmware que não inicia, com a tabela de vetores fora do lugar, variáveis com valores errados ou a pilha num endereço inválido.

## 22. Descreva as seções comuns encontradas em um linker script para STM32 (como .text, .data, .bss, .rodata) e explique o propósito de cada uma delas. Inclua exemplos de tipos de dados ou código que normalmente são alocados em cada seção.

A seção .isr_vector (ou .isr_vectors) contém a tabela de vetores, com o valor inicial da pilha e os endereços dos tratadores de reset, exceções e interrupções; fica no início da Flash, porque é lá que o processador a procura no reset. A .text contém o código executável: todas as funções do programa e das bibliotecas, como main(), reset_handler() e os tratadores de interrupção; fica na Flash. A .rodata contém dados somente leitura: variáveis const, como const uint16_t tabela_seno[256] = {...}, strings literais, como "Hello" em printf("Hello"), e tabelas geradas pelo compilador (como as de switch); fica na Flash, para não ocupar RAM. A .data contém as variáveis globais e static com valor inicial diferente de zero, como int g_a = 10; ou static int contador = 5;: elas precisam estar na SRAM (porque mudam), mas o valor inicial é guardado na Flash e copiado para a SRAM pelo código de inicialização, por isso aparece com > RAM AT> FLASH. A .bss contém as variáveis globais e static sem valor inicial ou inicializadas com zero, como int g_b; ou uint8_t buffer[512];: fica na SRAM e não ocupa espaço na Flash, porque o startup só precisa zerar a região. Além delas, costuma haver uma seção para reservar espaço para o heap e a pilha (como ._user_heap_stack) e seções auxiliares como .ARM.exidx (tabelas de desempilhamento) e .init_array (construtores).

## 23. Explique como você definiria uma região de memória específica (por exemplo, para alocar uma área para variáveis globais) usando a diretiva MEMORY em um linker script. Inclua um exemplo de sintaxe e explique cada parte da definição.

No bloco MEMORY, cada região é declarada com a sintaxe NOME (atributos) : ORIGIN = endereço, LENGTH = tamanho. O nome é usado depois nas seções; os atributos indicam o que pode ser colocado na região (r leitura, w escrita, x execução); ORIGIN é o endereço inicial; e LENGTH é o tamanho, podendo usar sufixos K e M. Para reservar uma área da SRAM do STM32F411 só para algumas variáveis globais, divide-se a SRAM em duas regiões que não se sobrepõem:

```ld
MEMORY
{
  FLASH   (rx)  : ORIGIN = 0x08000000, LENGTH = 512K
  SRAM    (rwx) : ORIGIN = 0x20000000, LENGTH = 112K
  SHARED  (rw)  : ORIGIN = 0x2001C000, LENGTH = 16K
}

SECTIONS
{
  /* ... .text, .data e .bss como de costume, em FLASH e SRAM ... */

  .shared (NOLOAD) :
  {
    . = ALIGN(4);
    *(.shared*)
    . = ALIGN(4);
  } > SHARED
}
```

Aqui a SRAM principal ficou com 112 KB (de 0x20000000 a 0x2001BFFF) e a nova região SHARED ocupa os 16 KB finais, de 0x2001C000 a 0x2001FFFF; os atributos rw indicam que ela é de dados. A seção de saída .shared junta todas as seções de entrada com o nome .shared, é posicionada na região com > SHARED e marcada NOLOAD, para não ocupar espaço no binário (ela não será inicializada). No código C, as variáveis são colocadas lá com o atributo de seção: uint8_t g_buffer_dma[4096] __attribute__((section(".shared")));. Se for preciso que essas variáveis tenham valor inicial, a seção deve usar > SHARED AT> FLASH e o startup deve copiá-la, como faz com a .data. Também é necessário lembrar que, se o topo da pilha estava no fim da SRAM, ele deve passar para o fim da nova região SRAM (0x2001C000), para a pilha não invadir a área reservada.

## 24. Discuta os desafios comuns ao criar um linker script para um microcontrolador STM32, especialmente ao lidar com diferentes regiões de memória (Flash, RAM) e periféricos. Como você abordaria esses desafios para garantir a alocação correta de código e dados?

Um primeiro desafio é acertar as regiões de memória para o modelo exato do chip, já que cada STM32 tem tamanhos e endereços diferentes, e alguns têm várias regiões de RAM (SRAM1, SRAM2, CCM, que não pode ser usada por DMA, ou memória de backup), além de setores de Flash de tamanhos diferentes. Outro é a .data, que precisa de dois endereços (VMA na RAM e LMA na Flash) e da cópia no startup, e a .bss, que precisa ser zerada; isso exige definir corretamente os símbolos usados pelo código de inicialização. Também é preciso garantir que a tabela de vetores fique no início da Flash e não seja descartada pelo --gc-sections (com KEEP), respeitar alinhamentos (4 bytes para os dados, 8 bytes para a pilha, e alinhamento especial se a tabela de vetores for movida com o VTOR), reservar espaço para heap e pilha e detectar se eles cabem, lidar com seções geradas pelas bibliotecas e pelo compilador (.init_array, .ARM.exidx) e com reservas de Flash para bootloader ou dados de configuração. Os periféricos não ficam no linker script, porque são acessados por endereços fixos definidos nos cabeçalhos do fabricante; mas buffers usados por DMA precisam ficar em regiões que o DMA alcança. Para abordar esses desafios, eu partiria do manual de referência e do datasheet do chip para preencher o bloco MEMORY, usaria um script de referência (como o gerado pelo STM32CubeIDE) para comparar, definiria símbolos para todos os limites usados no startup, usaria KEEP e ALIGN onde necessário e acrescentaria verificações com ASSERT (por exemplo, para o espaço mínimo de pilha). Depois verificaria o resultado com --print-memory-usage, o arquivo .map, o nm e o objdump -h, conferindo os endereços de VMA e LMA, a posição da tabela de vetores e o tamanho de cada seção, como fizemos no Lab 03.

## 25. Suponha que você precise otimizar o uso da memória Flash em um STM32. Descreva as etapas que você seguiria ao modificar o linker script para garantir que o código seja alocado de forma eficiente, minimizando o espaço não utilizado. Quais técnicas ou diretivas do linker script você usaria para alcançar essa otimização?

Primeiro eu mediria o uso atual, ligando com -Wl,--print-memory-usage e gerando o mapa com -Wl,-Map=projeto.map, para ver quais seções e quais arquivos ocupam mais espaço (também com arm-none-eabi-size e nm --size-sort). Em seguida, eliminaria o código e os dados não usados: compilando com -ffunction-sections e -fdata-sections, cada função e variável fica numa seção própria, e ligando com -Wl,--gc-sections o linker descarta as que ninguém referencia; para isso, o linker script precisa usar padrões como *(.text*) e *(.rodata*) e proteger com KEEP o que é usado só pelo hardware, como a tabela de vetores, e o ENTRY garante que o ponto de entrada seja mantido. Também usaria a diretiva /DISCARD/ para remover seções desnecessárias, como as tabelas de exceções de C++ (.ARM.exidx, .ARM.extab) quando não são usadas, e revisaria os ALIGN, usando só os alinhamentos necessários para não criar espaços vazios entre as seções. Para a .data, que ocupa espaço duas vezes (Flash e RAM), verificaria se alguma variável poderia ser const (indo só para a Flash) ou zerada (indo para a .bss, que não ocupa Flash). Fora do linker script, as principais técnicas complementares são compilar com -Os (otimização para tamanho), ativar LTO (-flto) para eliminar código entre arquivos, usar a newlib-nano (--specs=nano.specs) em vez da newlib completa, evitar funções pesadas como printf com ponto flutuante e usar tipos menores em tabelas constantes. Por fim, usaria a região FLASH com o LENGTH exato do chip e, se necessário, ASSERTs para avisar quando o uso passar de um limite.

## 26. Considerando o linker script disponibilizado abaixo [STM32F411CE_FLASH.ld] responda:

```ld
/* Entry Point */
ENTRY(Reset_Handler)

/* Highest address of the user mode stack */
_estack = 0x2001FFFF; /* end of RAM */

/* Generate a link error if heap and stack don't fit into RAM */
_Min_Heap_Size = 0x200; /* required amount of heap */
_Min_Stack_Size = 0x400; /* required amount of stack */

/* Specify the memory areas */
MEMORY
{
FLASH (rx) : ORIGIN = 0x08000000, LENGTH = 512K
RAM (xrw) : ORIGIN = 0x20000000, LENGTH = 128K
}

/* Define output sections */
SECTIONS
{
  /* The startup code goes first into FLASH */
  .isr_vector :
  {
    . = ALIGN(4);
    KEEP(*(.isr_vector)) /* Startup code */
    . = ALIGN(4);
  } >FLASH

  /* The program code and other data goes into FLASH */
  .text :
  {
    . = ALIGN(4);
    *(.text)           /* .text sections (code) */
    *(.text*)          /* .text* sections (code) */
    *(.glue_7)         /* glue arm to thumb code */
    *(.glue_7t)        /* glue thumb to arm code */
    *(.eh_frame)

    KEEP (*(.init))
    KEEP (*(.fini))

    . = ALIGN(4);
    _etext = .;        /* define a global symbols at end of code */
  } >FLASH

  /* Constant data goes into FLASH */
  .rodata :
  {
    . = ALIGN(4);
    *(.rodata)         /* .rodata sections (constants, strings, etc.) */
    *(.rodata*)        /* .rodata* sections (constants, strings, etc.) */
    . = ALIGN(4);
  } >FLASH

  .ARM.extab : { *(.ARM.extab* .gnu.linkonce.armextab.*) } >FLASH
  .ARM : {
    __exidx_start = .;
    *(.ARM.exidx*)
    __exidx_end = .;
  } >FLASH

  .preinit_array :
  {
    PROVIDE_HIDDEN (__preinit_array_start = .);
    KEEP (*(.preinit_array*))
    PROVIDE_HIDDEN (__preinit_array_end = .);
  } >FLASH
  .init_array :
  {
    PROVIDE_HIDDEN (__init_array_start = .);
    KEEP (*(SORT(.init_array.*)))
    KEEP (*(.init_array*))
    PROVIDE_HIDDEN (__init_array_end = .);
  } >FLASH
  .fini_array :
  {
    PROVIDE_HIDDEN (__fini_array_start = .);
    KEEP (*(SORT(.fini_array.*)))
    KEEP (*(.fini_array*))
    PROVIDE_HIDDEN (__fini_array_end = .);
  } >FLASH

  /* used by the startup to initialize data */
  _sidata = LOADADDR(.data);

  /* Initialized data sections goes into RAM, load LMA copy after code */
  .data :
  {
    . = ALIGN(4);
    _sdata = .;        /* create a global symbol at data start */
    *(.data)           /* .data sections */
    *(.data*)          /* .data* sections */

    . = ALIGN(4);
    _edata = .;        /* define a global symbol at data end */
  } >RAM AT> FLASH

  /* Uninitialized data section */
  . = ALIGN(4);
  .bss :
  {
    /* This is used by the startup in order to initialize the .bss secion */
    _sbss = .;         /* define a global symbol at bss start */
    __bss_start__ = _sbss;
    *(.bss)
    *(.bss*)
    *(COMMON)

    . = ALIGN(4);
    _ebss = .;         /* define a global symbol at bss end */
    __bss_end__ = _ebss;
  } >RAM

  /* User_heap_stack section, used to check that there is enough RAM left */
  ._user_heap_stack :
  {
    . = ALIGN(4);
    PROVIDE ( end = . );
    PROVIDE ( _end = . );
    . = . + _Min_Heap_Size;
    . = . + _Min_Stack_Size;
    . = ALIGN(4);
  } >RAM

  /* Remove information from the standard libraries */
  /DISCARD/ :
  {
    libc.a ( * )
    libm.a ( * )
    libgcc.a ( * )
  }

  .ARM.attributes 0 : { *(.ARM.attributes) }
}
```

### (a) Explique o propósito das diretivas MEMORY e SECTIONS no linker script. Detalhe como a diretiva MEMORY define as regiões de memória disponíveis (FLASH e RAM) e como a diretiva SECTIONS aloca as diferentes seções do código (como .text, .data, .bss) nessas regiões.

A diretiva MEMORY descreve as memórias físicas que existem no microcontrolador. Aqui ela define duas regiões: FLASH, com atributos rx (leitura e execução), começando em 0x08000000 com 512 KB, e RAM, com atributos xrw (leitura, escrita e execução), começando em 0x20000000 com 128 KB, que são exatamente as memórias do STM32F411CE. O linker usa essas informações para posicionar as seções e para dar erro se alguma região estourar. A diretiva SECTIONS diz quais seções de saída o executável terá, o que vai em cada uma e em qual região. Cada seção de saída junta as seções de entrada dos arquivos objeto que casam com os padrões listados (como *(.text*), que pega as seções .text de todos os arquivos) e é enviada a uma região com >FLASH ou >RAM. Neste script, .isr_vector, .text, .rodata, as tabelas .ARM e os arrays de inicialização vão para a FLASH, em sequência; a .data vai para a RAM, com cópia de carga na FLASH (>RAM AT> FLASH); a .bss e a ._user_heap_stack vão para a RAM. Dentro das seções, o contador de posição (.) indica o endereço atual e é usado para alinhar e para definir símbolos.

### (b) Descreva o papel dos símbolos _estack, _sidata, _sdata, _edata, _sbss, e _ebss. Explique como esses símbolos são definidos e utilizados pelo código de inicialização (startup code) para configurar a pilha, copiar dados inicializados da FLASH para a RAM e inicializar a seção BSS.

Esses símbolos são criados por atribuições no linker script e não reservam memória: cada um é apenas um nome para um endereço, que o código de inicialização acessa declarando-os como extern e usando o operador &. O _estack é o topo da pilha, definido como o fim da RAM; ele é colocado na primeira posição da tabela de vetores, de onde o processador carrega o SP no reset (alguns startups também o carregam explicitamente no SP). O _sidata = LOADADDR(.data) é o endereço de carga da .data na FLASH, onde estão os valores iniciais. O _sdata e o _edata são o início e o fim da .data na RAM, definidos com _sdata = . e _edata = . no começo e no fim da seção. O _sbss e o _ebss são o início e o fim da .bss na RAM. O Reset_Handler usa esses símbolos assim: copia, palavra por palavra, os dados que começam em _sidata para a região de _sdata a _edata, inicializando as variáveis globais com valor; depois escreve zero em toda a região de _sbss a _ebss, zerando as variáveis sem valor inicial; só então chama a inicialização da biblioteca e o main(). Um detalhe deste script: _estack = 0x2001FFFF não é alinhado; a arquitetura exige a pilha alinhada a 8 bytes no início, e o valor correto para o fim da RAM seria 0x20020000 (o primeiro endereço depois da RAM, já que a pilha é decrementada antes de cada gravação), que é o que os scripts atuais da ST usam.

### (c) Analise a seção ._user_heap_stack. Qual o propósito dessa seção e como ela garante que haja espaço suficiente para o heap e a pilha? Explique o significado das diretivas PROVIDE e como elas podem ser úteis.

A seção ._user_heap_stack não contém dados de nenhum arquivo; ela serve apenas para reservar e verificar espaço. Ela é colocada na RAM logo depois da .bss, e dentro dela o contador de posição é avançado de _Min_Heap_Size (0x200, 512 bytes) e depois de _Min_Stack_Size (0x400, 1 KB). Como a seção está na região RAM, se a soma de .data, .bss, heap mínimo e pilha mínima passar de 128 KB, o linker dá erro de estouro da região, avisando no momento da compilação, e não durante a execução, que não há memória suficiente. É uma verificação do mínimo: em execução, a pilha começa no topo da RAM e cresce para baixo, e o heap começa no fim da .bss e cresce para cima, podendo usar toda a área livre entre eles. A diretiva PROVIDE(end = .) define o símbolo end (e _end) apenas se ele não tiver sido definido em outro lugar do programa; se um arquivo do projeto já definir end, a definição do script é ignorada, sem gerar erro de símbolo duplicado. Esses símbolos marcam o início do heap e são usados pela função _sbrk da newlib (usada pelo malloc) para saber onde começar a alocar. O PROVIDE é útil justamente para oferecer valores padrão que podem ser substituídos, e o PROVIDE_HIDDEN, usado nos arrays de inicialização, faz o mesmo mas sem exportar o símbolo para fora do executável.

### (d) A seção .data é definida com >RAM AT> FLASH. Explique o que isso significa em termos de alocação e carregamento de dados. O que acontece durante a inicialização do programa para essa seção?

Significa que a seção tem dois endereços. O >RAM define o endereço de execução (VMA): todas as referências do código às variáveis da .data usam endereços na RAM, onde elas podem ser lidas e alteradas. O AT> FLASH define o endereço de carga (LMA): os bytes com os valores iniciais são colocados na FLASH, logo depois das seções anteriores, e é isso que vai para o arquivo .bin gravado no microcontrolador. Ao ligar a placa, a RAM tem conteúdo indefinido, então os valores iniciais só existem na FLASH. Durante a inicialização, o Reset_Handler copia o bloco que começa em _sidata (na FLASH) para a região entre _sdata e _edata (na RAM), antes de chamar o main(). A partir daí, as variáveis inicializadas têm os valores corretos na RAM e podem ser alteradas normalmente.

### (e) Por que a seção .data precisa ser armazenada tanto na FLASH quanto na RAM? Qual é a importância de _sidata = LOADADDR(.data)?

Porque as variáveis inicializadas têm dois requisitos que nenhuma das memórias atende sozinha: os valores iniciais precisam sobreviver ao desligamento da placa, o que exige a FLASH (não volátil), e as variáveis precisam poder ser alteradas durante a execução, o que exige a RAM, já que a FLASH não pode ser escrita como uma memória comum (precisa de apagamento por setor e tem um número limitado de ciclos). Por isso os valores ficam guardados na FLASH e são copiados para a RAM no início. O símbolo _sidata = LOADADDR(.data) é o que permite ao código de inicialização encontrar esses valores: a função LOADADDR devolve o endereço de carga (LMA) da seção .data na FLASH, que é calculado pelo linker e depende do tamanho de todo o código e das constantes. Sem esse símbolo, o startup não saberia de onde copiar os dados. Ele difere de _sdata, que é o endereço de destino na RAM.

### (f) Considere que você deseja adicionar uma nova seção de dados inicializados (por exemplo, .config_data) que deve ser carregada na RAM durante a inicialização. Como você modificaria o linker script para acomodar essa nova seção?

Criaria uma seção de saída com o mesmo esquema da .data, endereço de execução na RAM e de carga na FLASH, e símbolos para o startup fazer a cópia:

```ld
  _siconfig = LOADADDR(.config_data);

  .config_data :
  {
    . = ALIGN(4);
    _sconfig = .;
    KEEP(*(.config_data))
    KEEP(*(.config_data*))
    . = ALIGN(4);
    _econfig = .;
  } >RAM AT> FLASH
```

Ela seria colocada logo depois da .data (antes da .bss). No código C, as variáveis são colocadas na seção com o atributo `__attribute__((section(".config_data")))`, por exemplo `config_t g_config __attribute__((section(".config_data"))) = { .baudrate = 115200 };`. O KEEP evita que a seção seja descartada se a ligação usar --gc-sections. Por fim, o Reset_Handler precisa de um laço extra, igual ao da .data, que copia os bytes de _siconfig para a região de _sconfig a _econfig, declarando esses símbolos como extern. Como alternativa mais simples, os padrões *(.config_data*) poderiam ser colocados dentro da própria seção .data, entre _sdata e _edata, e a cópia existente já cuidaria deles.

### (g) Qual é o propósito da seção .isr_vector e por que ela é colocada no início da FLASH?

A .isr_vector contém a tabela de vetores: a primeira palavra é o valor inicial do Stack Pointer (_estack) e as seguintes são os endereços do Reset_Handler, das exceções do sistema (NMI, HardFault, SysTick etc.) e dos tratadores de cada interrupção dos periféricos. Ela fica no início da FLASH porque, ao sair do reset, o Cortex-M lê o SP inicial no endereço 0x00000000 e o endereço do tratador de reset em 0x00000004, e no STM32 (com BOOT0 = 0) a FLASH em 0x08000000 é espelhada no endereço 0x00000000. Assim, colocando a tabela no começo da FLASH, ela fica exatamente onde o processador a procura. O NVIC também usa a tabela (a partir do endereço do VTOR, que no reset é 0) para encontrar o tratador de cada interrupção. Se a tabela estivesse em outro lugar, o processador leria o código como se fosse a tabela e falharia logo no reset.

### (h) O que significa a diretiva KEEP(*(.isr_vector))? Por que é importante usar KEEP nessa seção específica?

O padrão *(.isr_vector) seleciona as seções chamadas .isr_vector de todos os arquivos de entrada, e o KEEP diz ao linker para manter essas seções sempre, mesmo que pareçam não ser usadas. Isso é importante quando se liga com --gc-sections, que descarta toda seção que não é referenciada por nenhum código alcançável a partir do ponto de entrada. A tabela de vetores não é referenciada por nenhuma função do programa: quem a lê é o hardware, no reset e a cada interrupção. Sem o KEEP, o linker a removeria, o código passaria a ocupar o início da FLASH, e o processador leria instruções como se fossem o SP inicial e o endereço de reset, falhando imediatamente. Foi exatamente o que observamos no Lab 03, quando a imagem sem KEEP começava com as instruções do reset_handler. Pelo mesmo motivo, o script usa KEEP nas seções .init, .fini e nos arrays de inicialização, que são percorridos pelo código de inicialização a partir de símbolos e não por referências diretas.

### (i) Explique o propósito das seções .ARM.extab e .ARM. Que tipo de informação elas contêm e como são utilizadas pelo sistema?

Elas guardam as informações de desempilhamento (unwinding) definidas pela ABI do ARM. A seção .ARM (que recebe as seções de entrada .ARM.exidx) contém a tabela de índice de exceções: uma entrada para cada função, ordenada por endereço, que diz como desfazer o quadro de pilha daquela função (quais registradores restaurar e quanto ajustar o SP) ou aponta para uma entrada mais detalhada. A .ARM.extab contém essas entradas detalhadas, para as funções cujo desempilhamento não cabe na entrada compacta, incluindo informações de tratamento de exceções. Os símbolos __exidx_start e __exidx_end marcam o início e o fim da tabela para o código da biblioteca. Elas são usadas pelo tratamento de exceções do C++ (para percorrer a pilha ao lançar um throw e encontrar o catch, chamando os destrutores no caminho) e por ferramentas e bibliotecas que geram um backtrace (a lista de funções chamadas) depois de uma falha. Em programas apenas em C, sem exceções, elas normalmente são pequenas ou desnecessárias, e podem ser descartadas para economizar FLASH.

### (j) A diretiva /DISCARD/ é utilizada para remover seções de bibliotecas. Explique por que essa diretiva é usada e quais os riscos potenciais de remover seções de bibliotecas.

A seção especial /DISCARD/ faz o linker descartar todas as seções de entrada que casam com os padrões listados, e elas não vão para o executável. Aqui, libc.a(*), libm.a(*) e libgcc.a(*) descartam tudo o que vier dessas bibliotecas que não tenha sido colocado antes em outra seção de saída. A intenção é remover informações e seções das bibliotecas padrão que não são necessárias no firmware (como seções de depuração, de comentários ou de metadados), reduzindo o tamanho do executável e evitando que seções inesperadas sejam colocadas em lugares errados. O risco é remover algo de que o programa precisa: como o descarte vale para todas as seções restantes daquelas bibliotecas, se alguma função ou dado delas (memcpy, printf, rotinas de divisão da libgcc, tabelas de exceção) não tiver sido capturado pelas seções anteriores, ele será descartado, gerando erros de ligação ("discarded section referenced") ou, pior, um programa que liga mas não se comporta como esperado. Por isso, padrões genéricos como esses precisam vir depois das regras que capturam o código e os dados realmente usados, e precisam ser revistos se o projeto passar a usar outras partes das bibliotecas.

### (k) Suponha que você esteja enfrentando problemas de estouro de memória FLASH. Quais seções do linker script você analisaria para tentar otimizar o uso da FLASH? Que tipos de técnicas você poderia usar para reduzir o tamanho do código e dos dados armazenados na FLASH?

Analisaria todas as seções colocadas com >FLASH: a .text (normalmente a maior, com o código do programa e das bibliotecas), a .rodata (constantes, strings e tabelas), a cópia de carga da .data (que ocupa FLASH além da RAM), as seções .ARM.extab e .ARM, os arrays de inicialização e a .isr_vector. Para descobrir o que mais pesa, usaria o arquivo .map, o arm-none-eabi-size e o nm --size-sort. As técnicas para reduzir o tamanho incluem: compilar com -ffunction-sections e -fdata-sections e ligar com --gc-sections, para descartar funções e dados não usados (mantendo KEEP na tabela de vetores); compilar com -Os e ativar a otimização em tempo de ligação (-flto); usar a newlib-nano (--specs=nano.specs) e evitar printf com ponto flutuante ou substituir por funções mais simples; descartar as tabelas de exceção se o projeto for só em C (com -fno-exceptions e -fno-unwind-tables, ou /DISCARD/); revisar constantes e tabelas grandes, usando tipos menores ou calculando valores em vez de armazená-los; reduzir variáveis inicializadas na .data, que custam FLASH, preferindo inicializá-las com zero (.bss) quando possível; e remover código de depuração e logs das versões finais.

### (l) Explique a importância de usar ALIGN(4) em várias seções do linker script. O que acontece se essa diretiva for removida e quais problemas podem surgir?

O ALIGN(4) avança o contador de posição até o próximo múltiplo de 4, garantindo que o início e o fim das seções fiquem em endereços alinhados a palavras de 32 bits. Isso é importante por três motivos. Primeiro, o código de inicialização costuma copiar a .data e zerar a .bss de 4 em 4 bytes, com acessos de palavra; se _sdata, _edata, _sbss e _ebss não forem múltiplos de 4, a cópia pode ficar desalinhada, deixar bytes sem copiar ou sem zerar no final, ou escrever além do fim da seção. Segundo, variáveis de 32 bits e instruções como LDRD, LDM e STM exigem ou se beneficiam de endereços alinhados; acessos desalinhados são mais lentos no Cortex-M4, e algumas instruções (e núcleos como o Cortex-M0) geram uma falha (UsageFault ou HardFault) com endereços desalinhados. Terceiro, outros símbolos, como o início do heap (end) e as tabelas de inicialização, são usados como ponteiros e precisam de alinhamento. Se a diretiva for removida, o programa pode até funcionar por acaso, já que o compilador normalmente alinha cada seção de entrada, mas fica sujeito a falhas difíceis de diagnosticar, como variáveis com valores errados no início, falhas de acesso ou heap desalinhado, sempre que o tamanho de alguma seção deixar de ser múltiplo de 4.
