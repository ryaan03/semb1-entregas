/**
 * @file startup.c
 * @brief Tabela de vetores e tratador de Reset do STM32F411.
 *
 * Prepara a memória para o programa C (copia a .data e zera a .bss) e
 * chama main(). Os limites das seções vêm do linker script.
 *
 * @author Daniel P. Carvalho <daniel.carvalho@ufu.br>
 * @date 2021
 *
 * @copyright Copyright (c) 2021 Daniel P. Carvalho.
 * SPDX-License-Identifier: MIT
 */

/* --- Included Files ----------------------------------------------------- */

#include <stdint.h>

/* --- Pre-processor Definitions ------------------------------------------ */

#define SRAM_START  0x20000000U               /* Início da SRAM. */
#define SRAM_SIZE   (128U * 1024U)            /* 128 KB no STM32F411. */
#define SRAM_END    (SRAM_START + SRAM_SIZE)  /* Fim da SRAM. */

#define STACK_START SRAM_END                  /* Topo inicial da pilha. */

/* --- Function Prototypes ------------------------------------------------ */

int main(void);

/* Tratadores das exceções de sistema. Todos, exceto o de Reset, são
 * apelidos fracos de default_handler: basta definir uma função com o
 * mesmo nome em outro arquivo para substituí-los.
 */

void reset_handler(void);
void nmi_handler(void) __attribute__((weak, alias("default_handler")));
void hardfault_handler(void)
  __attribute__((weak, alias("default_handler")));
void memmanage_handler(void)
  __attribute__((weak, alias("default_handler")));
void busfault_handler(void)
  __attribute__((weak, alias("default_handler")));
void usagefault_handler(void)
  __attribute__((weak, alias("default_handler")));
void svc_handler(void) __attribute__((weak, alias("default_handler")));
void debugmon_handler(void)
  __attribute__((weak, alias("default_handler")));
void pendsv_handler(void) __attribute__((weak, alias("default_handler")));
void systick_handler(void)
  __attribute__((weak, alias("default_handler")));

/* Tratadores das interrupções de periféricos (IRQ 0 a 85), conforme a
 * Table 37 do RM0383. Também são apelidos fracos de default_handler.
 */

void wwdg_irq_handler(void)
  __attribute__((weak, alias("default_handler"))); /* IRQ 0 */
void pvd_irq_handler(void)
  __attribute__((weak, alias("default_handler"))); /* IRQ 1: EXTI16 / PVD */
void tamp_stamp_irq_handler(void)
  __attribute__((weak, alias("default_handler"))); /* IRQ 2: EXTI21 / TAMP_STAMP */
void rtc_wkup_irq_handler(void)
  __attribute__((weak, alias("default_handler"))); /* IRQ 3: EXTI22 / RTC_WKUP */
void flash_irq_handler(void)
  __attribute__((weak, alias("default_handler"))); /* IRQ 4 */
void rcc_irq_handler(void)
  __attribute__((weak, alias("default_handler"))); /* IRQ 5 */
void exti0_irq_handler(void)
  __attribute__((weak, alias("default_handler"))); /* IRQ 6 */
void exti1_irq_handler(void)
  __attribute__((weak, alias("default_handler"))); /* IRQ 7 */
void exti2_irq_handler(void)
  __attribute__((weak, alias("default_handler"))); /* IRQ 8 */
void exti3_irq_handler(void)
  __attribute__((weak, alias("default_handler"))); /* IRQ 9 */
void exti4_irq_handler(void)
  __attribute__((weak, alias("default_handler"))); /* IRQ 10 */
void dma1_stream0_irq_handler(void)
  __attribute__((weak, alias("default_handler"))); /* IRQ 11 */
void dma1_stream1_irq_handler(void)
  __attribute__((weak, alias("default_handler"))); /* IRQ 12 */
void dma1_stream2_irq_handler(void)
  __attribute__((weak, alias("default_handler"))); /* IRQ 13 */
void dma1_stream3_irq_handler(void)
  __attribute__((weak, alias("default_handler"))); /* IRQ 14 */
void dma1_stream4_irq_handler(void)
  __attribute__((weak, alias("default_handler"))); /* IRQ 15 */
void dma1_stream5_irq_handler(void)
  __attribute__((weak, alias("default_handler"))); /* IRQ 16 */
void dma1_stream6_irq_handler(void)
  __attribute__((weak, alias("default_handler"))); /* IRQ 17 */
void adc_irq_handler(void)
  __attribute__((weak, alias("default_handler"))); /* IRQ 18 */
void exti9_5_irq_handler(void)
  __attribute__((weak, alias("default_handler"))); /* IRQ 23 */
void tim1_brk_tim9_irq_handler(void)
  __attribute__((weak, alias("default_handler"))); /* IRQ 24 */
void tim1_up_tim10_irq_handler(void)
  __attribute__((weak, alias("default_handler"))); /* IRQ 25 */
void tim1_trg_com_tim11_irq_handler(void)
  __attribute__((weak, alias("default_handler"))); /* IRQ 26 */
void tim1_cc_irq_handler(void)
  __attribute__((weak, alias("default_handler"))); /* IRQ 27 */
void tim2_irq_handler(void)
  __attribute__((weak, alias("default_handler"))); /* IRQ 28 */
void tim3_irq_handler(void)
  __attribute__((weak, alias("default_handler"))); /* IRQ 29 */
void tim4_irq_handler(void)
  __attribute__((weak, alias("default_handler"))); /* IRQ 30 */
void i2c1_ev_irq_handler(void)
  __attribute__((weak, alias("default_handler"))); /* IRQ 31 */
void i2c1_er_irq_handler(void)
  __attribute__((weak, alias("default_handler"))); /* IRQ 32 */
void i2c2_ev_irq_handler(void)
  __attribute__((weak, alias("default_handler"))); /* IRQ 33 */
void i2c2_er_irq_handler(void)
  __attribute__((weak, alias("default_handler"))); /* IRQ 34 */
void spi1_irq_handler(void)
  __attribute__((weak, alias("default_handler"))); /* IRQ 35 */
void spi2_irq_handler(void)
  __attribute__((weak, alias("default_handler"))); /* IRQ 36 */
void usart1_irq_handler(void)
  __attribute__((weak, alias("default_handler"))); /* IRQ 37 */
void usart2_irq_handler(void)
  __attribute__((weak, alias("default_handler"))); /* IRQ 38 */
void exti15_10_irq_handler(void)
  __attribute__((weak, alias("default_handler"))); /* IRQ 40 */
void rtc_alarm_irq_handler(void)
  __attribute__((weak, alias("default_handler"))); /* IRQ 41: EXTI17 / RTC_Alarm */
void otg_fs_wkup_irq_handler(void)
  __attribute__((weak, alias("default_handler"))); /* IRQ 42: EXTI18 / OTG_FS_WKUP */
void dma1_stream7_irq_handler(void)
  __attribute__((weak, alias("default_handler"))); /* IRQ 47 */
void sdio_irq_handler(void)
  __attribute__((weak, alias("default_handler"))); /* IRQ 49 */
void tim5_irq_handler(void)
  __attribute__((weak, alias("default_handler"))); /* IRQ 50 */
void spi3_irq_handler(void)
  __attribute__((weak, alias("default_handler"))); /* IRQ 51 */
void dma2_stream0_irq_handler(void)
  __attribute__((weak, alias("default_handler"))); /* IRQ 56 */
void dma2_stream1_irq_handler(void)
  __attribute__((weak, alias("default_handler"))); /* IRQ 57 */
void dma2_stream2_irq_handler(void)
  __attribute__((weak, alias("default_handler"))); /* IRQ 58 */
void dma2_stream3_irq_handler(void)
  __attribute__((weak, alias("default_handler"))); /* IRQ 59 */
void dma2_stream4_irq_handler(void)
  __attribute__((weak, alias("default_handler"))); /* IRQ 60 */
void otg_fs_irq_handler(void)
  __attribute__((weak, alias("default_handler"))); /* IRQ 67 */
void dma2_stream5_irq_handler(void)
  __attribute__((weak, alias("default_handler"))); /* IRQ 68 */
void dma2_stream6_irq_handler(void)
  __attribute__((weak, alias("default_handler"))); /* IRQ 69 */
void dma2_stream7_irq_handler(void)
  __attribute__((weak, alias("default_handler"))); /* IRQ 70 */
void usart6_irq_handler(void)
  __attribute__((weak, alias("default_handler"))); /* IRQ 71 */
void i2c3_ev_irq_handler(void)
  __attribute__((weak, alias("default_handler"))); /* IRQ 72 */
void i2c3_er_irq_handler(void)
  __attribute__((weak, alias("default_handler"))); /* IRQ 73 */
void fpu_irq_handler(void)
  __attribute__((weak, alias("default_handler"))); /* IRQ 81 */
void spi4_irq_handler(void)
  __attribute__((weak, alias("default_handler"))); /* IRQ 84 */
void spi5_irq_handler(void)
  __attribute__((weak, alias("default_handler"))); /* IRQ 85 */

/* --- External Data ------------------------------------------------------ */

/* Símbolos definidos pelo linker script. */

extern uint32_t _sdata;     /* Início da seção .data na SRAM. */
extern uint32_t _edata;     /* Fim da seção .data na SRAM. */
extern uint32_t _la_data;   /* Origem da seção .data na Flash. */

extern uint32_t _sbss;      /* Início da seção .bss. */
extern uint32_t _ebss;      /* Fim da seção .bss. */

/* --- Public Data -------------------------------------------------------- */

/* Tabela de vetores. A seção .isr_vectors é posicionada pelo linker
 * script no início da Flash.
 */

uint32_t g_vectors[] __attribute__((section(".isr_vectors"))) =
{
  STACK_START,                            /* 0x0000 0000 */
  (uint32_t)reset_handler,                /* 0x0000 0004 */
  (uint32_t)nmi_handler,                  /* 0x0000 0008 */
  (uint32_t)hardfault_handler,            /* 0x0000 000c */
  (uint32_t)memmanage_handler,            /* 0x0000 0010 */
  (uint32_t)busfault_handler,             /* 0x0000 0014 */
  (uint32_t)usagefault_handler,           /* 0x0000 0018 */
  0,                                      /* 0x0000 001c: reservado. */
  0,                                      /* 0x0000 0020: reservado. */
  0,                                      /* 0x0000 0024: reservado. */
  0,                                      /* 0x0000 0028: reservado. */
  (uint32_t)svc_handler,                  /* 0x0000 002c */
  (uint32_t)debugmon_handler,             /* 0x0000 0030 */
  0,                                      /* 0x0000 0034: reservado. */
  (uint32_t)pendsv_handler,               /* 0x0000 0038 */
  (uint32_t)systick_handler,              /* 0x0000 003c */

  /* Interrupções de periféricos (IRQ 0 a 85). */

  (uint32_t)wwdg_irq_handler,             /* 0x0000 0040: IRQ 0 */
  (uint32_t)pvd_irq_handler,              /* 0x0000 0044: IRQ 1 */
  (uint32_t)tamp_stamp_irq_handler,       /* 0x0000 0048: IRQ 2 */
  (uint32_t)rtc_wkup_irq_handler,         /* 0x0000 004c: IRQ 3 */
  (uint32_t)flash_irq_handler,            /* 0x0000 0050: IRQ 4 */
  (uint32_t)rcc_irq_handler,              /* 0x0000 0054: IRQ 5 */
  (uint32_t)exti0_irq_handler,            /* 0x0000 0058: IRQ 6 */
  (uint32_t)exti1_irq_handler,            /* 0x0000 005c: IRQ 7 */
  (uint32_t)exti2_irq_handler,            /* 0x0000 0060: IRQ 8 */
  (uint32_t)exti3_irq_handler,            /* 0x0000 0064: IRQ 9 */
  (uint32_t)exti4_irq_handler,            /* 0x0000 0068: IRQ 10 */
  (uint32_t)dma1_stream0_irq_handler,     /* 0x0000 006c: IRQ 11 */
  (uint32_t)dma1_stream1_irq_handler,     /* 0x0000 0070: IRQ 12 */
  (uint32_t)dma1_stream2_irq_handler,     /* 0x0000 0074: IRQ 13 */
  (uint32_t)dma1_stream3_irq_handler,     /* 0x0000 0078: IRQ 14 */
  (uint32_t)dma1_stream4_irq_handler,     /* 0x0000 007c: IRQ 15 */
  (uint32_t)dma1_stream5_irq_handler,     /* 0x0000 0080: IRQ 16 */
  (uint32_t)dma1_stream6_irq_handler,     /* 0x0000 0084: IRQ 17 */
  (uint32_t)adc_irq_handler,              /* 0x0000 0088: IRQ 18 */
  0,                                      /* 0x0000 008c: IRQ 19 reservado. */
  0,                                      /* 0x0000 0090: IRQ 20 reservado. */
  0,                                      /* 0x0000 0094: IRQ 21 reservado. */
  0,                                      /* 0x0000 0098: IRQ 22 reservado. */
  (uint32_t)exti9_5_irq_handler,          /* 0x0000 009c: IRQ 23 */
  (uint32_t)tim1_brk_tim9_irq_handler,    /* 0x0000 00a0: IRQ 24 */
  (uint32_t)tim1_up_tim10_irq_handler,    /* 0x0000 00a4: IRQ 25 */
  (uint32_t)tim1_trg_com_tim11_irq_handler,/* 0x0000 00a8: IRQ 26 */
  (uint32_t)tim1_cc_irq_handler,          /* 0x0000 00ac: IRQ 27 */
  (uint32_t)tim2_irq_handler,             /* 0x0000 00b0: IRQ 28 */
  (uint32_t)tim3_irq_handler,             /* 0x0000 00b4: IRQ 29 */
  (uint32_t)tim4_irq_handler,             /* 0x0000 00b8: IRQ 30 */
  (uint32_t)i2c1_ev_irq_handler,          /* 0x0000 00bc: IRQ 31 */
  (uint32_t)i2c1_er_irq_handler,          /* 0x0000 00c0: IRQ 32 */
  (uint32_t)i2c2_ev_irq_handler,          /* 0x0000 00c4: IRQ 33 */
  (uint32_t)i2c2_er_irq_handler,          /* 0x0000 00c8: IRQ 34 */
  (uint32_t)spi1_irq_handler,             /* 0x0000 00cc: IRQ 35 */
  (uint32_t)spi2_irq_handler,             /* 0x0000 00d0: IRQ 36 */
  (uint32_t)usart1_irq_handler,           /* 0x0000 00d4: IRQ 37 */
  (uint32_t)usart2_irq_handler,           /* 0x0000 00d8: IRQ 38 */
  0,                                      /* 0x0000 00dc: IRQ 39 reservado. */
  (uint32_t)exti15_10_irq_handler,        /* 0x0000 00e0: IRQ 40 */
  (uint32_t)rtc_alarm_irq_handler,        /* 0x0000 00e4: IRQ 41 */
  (uint32_t)otg_fs_wkup_irq_handler,      /* 0x0000 00e8: IRQ 42 */
  0,                                      /* 0x0000 00ec: IRQ 43 reservado. */
  0,                                      /* 0x0000 00f0: IRQ 44 reservado. */
  0,                                      /* 0x0000 00f4: IRQ 45 reservado. */
  0,                                      /* 0x0000 00f8: IRQ 46 reservado. */
  (uint32_t)dma1_stream7_irq_handler,     /* 0x0000 00fc: IRQ 47 */
  0,                                      /* 0x0000 0100: IRQ 48 reservado. */
  (uint32_t)sdio_irq_handler,             /* 0x0000 0104: IRQ 49 */
  (uint32_t)tim5_irq_handler,             /* 0x0000 0108: IRQ 50 */
  (uint32_t)spi3_irq_handler,             /* 0x0000 010c: IRQ 51 */
  0,                                      /* 0x0000 0110: IRQ 52 reservado. */
  0,                                      /* 0x0000 0114: IRQ 53 reservado. */
  0,                                      /* 0x0000 0118: IRQ 54 reservado. */
  0,                                      /* 0x0000 011c: IRQ 55 reservado. */
  (uint32_t)dma2_stream0_irq_handler,     /* 0x0000 0120: IRQ 56 */
  (uint32_t)dma2_stream1_irq_handler,     /* 0x0000 0124: IRQ 57 */
  (uint32_t)dma2_stream2_irq_handler,     /* 0x0000 0128: IRQ 58 */
  (uint32_t)dma2_stream3_irq_handler,     /* 0x0000 012c: IRQ 59 */
  (uint32_t)dma2_stream4_irq_handler,     /* 0x0000 0130: IRQ 60 */
  0,                                      /* 0x0000 0134: IRQ 61 reservado. */
  0,                                      /* 0x0000 0138: IRQ 62 reservado. */
  0,                                      /* 0x0000 013c: IRQ 63 reservado. */
  0,                                      /* 0x0000 0140: IRQ 64 reservado. */
  0,                                      /* 0x0000 0144: IRQ 65 reservado. */
  0,                                      /* 0x0000 0148: IRQ 66 reservado. */
  (uint32_t)otg_fs_irq_handler,           /* 0x0000 014c: IRQ 67 */
  (uint32_t)dma2_stream5_irq_handler,     /* 0x0000 0150: IRQ 68 */
  (uint32_t)dma2_stream6_irq_handler,     /* 0x0000 0154: IRQ 69 */
  (uint32_t)dma2_stream7_irq_handler,     /* 0x0000 0158: IRQ 70 */
  (uint32_t)usart6_irq_handler,           /* 0x0000 015c: IRQ 71 */
  (uint32_t)i2c3_ev_irq_handler,          /* 0x0000 0160: IRQ 72 */
  (uint32_t)i2c3_er_irq_handler,          /* 0x0000 0164: IRQ 73 */
  0,                                      /* 0x0000 0168: IRQ 74 reservado. */
  0,                                      /* 0x0000 016c: IRQ 75 reservado. */
  0,                                      /* 0x0000 0170: IRQ 76 reservado. */
  0,                                      /* 0x0000 0174: IRQ 77 reservado. */
  0,                                      /* 0x0000 0178: IRQ 78 reservado. */
  0,                                      /* 0x0000 017c: IRQ 79 reservado. */
  0,                                      /* 0x0000 0180: IRQ 80 reservado. */
  (uint32_t)fpu_irq_handler,              /* 0x0000 0184: IRQ 81 */
  0,                                      /* 0x0000 0188: IRQ 82 reservado. */
  0,                                      /* 0x0000 018c: IRQ 83 reservado. */
  (uint32_t)spi4_irq_handler,             /* 0x0000 0190: IRQ 84 */
  (uint32_t)spi5_irq_handler,             /* 0x0000 0194: IRQ 85 */
};

/* --- Public Functions --------------------------------------------------- */

/**
 * @brief Tratador de Reset: primeira função executada após o reset.
 *
 * Copia a seção .data da Flash para a SRAM, zera a seção .bss e chama
 * main().
 */

void reset_handler(void)
{
  uint32_t i;
  uint32_t size;
  uint8_t *dst;
  uint8_t *src;

  /* Copia a seção .data da Flash (LMA) para a SRAM (VMA). */

  size = (uint32_t)&_edata - (uint32_t)&_sdata;
  dst  = (uint8_t *)&_sdata;
  src  = (uint8_t *)&_la_data;

  for (i = 0; i < size; i++)
    {
      *dst++ = *src++;
    }

  /* Preenche a seção .bss com zeros. */

  size = (uint32_t)&_ebss - (uint32_t)&_sbss;
  dst  = (uint8_t *)&_sbss;

  for (i = 0; i < size; i++)
    {
      *dst++ = 0;
    }

  /* Só agora o ambiente do C está pronto. */

  main();
}

/**
 * @brief Tratador padrão das exceções não implementadas.
 *
 * Trava o processador em um laço infinito, em vez de deixá-lo saltar
 * para um endereço inválido. Com o depurador, é fácil ver que o
 * programa parou aqui.
 */

void default_handler(void)
{
  while (1)
    {
    }
}
