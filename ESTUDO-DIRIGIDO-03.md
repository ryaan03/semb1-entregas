# Estudo Dirigido 03 — O Microcontrolador STM32F411
 
## I. Mapa de Memória e Barramentos
 
## 1. Localização do GPIO: No RM0383, localize a Seção 2.3 (Memory map). Encontre a tabela STM32F411xC/E register boundary addresses. Qual é o endereço base (em hexadecimal) correspondente ao periférico GPIOA? E ao GPIOC?
 
Na tabela "STM32F411xC/E register boundary addresses" da Seção 2.3 do RM0383, o GPIOA ocupa a faixa de 0x4002 0000 a 0x4002 03FF, então o seu endereço base é 0x40020000. O GPIOC ocupa a faixa de 0x4002 0800 a 0x4002 0BFF, com endereço base 0x40020800. Cada porta de GPIO tem um bloco de 1 KB (0x400 bytes) para os seus registradores, e as portas ficam em sequência (GPIOA em 0x40020000, GPIOB em 0x40020400, GPIOC em 0x40020800 e assim por diante). Esse é o endereço que o código usa como ponto de partida para chegar aos registradores da porta, somando o deslocamento de cada registrador. No blink do Lab 01, por exemplo, o ponteiro gpioc_bsrr aponta para o registrador BSRR do GPIOC, que fica no deslocamento 0x18 a partir de 0x40020800.
 
## 2. Topologia de Barramentos: A mesma tabela informa em qual barramento cada periférico está pendurado. Em qual barramento o GPIOC está pendurado (ex: APB1, APB2, AHB1)?
 
O GPIOC está ligado ao barramento AHB1, assim como todas as outras portas de GPIO do STM32F411 (GPIOA, GPIOB, GPIOC, GPIOD, GPIOE e GPIOH). A mesma tabela agrupa os periféricos por barramento, e as portas de GPIO aparecem na região do AHB1, que começa em 0x40020000, junto com o RCC, o CRC e os controladores de DMA. Faz sentido as portas de GPIO estarem no AHB1, que é o barramento mais rápido, porque elas são acessadas com muita frequência e precisam responder rápido para gerar e ler sinais nos pinos.
 
## 3. Frequência Máxima: Como discutido na teoria, os barramentos operam em velocidades diferentes. Baseado na Figura 1 (System architecture) da Seção 2.1, ou nas especificações gerais do RM, qual é a frequência máxima permitida para o barramento APB1? E para o barramento APB2? Por qual motivo a ST divide os periféricos em barramentos de velocidades distintas em vez de conectar todos ao barramento mais rápido?
 
No STM32F411, o barramento APB1 pode operar no máximo a 50 MHz, e o barramento APB2 no máximo a 100 MHz, a mesma frequência máxima do núcleo e do AHB. Os dois barramentos APB são ligados ao AHB por pontes (AHB/APB bridges), e cada um tem um divisor de clock próprio no RCC, o que permite que rodem mais devagar que o núcleo. A ST divide os periféricos em barramentos de velocidades diferentes por alguns motivos. O primeiro é o consumo de energia: o consumo de um circuito digital cresce com a frequência do clock, então deixar periféricos que não precisam de velocidade (como I2C, USART2 ou timers comuns) num barramento mais lento economiza energia. O segundo é que nem todo periférico precisa de alta velocidade: uma comunicação I2C a 400 kHz não ganha nada com um barramento de 100 MHz, enquanto periféricos como o SPI1, a USART1 e os timers avançados (TIM1) se beneficiam do APB2, mais rápido. O terceiro é custo e complexidade do projeto: barramentos mais lentos têm restrições de temporização mais fáceis de cumprir, o que simplifica o circuito e as pontes. Por fim, separar os periféricos em vários barramentos também reduz a disputa: o processador e o DMA podem acessar periféricos de barramentos diferentes sem que um atrapalhe o outro.
 
## II. O Sistema de Clock (RCC)
 
## 4. Clocks Iniciais: Consulte a Seção 6.2 (Clocks) do RM0383. Ao sair do reset, qual fonte de clock o sistema seleciona como SYSCLK (System Clock) por padrão? Trata-se do HSI (High-Speed Internal), do HSE (High-Speed External) ou do PLL? Qual é a frequência desse sinal padrão em MHz?
 
Ao sair do reset, o STM32F411 usa o HSI (High-Speed Internal) como SYSCLK. O HSI é um oscilador RC interno de 16 MHz, que já vem calibrado de fábrica e começa a funcionar sozinho, sem precisar de nenhum componente externo. Por isso o microcontrolador sempre consegue iniciar, mesmo que não haja cristal na placa ou que o cristal esteja com defeito. A desvantagem é que ele é menos preciso que um cristal e varia com a temperatura, então para comunicação USB ou para rodar na frequência máxima de 100 MHz é preciso que o software ligue o HSE, configure o PLL e troque a fonte do SYSCLK pelos registradores do RCC. Como os programas da disciplina até agora não configuram o RCC, eles rodam a 16 MHz.
 
## 5. Cristal da Blackpill: Na nossa placa de desenvolvimento (a Blackpill), existe um cristal prateado soldado próximo ao microcontrolador. Ele atua como HSE. Consulte o esquema da placa ou pesquise: qual é a frequência exata (em MHz) desse cristal externo?
 
O cristal HSE da Blackpill STM32F411CEU6 (WeAct) é de 25 MHz, ligado aos pinos PH0 e PH1. É importante notar que outras placas comuns usam 8 MHz (como a Bluepill e várias placas da ST), então a configuração do PLL precisa partir de 25 MHz; se o código for escrito supondo 8 MHz, o clock final fica errado. A placa também tem um cristal LSE de 32,768 kHz, usado pelo RTC.
 
Fontes:
Mischianti, R. WeAct STM32F411CEU6 Black-Pill: high-resolution pinout and specs: [https://mischianti.org/2022/06/07/weact-stm32f411ceu6-black-pill-high-resolution-pinout-and-specs]
Apache NuttX, documentação da placa stm32f411-minimum (WeAct MiniF4): [https://nuttx.apache.org/docs/12.6.0/platforms/arm/stm32f4/boards/stm32f411-minimum/index.html]
 
## III. O Executável: Do Compilador ao Hardware
 
## 6. Na prática de inicialização, gravamos o programa na placa por meio do utilitário st-flash, que recebeu como entrada o arquivo embedded.bin. Posteriormente, verificamos o funcionamento do programa através do GDB, que recebeu o arquivo embedded.elf. Compare os dois arquivos (você pode utilizar o comando ls -l em ambos no terminal, além do file). O que o .elf contém internamente que o .bin não contém? Por qual razão o gravador (st-flash) necessita fundamentalmente do formato .bin para gravar a imagem na memória Flash? Por que o depurador (gdb) é incapaz de operar apenas com o .bin, necessitando da leitura do formato .elf original gerado pelo linker?
 
Comparei os dois arquivos do Lab 03:
 
```
$ ls -l embedded.elf embedded.bin
-rwxr-xr-x 1 ryan ryan   620 Dec 17 20:12 embedded.bin
-rwxr-xr-x 1 ryan ryan 14024 Dec 17 20:18 embedded.elf
$ file embedded.elf embedded.bin
embedded.elf: ELF 32-bit LSB executable, ARM, EABI5 version 1 (SYSV), statically linked, with debug_info, not stripped
embedded.bin: ARM Cortex-M firmware, initial SP at 0x20020000, reset at 0x08000198, NMI at 0x0800021c, HardFault at 0x0800021c, SVCall at 0x0800021c, PendSV at 0x0800021c
```
 
O .bin tem 620 bytes, exatamente o que o --print-memory-usage mostra como uso da Flash (616 bytes da .text mais os 4 bytes do valor inicial da .data), enquanto o .elf tem 14.024 bytes, mais de 20 vezes maior. O file descreve o .elf como um executável ELF de 32 bits para ARM "with debug_info, not stripped", ou seja, com informação de depuração e tabela de símbolos. Já o .bin não tem nenhum cabeçalho que diga o que ele é: o file só o identifica como "ARM Cortex-M firmware" por dedução, lendo as primeiras palavras como se fossem uma tabela de vetores (o SP inicial 0x20020000 e o reset em 0x08000198, os mesmos valores que vi com o od e o nm no Lab 03, aqui mostrados sem o bit Thumb). Ele não encontra ali nenhum nome de função nem de seção. O .bin contém apenas a imagem da memória a partir de 0x08000000: a tabela de vetores, o código, as constantes e o valor inicial da .data, exatamente como devem ficar na Flash. Já o .elf contém, além desses mesmos bytes, várias informações sobre eles: o cabeçalho ELF (que identifica a arquitetura ARM e o ponto de entrada reset_handler), a tabela de seções com o VMA e o LMA de cada uma (é de onde o objdump -h tira os endereços), os segmentos que dizem onde carregar cada parte, a tabela de símbolos com os nomes e endereços de funções e variáveis (o que o nm lê), e as seções de depuração (.debug_info, .debug_line e outras), geradas pelo -g, que relacionam cada endereço com o arquivo e a linha do código-fonte e descrevem os tipos e as variáveis.
 
O gravador precisa do .bin porque a Flash só guarda bytes: ela não entende seções, símbolos ou informação de depuração. O st-flash recebe o .bin e um endereço inicial (0x08000000, informado no comando) e simplesmente escreve os bytes em sequência a partir dali. Como o .bin já é a imagem exata do que deve ficar na memória, não há nada para interpretar. Por outro lado, como o .bin não tem endereços dentro dele, é responsabilidade de quem grava informar onde ele começa.
 
O depurador não consegue trabalhar só com o .bin porque o .bin não tem nomes nem relação com o código-fonte. O gdb precisa da tabela de símbolos para saber onde fica o main quando eu digito break main, e para mostrar o nome da função em que o programa parou. Também precisa das informações de depuração para saber que o endereço 0x08000224 é o início da função add, no arquivo embedded.c, e em qual linha ela está, para colocar breakpoints em linhas do código, para executar linha por linha com next e para mostrar o valor das variáveis com o tipo certo. Com só o .bin, o gdb veria apenas endereços e bytes, e conseguiria no máximo mostrar as instruções em assembly, sem saber a que parte do programa elas pertencem.
 