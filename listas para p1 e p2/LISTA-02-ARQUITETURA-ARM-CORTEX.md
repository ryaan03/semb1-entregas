# Lista 02 — Arquitetura ARM Cortex

# Questões de Múltipla Escolha

## 1. Qual das seguintes opções descreve melhor a principal motivação por trás da evolução da arquitetura ARM para a série Cortex?

**(b)** Melhoria da eficiência de processamento e redução do consumo de energia para dispositivos móveis e embarcados.

## 2. Sobre os perfis da arquitetura ARM Cortex, escolha a(s) alternativa(s) correta(s): (i) O Cortex-A é ideal para aplicações embarcadas de tempo real e tem ênfase em eficiência energética, como em sistemas industriais. (ii) O Cortex-R é projetado para aplicações críticas e de alta disponibilidade, priorizando confiabilidade e processamento em tempo real. (iii) O Cortex-M é voltado para microcontroladores de baixo consumo e é frequentemente utilizado em aplicações como automação residencial e dispositivos médicos. (iv) O Cortex-A e o Cortex-M são intercambiáveis em aplicações, pois ambos possuem o mesmo conjunto de instruções e desempenho.

**(d)** ii e iii.

## 3. Em que tipo de aplicações a arquitetura ARM Cortex-M é predominantemente utilizada?

**(c)** Sistemas embarcados, como automação residencial, dispositivos médicos e IoT.

## 4. Qual das seguintes características é um diferencial da arquitetura Cortex-A em comparação ao Cortex-M?

**(b)** Suporte a sistemas operacionais complexos e capacidade de processamento multitarefa.

## 5. Qual das seguintes afirmações descreve melhor o conjunto de instruções da arquitetura ARM Cortex?

**(b)** Ele é um conjunto reduzido e otimizado, permitindo que as instruções sejam executadas rapidamente, geralmente em um único ciclo de clock.

## 6. Qual é a principal diferença entre as instruções de 16 bits (Thumb) e as instruções de 32 bits (ARM) na arquitetura Cortex?

**(b)** Instruções de 32 bits consomem mais memória, mas permitem operações mais complexas.

## 7. O que permite o uso do conjunto de instruções Thumb na arquitetura ARM Cortex?

**(c)** Redução do tamanho do código, utilizando instruções de 16 bits para maior eficiência.

## 8. O que caracteriza o endereçamento baseado em pilha na arquitetura ARM?

**(c)** Ele utiliza um registrador específico para gerenciar a pilha de chamadas e retornos.

## 9. Qual das características abaixo é uma principal vantagem da arquitetura RISC em relação à arquitetura CISC, que pode ser observada na implementação da arquitetura Cortex-M?

**(b)** Uso eficiente do pipeline, permitindo a execução de instruções em paralelo e aumentando o desempenho.

## 10. Qual das seguintes afirmações é verdadeira sobre a arquitetura ARM Cortex e o modelo Von Neumann?

**(b)** A maioria dos microcontroladores ARM Cortex, como o Cortex-M, armazena dados e instruções na mesma memória, caracterizando o modelo Von Neumann.

## 11. Qual é a principal desvantagem associada ao uso da arquitetura Von Neumann em microcontroladores como os da família ARM Cortex?

**(b)** Problemas de desempenho relacionados ao "gargalo de Von Neumann", onde dados e instruções competem pelo acesso à memória.

## 12. Qual é a estrutura do pipeline utilizada pelos processadores ARM Cortex-M4?

**(b)** Pipeline de 3 estágios: Busca, Decodificação e Execução.

## 13. Qual das seguintes afirmativas é verdadeira sobre o mapa de memória da arquitetura ARM Cortex-M?

**(b)** O mapa de memória define regiões específicas para código, dados, periféricos e memória externa.

## 14. No mapa de memória da arquitetura ARM Cortex-M, onde geralmente está localizada a memória de programa (Flash)?

**(a)** Na região de 0x00000000 a 0x1FFFFFFF.

## 15. Qual região do mapa de memória da arquitetura ARM Cortex-M é tipicamente usada para periféricos?

**(c)** 0x40000000 a 0x5FFFFFFF.

## 16. Na arquitetura ARM Cortex-M, que tipo de memória é normalmente encontrada entre os endereços 0x20000000 e 0x3FFFFFFF?

**(b)** Memória RAM.

## 17. Qual é o propósito principal dos registradores de propósito geral na arquitetura ARM Cortex?

**(c)** Facilitar a execução de operações aritméticas e lógicas, armazenando dados temporários usados durante o processamento.

## 18. Na arquitetura ARM Cortex, qual dos seguintes registradores é geralmente utilizado para apontar para o topo da pilha?

**(c)** SP (Stack Pointer).

## 19. Qual registrador na arquitetura ARM Cortex é responsável por armazenar o endereço de retorno após uma chamada de função?

**(c)** LR (Link Register).

## 20. Qual é o efeito de uma interrupção em relação ao stack em uma arquitetura como a Cortex-M?

**(b)** O endereço da próxima instrução e o estado do registrador são salvos na pilha antes de transferir o controle para o tratador da interrupção.

## 21. Qual registrador no Cortex-M4 é responsável por manter o estado do processador e contém informações sobre flags de condição, modo de operação e controle de interrupções?

**(b)** Program Status Register (xPSR).

## 22. Ao ocorrer uma interrupção em um sistema Cortex-M, qual registrador é utilizado para armazenar o endereço da próxima instrução a ser executada após o tratamento da interrupção?

**(c)** LR (Link Register).

## 23. Qual é a principal função do NVIC (Nested Vectored Interrupt Controller) na arquitetura Cortex-M?

**(c)** Gerenciar as exceções e interrupções, permitindo a priorização e o aninhamento de interrupções.

## 24. No NVIC, como as interrupções são priorizadas?

**(c)** As interrupções podem ser atribuídas a diferentes níveis de prioridade, permitindo que interrupções mais críticas interrompam as de menor prioridade.

## 25. Em uma situação em que uma interrupção de alta prioridade ocorre enquanto uma interrupção de baixa prioridade está sendo processada, o que acontece no NVIC?

**(b)** A interrupção de baixa prioridade é imediatamente interrompida, e o controle é transferido para a interrupção de alta prioridade.

## 26. O que caracteriza o método de "daisy chain" (corrente em cadeia) para o gerenciamento de interrupções?

**(B)** As interrupções são conectadas em série, onde cada dispositivo possui um nível de prioridade, permitindo que apenas a interrupção mais alta seja atendida primeiro.

## 27. Qual das seguintes afirmações descreve corretamente a função do registrador BASEPRI na arquitetura Cortex-M?

**(c)** Máscara exceções com prioridade menor ou igual ao valor configurado, permitindo que apenas exceções de maior prioridade sejam processadas.

## 28. Qual é a função do registrador PRIMASK na arquitetura ARM Cortex?

**(b)** Habilitar ou desabilitar todas as exceções, exceto a Non-Maskable Interrupt (NMI).

# Questões Discursivas

## 1. Discuta a evolução da arquitetura ARM até a introdução da linha Cortex. Qual foi o impacto dessa evolução na indústria de tecnologia e quais foram as inovações mais significativas que surgiram com a arquitetura Cortex?

A arquitetura ARM nasceu nos anos 1980 na Acorn Computers, como um processador RISC de 32 bits simples e de baixo consumo (ARM1, 1985). Em 1990 foi criada a ARM Ltd., com um modelo de negócio diferente: em vez de fabricar chips, ela licencia a arquitetura e os núcleos para outras empresas, que os integram aos seus próprios produtos. Ao longo das versões ARMv4 a ARMv6 surgiram núcleos muito populares, como o ARM7TDMI, que introduziu o conjunto Thumb de 16 bits para reduzir o tamanho do código, e o ARM9 e o ARM11, usados em celulares e dispositivos portáteis. Esses núcleos, porém, tinham um único modelo genérico, e eram usados tanto em celulares quanto em microcontroladores, sem ser ótimos para nenhum dos dois. Com a arquitetura ARMv7, em 2004, veio a linha Cortex, dividida em três perfis: Cortex-A para aplicações com sistema operacional, Cortex-R para tempo real crítico e Cortex-M para microcontroladores. As inovações mais importantes foram o Thumb-2 (instruções de 16 e 32 bits misturadas, com densidade de código e desempenho), o NVIC com tratamento de interrupções vetorado e em hardware (que permite escrever tratadores como funções C comuns), um mapa de memória padronizado para todos os Cortex-M, o SysTick, recursos de depuração padronizados (SWD) e, nas versões seguintes, extensões como DSP e FPU (Cortex-M4), NEON e 64 bits (ARMv8-A). O impacto na indústria foi enorme: a ARM passou a dominar praticamente todo o mercado de celulares, a maior parte dos microcontroladores de 32 bits migrou para Cortex-M (STM32, NXP, TI, Nordic, entre outros), e mais recentemente a arquitetura chegou a notebooks e servidores.

## 2. Analise os diferentes perfis da arquitetura ARM Cortex (Cortex-A, Cortex-R e Cortex-M). Como cada perfil atende a necessidades específicas de mercado? Discuta exemplos de aplicações para cada um deles e a importância de suas características.

O Cortex-A (Application) é voltado para alto desempenho com sistemas operacionais completos, como Linux e Android. Tem MMU (unidade de gerenciamento de memória, necessária para memória virtual), caches grandes, frequências de GHz, múltiplos núcleos, NEON para multimídia e, nas versões mais novas, 64 bits. É usado em smartphones, tablets, smart TVs, roteadores e computadores de placa única como o Raspberry Pi. O Cortex-R (Real-time) é voltado para sistemas de tempo real que exigem alto desempenho e alta confiabilidade: tem tempo de resposta a interrupções baixo e previsível, memórias fortemente acopladas (TCM), proteção de memória com MPU, códigos de correção de erro (ECC) e até núcleos em lockstep (dois núcleos executando o mesmo código e comparando os resultados). É usado em controladores de discos e SSDs, modems de banda base, sistemas de freios ABS, airbags e equipamentos médicos e industriais críticos. O Cortex-M (Microcontroller) é voltado para microcontroladores de baixo custo e baixo consumo: núcleo pequeno, executa só Thumb/Thumb-2, tem NVIC integrado com baixa latência de interrupção, mapa de memória fixo, modos de baixo consumo e não tem MMU (no máximo uma MPU). É usado em IoT, wearables, automação residencial, sensores, controle de motores, eletrodomésticos e dispositivos médicos portáteis, como o STM32F411 da Blackpill. A divisão em perfis é importante porque cada mercado tem prioridades diferentes (desempenho e SO, confiabilidade e determinismo, custo e consumo), e um núcleo único não atenderia bem a todos.

## 3. Analise as diferenças entre o conjunto de instruções ARM e o conjunto de instruções Thumb. Como cada um se aplica a cenários diferentes em termos de uso de memória e desempenho?

O conjunto ARM (A32) tem instruções de 32 bits, com acesso a todos os 16 registradores, execução condicional em quase todas as instruções, imediatos maiores e operações mais completas. Com ele, cada instrução faz mais trabalho e o desempenho por instrução é alto, mas o código ocupa mais memória. O conjunto Thumb original tem instruções de 16 bits, criadas para reduzir o tamanho do código em cerca de 30%; em troca, muitas instruções só acessam R0–R7, os imediatos são menores e várias operações não existem, então alguns trechos precisam de mais instruções. Nos processadores ARM clássicos (como o ARM7TDMI), era possível alternar entre os dois estados com BX: usava-se ARM nas rotinas críticas de desempenho e Thumb no resto do programa, ou Thumb quando a memória era de 16 bits ou pequena, já que buscar instruções de 16 bits numa memória de 16 bits é mais eficiente. O Thumb-2 resolveu esse compromisso misturando instruções de 16 e 32 bits no mesmo conjunto, com quase o mesmo desempenho do ARM e quase a mesma densidade do Thumb. Os Cortex-M executam apenas Thumb/Thumb-2, porque nos microcontroladores a memória Flash é cara e limitada; os Cortex-A ainda suportam o conjunto ARM (e o A64 nos de 64 bits) para aplicações de alto desempenho.

## 4. Explique como a arquitetura ARM Cortex, em particular os modelos Cortex-M e Cortex-A, se alinha com o modelo Von Neumann. Em sua resposta, discorra sobre as vantagens e desvantagens de operar sob esse modelo, especialmente em relação ao desenvolvimento de sistemas embarcados.

Do ponto de vista do programador, tanto o Cortex-M quanto o Cortex-A seguem o modelo de Von Neumann: existe um único espaço de endereçamento de 32 bits (ou 64 bits nos Cortex-A mais novos), em que código, dados e periféricos ocupam regiões diferentes do mesmo mapa, e as mesmas instruções e ponteiros acessam qualquer região. Internamente, porém, os dois usam características de Harvard: o Cortex-M3/M4 tem barramentos separados para instruções (I-Code) e dados (D-Code e System), e os Cortex-A têm caches L1 separadas para instruções e dados. Por isso se diz que eles são uma Harvard modificada. As vantagens de operar sob o modelo de Von Neumann, para sistemas embarcados, são a simplicidade de programação em C (um ponteiro serve para Flash, RAM ou periféricos, e constantes na Flash são lidas como qualquer variável), a possibilidade de executar código a partir da RAM (útil para atualizar firmware ou rodar rotinas mais rápidas) e o acesso aos periféricos por endereços de memória comuns (memory-mapped I/O), sem instruções especiais. As desvantagens são o risco do gargalo de Von Neumann, quando instruções e dados disputam o mesmo barramento, e a falta de isolamento natural entre código e dados (um ponteiro errado pode sobrescrever qualquer região, o que exige cuidado ou uma MPU). A separação interna dos barramentos é justamente o que reduz a primeira desvantagem nos Cortex.

## 5. Avalie a aplicabilidade do modelo Von Neumann em microcontroladores ARM Cortex. Discuta como as limitações do modelo podem afetar o desempenho e a eficiência de aplicações em tempo real, comparando com abordagens que utilizam a arquitetura Harvard. Considere incluir exemplos de aplicações específicas que se beneficiam ou são afetadas por essas características.

O modelo de Von Neumann é bastante adequado aos microcontroladores Cortex-M do ponto de vista do software: o mapa de memória único facilita o uso de C, os periféricos são acessados como memória e o mesmo código funciona com dados na Flash ou na RAM. A limitação aparece quando instruções e dados disputam o mesmo barramento: num Von Neumann puro, cada acesso a dado atrasa a busca da próxima instrução, o tempo de execução fica maior e menos regular, e a latência de resposta a eventos pode variar. Em aplicações de tempo real, essa variação é tão importante quanto a média, porque é preciso garantir o pior caso. Nas arquiteturas Harvard, como DSPs e microcontroladores PIC e AVR, a busca de instruções e o acesso a dados são paralelos, o que dá tempos mais previsíveis e maior vazão em laços de processamento contínuo. Os Cortex-M contornam o problema com a Harvard modificada: barramentos separados para instruções e dados, pipeline de 3 estágios e, no STM32, o ART Accelerator, que faz pré-busca e cache das leituras da Flash. Aplicações como controle de motores com PWM e malha de controle a dezenas de kHz, filtros digitais de áudio e processamento de sinais de sensores (por exemplo, um ECG) se beneficiam muito dessa separação, porque leem amostras e coeficientes enquanto executam o código. Já em aplicações em que o DMA e a CPU acessam intensamente a mesma memória, ou quando o código roda da RAM e os dados também estão na RAM, a disputa pelo mesmo barramento volta a aparecer e pode afetar a latência.

## 6. Compare os conjuntos de instruções ARM32, Thumb e Thumb-2, destacando suas principais características, diferenças e aplicações. A sua resposta deve considerar a arquitetura e o tamanho das instruções de cada conjunto, como cada conjunto de instruções impacta o desempenho e o consumo de memória do sistema. Além disso, indique exemplos de situações em que cada conjunto é mais apropriado e justifique sua escolha.

O ARM32 (A32) tem todas as instruções com 32 bits, acesso aos 16 registradores, execução condicional em praticamente todas as instruções, imediatos com rotação e o operando com deslocamento embutido (barrel shifter). Oferece o maior desempenho por instrução, mas o código é o maior dos três. É mais apropriado em processadores de aplicação com memória abundante e trechos críticos de desempenho, como rotinas de multimídia em processadores ARM9/ARM11 e Cortex-A antigos. O Thumb tem instruções de 16 bits: o código fica cerca de 30% menor, mas com restrições (a maioria das instruções só usa R0–R7, imediatos pequenos, sem execução condicional geral), e às vezes são necessárias mais instruções, o que reduz o desempenho em relação ao ARM32 com a mesma memória. Era mais apropriado em sistemas com pouca memória ou com barramento de memória de 16 bits, como celulares antigos baseados no ARM7TDMI, onde o código Thumb rodava até mais rápido que o ARM por precisar de menos acessos à memória. O Thumb-2 mistura instruções de 16 e 32 bits no mesmo fluxo, sem trocar de estado: as operações comuns usam 16 bits e as que precisam de mais recursos usam 32 bits (todos os registradores, imediatos maiores, divisão por hardware, operações de campo de bits, instrução IT para execução condicional). Ele alcança cerca de 98% do desempenho do ARM32 com uma densidade próxima à do Thumb. É o conjunto usado pelos Cortex-M, e o mais apropriado em microcontroladores, onde a Flash é limitada e cara mas o desempenho ainda importa, como no STM32F411 que usamos na disciplina.

## 7. Explique como o mapa de memória da arquitetura ARM Cortex-M facilita a implementação de sistemas embarcados. Discuta como a organização da memória impacta o desempenho e a eficiência de aplicações em tempo real.

O Cortex-M define um mapa de memória fixo de 4 GB, dividido em regiões com função e endereço padronizados: Code (0x00000000–0x1FFFFFFF) para a Flash e a tabela de vetores, SRAM (0x20000000–0x3FFFFFFF) para dados e pilha, Peripheral (0x40000000–0x5FFFFFFF) para os periféricos do fabricante, regiões para RAM e dispositivos externos (0x60000000–0xDFFFFFFF) e a System region (0xE0000000 em diante), com o NVIC, o SysTick e os registradores de controle do núcleo. Isso facilita muito o desenvolvimento: os periféricos são acessados por endereços de memória comuns (memory-mapped I/O), com ponteiros em C; o mesmo código de inicialização, a mesma tabela de vetores e os mesmos drivers do núcleo (NVIC, SysTick) funcionam em microcontroladores de fabricantes diferentes; e o linker script só precisa conhecer as regiões de Flash e RAM. Em desempenho, cada região tem atributos definidos pela arquitetura: a região de código é ligada aos barramentos I-Code e D-Code, que permitem buscar instruções e ler constantes em paralelo, enquanto a SRAM e os periféricos usam o barramento System. A região de periféricos é marcada como memória Device, garantindo que os acessos não sejam especulados nem reordenados, o que é essencial para controlar hardware corretamente. Existem ainda as regiões de bit-band, que permitem alterar um único bit de SRAM ou de periférico com uma única escrita atômica, sem precisar de leitura-modificação-escrita, o que ajuda em tempo real ao evitar condições de corrida com interrupções.

## 8. Explique a função e a importância dos registradores na arquitetura ARM Cortex, destacando os diferentes tipos de registradores disponíveis, como os registradores de propósito geral, registradores de estado e registradores especiais (como o Program Counter e o Stack Pointer). Em sua resposta, discorra sobre como esses registradores interagem durante a execução de um programa e como influenciam o desempenho do sistema. Considere também a importância dos registradores no tratamento de interrupções e na eficiência das operações de entrada/saída.

Os registradores são a memória mais rápida do processador, e numa arquitetura Load-Store como a ARM todas as operações são feitas sobre eles. O Cortex-M tem 13 registradores de propósito geral (R0–R12), usados para dados temporários, endereços e argumentos: pela convenção AAPCS, R0–R3 recebem os argumentos e o retorno das funções, e R4–R11 guardam variáveis que precisam ser preservadas entre chamadas. O R13 é o SP (Stack Pointer), que aponta para o topo da pilha e existe em duas versões, MSP e PSP; o R14 é o LR (Link Register), que guarda o endereço de retorno de uma chamada de função (BL); o R15 é o PC, com o endereço da instrução em execução. O xPSR é o registrador de estado: guarda as flags de condição (N, Z, C, V e Q), o número da exceção em execução (IPSR) e o bit T do estado Thumb. Há ainda os registradores especiais de controle: PRIMASK, FAULTMASK e BASEPRI, que mascaram interrupções, e CONTROL, que define o privilégio e qual pilha está em uso. Durante a execução, as instruções leem e escrevem os registradores gerais, as comparações atualizam as flags do xPSR, os desvios condicionais consultam essas flags e alteram o PC, e as chamadas de função usam o LR e a pilha. Quanto mais dados ficam nos registradores, menos acessos à memória são necessários, e por isso o número de registradores influencia diretamente o desempenho. No tratamento de interrupções, o hardware salva automaticamente R0–R3, R12, LR, PC e xPSR na pilha, coloca o valor EXC_RETURN no LR e atualiza o IPSR, o que permite escrever o tratador como uma função C comum e dá baixa latência. Na E/S, como os periféricos são mapeados em memória, a CPU acessa os registradores dos periféricos com instruções LDR/STR comuns, usando um registrador geral como base do endereço.

## 9. Discorra sobre os fundamentos do tratamento de interrupções na arquitetura ARM Cortex-M, explicando como as interrupções são gerenciadas por essa arquitetura.

No Cortex-M, interrupções e falhas são tratadas pelo mesmo mecanismo, chamado de exceções. Cada exceção tem um número: de 1 a 15 são as exceções do sistema (Reset, NMI, HardFault, MemManage, BusFault, UsageFault, SVCall, DebugMonitor, PendSV e SysTick), e a partir de 16 vêm as interrupções externas dos periféricos (IRQ 0, 1, 2...). Elas são gerenciadas pelo NVIC, integrado ao núcleo, que permite habilitar ou desabilitar cada interrupção, definir sua prioridade e saber se está pendente ou ativa. O tratamento é vetorado: o endereço de cada tratador fica numa tabela de vetores no início da memória (ou no endereço apontado pelo VTOR), e o hardware busca direto o endereço certo, sem uma rotina genérica para descobrir a fonte. Quando uma interrupção ocorre e tem prioridade suficiente, o processador termina ou abandona a instrução atual, empilha automaticamente oito registradores (R0–R3, R12, LR, PC e xPSR), muda para o Handler Mode, usa a pilha MSP, coloca o valor especial EXC_RETURN no LR e salta para o tratador, em cerca de 12 ciclos. No final, quando o tratador executa o retorno com o EXC_RETURN no LR, o hardware desempilha os registradores e o programa continua de onde parou. O NVIC também permite aninhamento (uma interrupção de maior prioridade interrompe uma de menor), tail-chaining (se outra interrupção está pendente ao final de um tratador, ela é atendida sem desempilhar e empilhar de novo) e late-arrival (uma interrupção mais prioritária que chega durante o empilhamento assume o lugar da outra). As interrupções podem ser mascaradas globalmente com PRIMASK, FAULTMASK e BASEPRI.

## 10. Explique como o NVIC (Nested Vectored Interrupt Controller) gerencia as interrupções na arquitetura ARM Cortex-M. Em sua resposta, discorra sobre a priorização e a capacidade de aninhamento de interrupções, e como essas características afetam o desempenho e a responsividade do sistema.

O NVIC é o controlador de interrupções integrado ao núcleo Cortex-M. Para cada interrupção, ele tem bits de habilitação (ISER/ICER), de pendência (ISPR/ICPR), de estado ativo (IABR) e um campo de prioridade (IPR). A prioridade é um número de até 8 bits, dos quais o fabricante implementa apenas os mais significativos (no STM32F4, 4 bits, ou seja, 16 níveis); quanto menor o número, maior a prioridade. Reset, NMI e HardFault têm prioridades fixas e negativas, sempre mais altas que todas as configuráveis. A prioridade pode ser dividida, pelo campo PRIGROUP do registrador AIRCR, em prioridade de preempção (grupo) e subprioridade: só a prioridade de grupo permite interromper um tratador em execução, e a subprioridade só decide a ordem entre interrupções pendentes do mesmo grupo. O aninhamento (nesting) significa que, se uma interrupção de prioridade de grupo maior chegar durante o tratamento de outra, o processador suspende o tratador atual, empilha o contexto e atende a mais urgente, retomando a primeira depois. Isso torna o sistema muito responsivo, porque eventos críticos não precisam esperar o fim de tratadores menos importantes. O NVIC também otimiza o desempenho com o tail-chaining (passa de um tratador para outro pendente sem desempilhar e empilhar de novo, economizando ciclos), o late-arrival (troca para uma interrupção mais prioritária que chegou durante o empilhamento) e o empilhamento em hardware, que dá uma latência baixa e determinística, de cerca de 12 ciclos. Em compensação, uma má escolha de prioridades pode atrasar indefinidamente interrupções de baixa prioridade e o aninhamento profundo aumenta o uso da pilha.

## 11. Explique o conceito de "stacking" na arquitetura ARM Cortex-M e como ele é utilizado durante o tratamento de interrupções e chamadas de função. Em sua resposta, aborde: Definição de Stack e sua estrutura; Gerenciamento do Stack durante Interrupções; Stack e Chamadas de Função.

A pilha (stack) é uma região da SRAM organizada como uma estrutura LIFO (o último dado guardado é o primeiro a sair), usada para guardar temporariamente registradores, endereços de retorno e variáveis locais. No Cortex-M ela é do tipo full descending: o SP aponta para o último item guardado, e a pilha cresce em direção a endereços menores, ou seja, um PUSH primeiro decrementa o SP em 4 e depois grava, e um POP lê e depois incrementa. O valor inicial do SP é lido da primeira posição da tabela de vetores, normalmente o fim da SRAM. Existem dois ponteiros de pilha, o MSP (usado no reset, nas exceções e em programas simples) e o PSP (usado pelas tarefas de um RTOS). Stacking é o empilhamento automático do contexto feito pelo hardware quando ocorre uma exceção: antes de entrar no tratador, o processador grava na pilha em uso um quadro de 8 palavras (32 bytes), com xPSR, PC (o endereço de retorno), LR, R12, R3, R2, R1 e R0, alinhando a pilha em 8 bytes se necessário; com a FPU em uso, também são empilhados S0–S15 e o FPSCR. Em seguida o LR recebe o EXC_RETURN, e ao final do tratador o hardware faz o unstacking, restaurando esses registradores e retornando ao ponto interrompido. Nas chamadas de função, a pilha é gerenciada pelo software (pelo código gerado pelo compilador): a instrução BL guarda o endereço de retorno no LR; se a função chama outras, ela empilha o LR e os registradores R4–R11 que vai usar (PUSH {r4, r7, lr}, por exemplo), reserva espaço na pilha para as variáveis locais e para argumentos além do quarto, e no final desempilha tudo (muitas vezes com POP {..., pc}, que já retorna). A combinação dos dois mecanismos é o que permite que um tratador de interrupção seja uma função C comum: o hardware salva os registradores que a convenção de chamada permite que a função modifique (R0–R3, R12, LR), e a própria função salva os outros que usar.

## 12. Discuta o papel da pilha no tratamento de interrupções em sistemas baseados na arquitetura ARM Cortex-M. Explique como o estado do processador é salvo na pilha e qual a importância disso para garantir que o sistema retorne ao estado anterior após o tratamento da interrupção.

Uma interrupção pode acontecer em qualquer ponto do programa, inclusive no meio de um cálculo, com valores importantes nos registradores. Para que o programa continue depois como se nada tivesse acontecido, tudo o que o tratador possa alterar precisa ser guardado antes e restaurado depois, e a pilha é o lugar onde isso é feito. No Cortex-M, ao aceitar a interrupção, o hardware empilha automaticamente um quadro com R0, R1, R2, R3, R12, LR, o PC de retorno (o endereço da instrução que ainda seria executada) e o xPSR, com as flags de condição e o estado Thumb; se a FPU estiver em uso, também empilha os registradores de ponto flutuante. Depois disso coloca no LR o valor EXC_RETURN (como 0xFFFFFFF9), que indica que se trata de um retorno de exceção e qual pilha foi usada. Se o tratador usar R4–R11, o próprio código gerado pelo compilador os empilha e restaura, seguindo a convenção AAPCS. Quando o tratador termina e executa BX LR (ou POP {..., pc}) com o EXC_RETURN, o hardware reconhece o valor especial, desempilha o quadro, restaura PC, xPSR e os registradores, volta ao modo e à pilha anteriores e o programa continua exatamente na instrução em que foi interrompido, com as flags e os valores de antes. Isso é essencial para a correção do sistema: sem o salvamento, a interrupção corromperia os cálculos em andamento de forma aleatória. Também é por isso que a pilha precisa ter espaço suficiente para o pior caso de interrupções aninhadas, já que cada nível acrescenta pelo menos 32 bytes.

## 13. Explique como o registrador BASEPRI é utilizado para gerenciar a prioridade das interrupções em um sistema baseado na arquitetura ARM Cortex. Em sua resposta, forneça um exemplo em código C que demonstre como configurar o BASEPRI para bloquear interrupções de baixa prioridade. Descreva também o impacto disso no manuseio de interrupções.

O BASEPRI é um registrador especial que define um limite de prioridade: quando ele recebe um valor diferente de zero, todas as exceções com prioridade numericamente maior ou igual a esse valor (ou seja, de prioridade igual ou menor) são bloqueadas e ficam pendentes, enquanto as de prioridade mais alta continuam sendo atendidas. Com BASEPRI = 0, nada é mascarado. Assim como as prioridades, o valor é escrito nos bits mais altos do byte: no STM32F4, que implementa 4 bits, a prioridade 5 corresponde ao valor 5 << 4 = 0x50. Exemplo, bloqueando as interrupções de prioridade 5 a 15 durante uma seção crítica:

```c
#include <stdint.h>

static inline void set_basepri(uint32_t value)
{
  __asm volatile ("msr basepri, %0" : : "r" (value) : "memory");
}

static inline uint32_t get_basepri(void)
{
  uint32_t value;
  __asm volatile ("mrs %0, basepri" : "=r" (value));
  return value;
}

void atualiza_buffer(void)
{
  uint32_t anterior = get_basepri();

  set_basepri(5 << 4);   /* bloqueia prioridades 5 a 15 */
  __asm volatile ("isb");

  /* seção crítica: interrupções de prioridade 0 a 4 ainda podem ocorrer */

  set_basepri(anterior); /* restaura o limite anterior */
}
```

Com CMSIS, o mesmo se faz com `__set_BASEPRI(5 << (8 - __NVIC_PRIO_BITS));` e `__get_BASEPRI()`. O impacto é que as interrupções bloqueadas não são perdidas: elas ficam pendentes e são atendidas assim que o BASEPRI volta ao valor anterior. Ao contrário do PRIMASK, que bloqueia tudo, o BASEPRI permite proteger dados compartilhados com interrupções menos urgentes sem atrasar as críticas (como a de controle de um motor ou de segurança). É assim que RTOS como o FreeRTOS fazem suas seções críticas, com o parâmetro configMAX_SYSCALL_INTERRUPT_PRIORITY. O cuidado é que as interrupções que continuam habilitadas não podem acessar os dados protegidos.

## 14. Descreva como o registrador PRIMASK é utilizado para habilitar ou desabilitar exceções no ARM Cortex. Forneça um exemplo em código C que utilize o PRIMASK para desabilitar interrupções antes de executar uma seção crítica de código e reabilitá-las logo após. Discuta a importância dessa prática em sistemas embarcados.

O PRIMASK é um registrador de 1 bit: com PRIMASK = 1, todas as exceções de prioridade configurável são bloqueadas, ficando habilitadas apenas o Reset, a NMI e a HardFault; com PRIMASK = 0, as interrupções funcionam normalmente. Ele é alterado pelas instruções CPSID I (desabilita) e CPSIE I (habilita), ou com MSR/MRS. Exemplo, salvando o estado anterior para funcionar mesmo que a função seja chamada com as interrupções já desabilitadas:

```c
#include <stdint.h>

static inline uint32_t irq_save(void)
{
  uint32_t primask;
  __asm volatile ("mrs %0, primask" : "=r" (primask));
  __asm volatile ("cpsid i" : : : "memory");   /* PRIMASK = 1 */
  return primask;
}

static inline void irq_restore(uint32_t primask)
{
  __asm volatile ("msr primask, %0" : : "r" (primask) : "memory");
}

volatile uint32_t g_contador;

void incrementa_contador(void)
{
  uint32_t estado = irq_save();

  g_contador++;            /* leitura, soma e escrita sem interrupção no meio */

  irq_restore(estado);
}
```

Com CMSIS, o equivalente é `__disable_irq()`, `__enable_irq()`, `__get_PRIMASK()` e `__set_PRIMASK()`. Essa prática é importante porque, em sistemas embarcados, o programa principal e as interrupções frequentemente compartilham variáveis e registradores de periféricos. Uma operação como g_contador++ é feita em três instruções (ler, somar, gravar); se uma interrupção que também altera a variável ocorrer no meio, uma das atualizações se perde. Desabilitar as interrupções torna o trecho atômico. Em compensação, enquanto o PRIMASK está em 1, nenhuma interrupção é atendida, o que aumenta a latência de todas elas e pode fazer o sistema perder eventos (por exemplo, ticks do SysTick, que só têm um bit de pendência). Por isso a seção crítica deve ser a mais curta possível, e salvar e restaurar o estado anterior (em vez de simplesmente reabilitar) evita reabilitar as interrupções por engano dentro de outra seção crítica.

## 15. Descreva o processo de boot dos processadores Cortex-M, incluindo a inicialização do Stack Pointer (SP) e o tratamento da exceção de reset. Em sua resposta, explique como as instruções iniciais são executadas e como o estado do processador é configurado adequadamente para permitir que o software do usuário seja executado corretamente.

Quando o Cortex-M sai do reset, o hardware faz duas leituras na tabela de vetores, que fica no endereço 0x00000000: a primeira palavra (endereço 0x0) é carregada no MSP, como valor inicial do Stack Pointer, e a segunda palavra (endereço 0x4) é carregada no PC, como endereço do tratador de reset. Esse endereço precisa ter o bit 0 igual a 1, indicando o estado Thumb. O processador começa em Thread Mode, privilegiado, usando o MSP, com as interrupções configuráveis habilitadas (PRIMASK = 0) mas todas desligadas no NVIC. No STM32, o endereço 0x00000000 é um espelho da memória escolhida pelos pinos BOOT0 e BOOT1, normalmente a Flash em 0x08000000, onde a tabela de vetores foi gravada pelo linker script. Como o SP já está correto desde a primeira instrução, o tratador de reset pode ser escrito em C. Ele prepara o ambiente que a linguagem C espera: copia a seção .data (variáveis globais inicializadas) da Flash para a SRAM, usando os símbolos _sidata, _sdata e _edata definidos no linker script, e zera a seção .bss (variáveis globais não inicializadas). Dependendo do projeto, também configura o clock do sistema (função SystemInit, que liga o HSE e o PLL), habilita a FPU, ajusta o VTOR e chama os construtores e a inicialização da biblioteca C (__libc_init_array). Por fim chama o main(), e a partir daí o software do usuário executa com as variáveis, a pilha e o clock configurados. Se o main() retornar, o tratador normalmente fica num laço infinito, já que não há sistema operacional para onde voltar.
