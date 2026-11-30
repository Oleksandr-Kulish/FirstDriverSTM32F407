/*
 * 003Button_Interrup.c
 *
 *  Created on: Nov 30, 2026
 *      Author: oleks
 */

#include <stdint.h>
#include "stm32f407xx.h"

int main()
{

	GPIO_IRQ_Handling(0);
	return 0;
}

void EXTI0_IRQHandler(void)
{
	GPIO_IRQ_Handling(0);
}
