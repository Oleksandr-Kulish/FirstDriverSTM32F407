/*
 * 003Button_Interrup.c
 *
 *  Created on: Nov 30, 2026
 *      Author: oleks
 */

#include <stm32f407xx.h>

static GPIO_PinConfig GpioLedConfig = {0};
static GPIO_Handle GpioLed = {0};

static GPIO_PinConfig GpioButtonConfig = {0};
static GPIO_Handle GpioButton = {0};

void LedToggle(GPIO_Handle* pGpioLed);

int main()
{

	GpioLed.pGPIOx = GPIOD;
	GpioLed.pGPIO_PinConfig = &GpioLedConfig;
	GpioButton.pGPIOx = GPIOA;
	GpioButton.pGPIO_PinConfig = &GpioButtonConfig;

	GpioLedConfig.PinNumber = 12;
	GpioLedConfig.PinMode = GPIO_MODE_OUTPUT;
	GpioLedConfig.PinSpeed = GPIO_SPEED_LOW;
	GpioLedConfig.PinOutputType = GPIO_OP_TYPE_PUSH_PULL;
	GpioLedConfig.PulUpPulDonw = GPIO_NO_PUPD;

	GpioButtonConfig.PinNumber = 0;
	GpioButtonConfig.PinMode = GPIO_MODE_IT_RT;
	GpioButtonConfig.PinSpeed = GPIO_SPEED_LOW;
	GpioButtonConfig.PulUpPulDonw = GPIO_NO_PUPD;

	GPIO_ClockControl(GpioLed.pGPIOx, ENABLE);
	GPIO_ClockControl(GpioButton.pGPIOx, ENABLE);
	GPIO_Init(&GpioLed);
	GPIO_Init(&GpioButton);

	SysTick_Init_1ms();

	GPIO_IRQ_Config(IRQ_EXTI0, 0U, ENABLE);

	//uint32_t last_led_toggle = millis();

	while(1)
	{
		/*
		uint32_t now = millis();

		if ((now - last_led_toggle) >= 1000U)
		{
			last_led_toggle = now;
			if(GPIO_ReadFromInputPin(GpioButton.pGPIOx , GpioButtonConfig.PinNumber))
				GPIO_ToggleOutputPin(GpioLed.pGPIOx, GpioLed.pGPIO_PinConfig->PinNumber);
		}
		*/

	}

	return 0;
}


void EXTI0_IRQHandler(void)
{
	LedToggle(&GpioLed);
	GPIO_IRQ_Handling(0);
}

void LedToggle(GPIO_Handle* GpioLed)
{
	GPIO_ToggleOutputPin(GpioLed->pGPIOx , GpioLed->pGPIO_PinConfig->PinNumber);
}




















