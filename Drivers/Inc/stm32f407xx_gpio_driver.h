/*
 * stm32f407xx_gpio_driver.h
 *
 *  Created on: Nov 20, 2026
 *      Author: oleks
 */

#ifndef INC_STM32F407XX_GPIO_DRIVER_H_
#define INC_STM32F407XX_GPIO_DRIVER_H_

#define GPIO_MODE_INPUT 0
#define GPIO_MODE_OUTPUT 1
#define GPIO_MODE_ALTFN 2
#define GPIO_MODE_ANALOG 3
#define GPIO_MODE_IT_FT 4 // interrupt trigger detection by falling edge
#define GPIO_MODE_IT_RT 5 // interrupt trigger detection by raising edge
#define GPIO_MODE_IT_RFT 6// interrupt trigger detection by falling edge and raising edge

#define GPIO_OP_TYPE_PUSH_PULL 0
#define GPIO_OP_TYPE_OPEN_DRAIN 1

#define GPIO_SPEED_LOW      0
#define GPIO_SPEED_MEDIUM   1
#define GPIO_SPEED_FAST     2
#define GPOI_SPEED_HIGH     3

#define GPIO_NO_PUPD        0
#define GPIO_PIN_PU         1
#define GPIO_PIN_PD         2

#include "stm32f407xx.h"

typedef struct
{
	uint32_t PinNumber;
	uint32_t PinMode;
	uint32_t PinSpeed;
	uint32_t PulUpPulDonw;
	uint32_t PinOutputType;
	uint32_t PinAltFunMode;


}GPIO_PinConfig;

typedef struct
{
	GPIO_Reg* pGPIOx;
	GPIO_PinConfig* pGPIO_PinConfig;

}GPIO_Handle;


//Init and deInit
void GPIO_Init(GPIO_Handle* pGPIOHandle);
void GPIO_DeInit(GPIO_Reg* pGPIOx);

//Clock configuration
void GPIO_ClockControl(GPIO_Reg* pGPIOx, uint8_t enable);

//Read and Write
uint8_t GPIO_ReadFromInputPin(GPIO_Reg* pGPIOx , uint8_t pinNumber);
uint16_t GPIO_ReadFromInputPort(GPIO_Reg* pGPIOx);
void GPIO_WriteToOutputPin(GPIO_Reg* pGPIOx , uint8_t pinNumber , uint8_t value);
void GPIO_WriteToOutputPort(GPIO_Reg* pGPIOx , uint16_t value);
void GPIO_ToggleOutputPin(GPIO_Reg* pGPIOx , uint8_t pinNumber);

//IRQ configuration
void GPIO_IRQ_Config(uint8_t IRQNumber , uint8_t IRQPriority , uint8_t enable);
void GPIO_IRQ_Handling(uint8_t pinNumber);



#endif /* INC_STM32F407XX_GPIO_DRIVER_H_ */
