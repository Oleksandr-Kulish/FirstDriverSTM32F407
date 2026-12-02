/*
 * stm32f407xx_systick_driver.h
 *
 *  Created on: Nov 24, 2026
 *      Author: oleks
 */

#ifndef INC_STM32F407XX_SYSTICK_DRIVER_H_
#define INC_STM32F407XX_SYSTICK_DRIVER_H_

#include <stdint.h>

#define SYSTICK_BASE_ADDR   0xE000E010UL

typedef struct
{
    volatile uint32_t CTRL;   /* Control and status register, offset 0x00 */
    volatile uint32_t LOAD;   /* Reload value register,       offset 0x04 */
    volatile uint32_t VAL;    /* Current value register,      offset 0x08 */
    volatile uint32_t CALIB;  /* Calibration value register,  offset 0x0C */
} SysTick_Reg;

#define SysTick             ((SysTick_Reg*) SYSTICK_BASE_ADDR)

#define SYSCLK_HZ           16000000UL /* Дефолтний HSI після Reset */

void SysTick_Init_1ms(void);
uint32_t millis(void);
void delay(uint32_t ms);

#endif /* INC_STM32F407XX_SYSTICK_DRIVER_H_ */
