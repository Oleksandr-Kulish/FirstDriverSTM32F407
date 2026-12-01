/*
 * stm32f407xx_ADC_driver.h
 *
 *  Created on: Dec 1, 2026
 *      Author: oleks
 */

#ifndef INC_STM32F407XX_ADC_DRIVER_H_
#define INC_STM32F407XX_ADC_DRIVER_H_

#define ADC1_BASE_ADDR          0x40012000UL
#define ADC_COMMON_BASE_ADDR    0x40012300UL

uint16_t ADC1_Read(void);
void ADC1_Init(void);

typedef struct
{
    volatile uint32_t SR;       /* Status register,                        offset: 0x00 */
    volatile uint32_t CR1;      /* Control register 1,                     offset: 0x04 */
    volatile uint32_t CR2;      /* Control register 2,                     offset: 0x08 */
    volatile uint32_t SMPR1;    /* Sample time register 1 (ch 10..18),     offset: 0x0C */
    volatile uint32_t SMPR2;    /* Sample time register 2 (ch 0..9),       offset: 0x10 */
    volatile uint32_t JOFR1;    /* Injected channel data offset reg 1,     offset: 0x14 */
    volatile uint32_t JOFR2;    /* Injected channel data offset reg 2,     offset: 0x18 */
    volatile uint32_t JOFR3;    /* Injected channel data offset reg 3,     offset: 0x1C */
    volatile uint32_t JOFR4;    /* Injected channel data offset reg 4,     offset: 0x20 */
    volatile uint32_t HTR;      /* Watchdog higher threshold register,     offset: 0x24 */
    volatile uint32_t LTR;      /* Watchdog lower threshold register,      offset: 0x28 */
    volatile uint32_t SQR1;     /* Regular sequence register 1,            offset: 0x2C */
    volatile uint32_t SQR2;     /* Regular sequence register 2,            offset: 0x30 */
    volatile uint32_t SQR3;     /* Regular sequence register 3,            offset: 0x34 */
    volatile uint32_t JSQR;     /* Injected sequence register,             offset: 0x38 */
    volatile uint32_t JDR1;     /* Injected data register 1,               offset: 0x3C */
    volatile uint32_t JDR2;     /* Injected data register 2,               offset: 0x40 */
    volatile uint32_t JDR3;     /* Injected data register 3,               offset: 0x44 */
    volatile uint32_t JDR4;     /* Injected data register 4,               offset: 0x48 */
    volatile uint32_t DR;       /* Regular data register,                  offset: 0x4C */
} ADC_Reg;

typedef struct
{
    volatile uint32_t CSR;      /* Common status register,                 offset: 0x00 */
    volatile uint32_t CCR;      /* Common control register,                offset: 0x04 */
    volatile uint32_t CDR;      /* Common regular data register,           offset: 0x08 */
} ADC_Common_Reg;

#define ADC1                    ((ADC_Reg*) ADC1_BASE_ADDR)
#define ADC_COMMON              ((ADC_Common_Reg*) ADC_COMMON_BASE_ADDR)

/* Макрос увімкнення тактування ADC1 (RCC_APB2ENR, біт 8) */
#define ADC1_CLK_EN()           (RCC->APB2ENR |= (1U << 8U))

#endif /* INC_STM32F407XX_ADC_DRIVER_H_ */
