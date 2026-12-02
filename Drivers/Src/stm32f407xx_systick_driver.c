/*
 * stm32f407xx_systick_driver.c
 *
 *  Created on: Nov 24, 2026
 *      Author: oleks
 */
#include <stm32f407xx_systick_driver.h>

static volatile uint32_t g_ms_ticks = 0U;

void SysTick_Init_1ms(void)
{
    /* (16 000 000 / 1000) - 1 = 15999 тактів між переповненнями (1 мс) */
    SysTick->LOAD = (SYSCLK_HZ / 1000U) - 1U;
    SysTick->VAL  = 0U; /* Скидаємо поточне значення та COUNTFLAG */

    /* Біт 2 (CLKSOURCE): 1 = тактування від тактового сигналу процесора (HCLK/AHB)
     * Біт 1 (TICKINT):   1 = генерувати запит переривання при досягненні 0
     * Біт 0 (ENABLE):    1 = запустити лічильник
     */
    SysTick->CTRL = (1U << 2) | (1U << 1) | (1U << 0);
}

/* Стандартне ім'я обробника у startup-файлі STM32F407 */
void SysTick_Handler(void)
{
    g_ms_ticks++;
}

/* Атомарне читання 32-бітного лічильника для 32-бітного ядра Cortex-M4 */
uint32_t millis(void)
{
    return g_ms_ticks;
}

void delay(uint32_t ms)
{
    uint32_t start_tick = millis();

    /* Беззнакова різниця (uint32_t) коректно працює навіть при переповненні g_ms_ticks */
    while ((millis() - start_tick) < ms)
    {
    }
}
