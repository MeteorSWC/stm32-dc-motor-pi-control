#ifndef __SYS_H
#define __SYS_H

#include "stm32f10x.h"

/*
 * ARM Cortex-M3 Bit-Band Peripheral Access Macros
 * Formula: bit_word_addr = bit_band_base + (byte_offset * 32) + (bit_number * 4)
 */
#define BITBAND(addr, bitnum)  (((addr) & 0xF0000000UL) + 0x02000000UL + (((addr) & 0x000FFFFFUL) << 5) + ((bitnum) << 2))
#define MEM_ADDR(addr)         (*((volatile unsigned long *)(addr)))
#define BIT_ADDR(addr, bitnum) MEM_ADDR(BITBAND((addr), (bitnum)))

#define GPIOA_ODR_Addr (GPIOA_BASE + 0x0CU)
#define GPIOB_ODR_Addr (GPIOB_BASE + 0x0CU)
#define GPIOC_ODR_Addr (GPIOC_BASE + 0x0CU)
#define GPIOD_ODR_Addr (GPIOD_BASE + 0x0CU)
#define GPIOE_ODR_Addr (GPIOE_BASE + 0x0CU)
#define GPIOF_ODR_Addr (GPIOF_BASE + 0x0CU)
#define GPIOG_ODR_Addr (GPIOG_BASE + 0x0CU)

#define GPIOA_IDR_Addr (GPIOA_BASE + 0x08U)
#define GPIOB_IDR_Addr (GPIOB_BASE + 0x08U)
#define GPIOC_IDR_Addr (GPIOC_BASE + 0x08U)
#define GPIOD_IDR_Addr (GPIOD_BASE + 0x08U)
#define GPIOE_IDR_Addr (GPIOE_BASE + 0x08U)
#define GPIOF_IDR_Addr (GPIOF_BASE + 0x08U)
#define GPIOG_IDR_Addr (GPIOG_BASE + 0x08U)

#define PAout(n) BIT_ADDR(GPIOA_ODR_Addr, (n))
#define PAin(n)  BIT_ADDR(GPIOA_IDR_Addr, (n))

#define PBout(n) BIT_ADDR(GPIOB_ODR_Addr, (n))
#define PBin(n)  BIT_ADDR(GPIOB_IDR_Addr, (n))

#define PCout(n) BIT_ADDR(GPIOC_ODR_Addr, (n))
#define PCin(n)  BIT_ADDR(GPIOC_IDR_Addr, (n))

#define PDout(n) BIT_ADDR(GPIOD_ODR_Addr, (n))
#define PDin(n)  BIT_ADDR(GPIOD_IDR_Addr, (n))

#define PEout(n) BIT_ADDR(GPIOE_ODR_Addr, (n))
#define PEin(n)  BIT_ADDR(GPIOE_IDR_Addr, (n))

#define PFout(n) BIT_ADDR(GPIOF_ODR_Addr, (n))
#define PFin(n)  BIT_ADDR(GPIOF_IDR_Addr, (n))

#define PGout(n) BIT_ADDR(GPIOG_ODR_Addr, (n))
#define PGin(n)  BIT_ADDR(GPIOG_IDR_Addr, (n))

void WFI_SET(void);
void INTX_DISABLE(void);
void INTX_ENABLE(void);

#endif /* __SYS_H */