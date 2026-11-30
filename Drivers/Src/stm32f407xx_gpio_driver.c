/*
 * stm32f407xx_gpio_driver.c
 *
 *  Created on: Nov 20, 2026
 *      Author: oleks
 */

#include "stm32f407xx_gpio_driver.h"

/*
 * function 	- GPIO_Init
 *
 * brief 		- Initialize the GPIO port
 *
 * param[in]    - GPIO base address and parameters to configure ( pin number , output type , etc)
 *
 * return 		- None
 */
void GPIO_Init(GPIO_Handle* pGPIOHandle)
{
    uint32_t temp = 0;
    uint8_t pin = pGPIOHandle->pGPIO_PinConfig->PinNumber;

    // 1. Налаштування режиму роботи піна (MODER: 2 біти на пін)
    if (pGPIOHandle->pGPIO_PinConfig->PinMode <= GPIO_MODE_ANALOG)
    {
        temp = (pGPIOHandle->pGPIO_PinConfig->PinMode << (2U * pin));
        pGPIOHandle->pGPIOx->MODER &= ~(0x3U << (2U * pin));
        pGPIOHandle->pGPIOx->MODER |= temp;
    }
    else
    {
    	if (pGPIOHandle->pGPIO_PinConfig->PinMode == GPIO_MODE_IT_FT)
    	{
    	    EXTI->FTSR |=  (1U << pin);
    	    EXTI->RTSR &= ~(1U << pin);
    	}
    	else if (pGPIOHandle->pGPIO_PinConfig->PinMode == GPIO_MODE_IT_RT)
    	{
    	    EXTI->RTSR |=  (1U << pin);
    	    EXTI->FTSR &= ~(1U << pin);
    	}
    	else if (pGPIOHandle->pGPIO_PinConfig->PinMode == GPIO_MODE_IT_RFT)
    	{
    	    EXTI->FTSR |= (1U << pin);
    	    EXTI->RTSR |= (1U << pin);
    	}

    	uint8_t temp1 = pin / 4U;
    	uint8_t temp2 = pin % 4U;
    	uint8_t portNumber = GPIO_PORT_TO_NUMBER(pGPIOHandle->pGPIOx);

    	SYSCFG_CLK_EN();
    	SYSCFG->EXTICR[temp1] &= ~(0xFU << (temp2 * 4U));
    	SYSCFG->EXTICR[temp1] |=  ((uint32_t)portNumber << (temp2 * 4U));

    	EXTI->IMR |= (1U << pin);
    }

    temp = 0;

    // 2. Налаштування швидкості (OSPEEDR: 2 біти на пін)
    temp = (pGPIOHandle->pGPIO_PinConfig->PinSpeed << (2U * pin));
    pGPIOHandle->pGPIOx->OSPEEDR &= ~(0x3U << (2U * pin));
    pGPIOHandle->pGPIOx->OSPEEDR |= temp;

    temp = 0;

    // 3. Налаштування підтягуючих резисторів (PUPDR: 2 біти на пін)
    temp = (pGPIOHandle->pGPIO_PinConfig->PulUpPulDonw << (2U * pin));
    pGPIOHandle->pGPIOx->PUPDR &= ~(0x3U << (2U * pin));
    pGPIOHandle->pGPIOx->PUPDR |= temp;

    temp = 0;

    // 4. Налаштування типу виходу (OTYPER: 1 біт на пін)
    temp = (pGPIOHandle->pGPIO_PinConfig->PinOutputType << pin);
    pGPIOHandle->pGPIOx->OTYPER &= ~(0x1U << pin);
    pGPIOHandle->pGPIOx->OTYPER |= temp;

    temp = 0;

    // 5. Налаштування альтернативної функції (AFRL / AFRH: 4 біти на пін)
    if (pGPIOHandle->pGPIO_PinConfig->PinMode == GPIO_MODE_ALTFN)
    {
        uint32_t temp1 = pin / 8U;
        uint32_t temp2 = pin % 8U;

        temp = (pGPIOHandle->pGPIO_PinConfig->PinAltFunMode << (4U * temp2));

        if (temp1 == 0U)
        {
            pGPIOHandle->pGPIOx->AFRL &= ~(0xFU << (4U * temp2));
            pGPIOHandle->pGPIOx->AFRL |= temp;
        }
        else
        {
            pGPIOHandle->pGPIOx->AFRH &= ~(0xFU << (4U * temp2));
            pGPIOHandle->pGPIOx->AFRH |= temp;
        }
    }
}
void GPIO_DeInit(GPIO_Reg* pGPIOx)
{
    if (pGPIOx == GPIOA)      { GPIOA_CLK_DI(); }
    else if (pGPIOx == GPIOB) { GPIOB_CLK_DI(); }
    else if (pGPIOx == GPIOC) { GPIOC_CLK_DI(); }
    else if (pGPIOx == GPIOD) { GPIOD_CLK_DI(); }
    else if (pGPIOx == GPIOE) { GPIOE_CLK_DI(); }
}

/*
 * function 	- GPIO_ClockControl
 *
 * brief 		- Enables or disables peripheral clock for the given GPIO port
 *
 * param[in]    - GPIO port base address
 * param[in]	- ENABLE or DISABLE macros
 *
 * return 		- None
 */
void GPIO_ClockControl(GPIO_Reg* pGPIOx, uint8_t enable)
{
	if (enable)
	    {
	        if (pGPIOx == GPIOA)      { GPIOA_CLK_EN(); }
	        else if (pGPIOx == GPIOB) { GPIOB_CLK_EN(); }
	        else if (pGPIOx == GPIOC) { GPIOC_CLK_EN(); }
	        else if (pGPIOx == GPIOD) { GPIOD_CLK_EN(); }
	        else if (pGPIOx == GPIOE) { GPIOE_CLK_EN(); }

	    }
	else
	    {
	        if (pGPIOx == GPIOA)      { GPIOA_CLK_DI(); }
	        else if (pGPIOx == GPIOB) { GPIOB_CLK_DI(); }
	        else if (pGPIOx == GPIOC) { GPIOC_CLK_DI(); }
	        else if (pGPIOx == GPIOD) { GPIOD_CLK_DI(); }
	        else if (pGPIOx == GPIOE) { GPIOE_CLK_DI(); }
	    }
}

//Read and Write
uint8_t GPIO_ReadFromInputPin(GPIO_Reg* pGPIOx , uint8_t pinNumber)
{
	uint8_t value;
	value = (uint8_t)((pGPIOx->IDR >> pinNumber) & 0x00000001);

	return value;
}
uint16_t GPIO_ReadFromInputPort(GPIO_Reg* pGPIOx)
{
	uint16_t value;

	value = (uint16_t)(pGPIOx->IDR);

	return value;
}

void GPIO_WriteToOutputPin(GPIO_Reg* pGPIOx , uint8_t pinNumber , uint8_t value)
{
	if (value == 1)
	{
		pGPIOx->ODR |= (1U << pinNumber);
	}
	else
	{
		pGPIOx->ODR &= ~(1U << pinNumber);
	}
}
void GPIO_WriteToOutputPort(GPIO_Reg* pGPIOx , uint16_t value)
{
	pGPIOx->ODR = value;
}
void GPIO_ToggleOutputPin(GPIO_Reg* pGPIOx , uint8_t pinNumber)
{
	pGPIOx->ODR ^= (1 << pinNumber);
}

//IRQ configuration
void GPIO_IRQ_Config(uint8_t IRQNumber , uint8_t IRQPriority , uint8_t en_di)
{
	uint8_t temp1 = IRQNumber / 32U;
	uint8_t temp2 = IRQNumber % 32U;

	if(en_di == ENABLE)
	{
		volatile uint32_t* ISER = (volatile uint32_t*) (NVIC_ISER0 + (0x04U * temp1));
		*ISER |= (0x01U << temp2);
	}
	else if (en_di == DISABLE)
	{
		volatile uint32_t* ICER = (volatile uint32_t*) (NVIC_ICER0 + (0x04U * temp1));
		*ICER |= (0x01U << temp2);
	}

	uint8_t ipr_reg_idx   = IRQNumber / 4U;
	uint8_t ipr_field_idx = IRQNumber % 4U;
	uint8_t shift_amount = (ipr_field_idx * 8U) + (8U - NO_PR_BITS_IMPLEMENTED);

	volatile uint32_t* IPR = (volatile uint32_t*)(NVIC_IPR_BASEADDR + (0x04U * ipr_reg_idx));

	*IPR &= ~(0xFFU << (ipr_field_idx * 8U));
	*IPR |=  ((uint32_t)(IRQPriority & 0x0FU) << shift_amount);
}

void GPIO_IRQ_Handling(uint8_t pinNumber)
{
	if(EXTI->PR & (uint32_t)(1U << pinNumber))
	{
		EXTI->PR |= (1U << pinNumber);
	}
}



