/*
 * 001_Led_toggle.c
 *
 *  Created on: Nov 24, 2026
 *      Author: oleks
 */

#include <stm32f407xx.h>


int main()
{
	GPIO_PinConfig GpioLedConfig;
	GPIO_Handle GpioLed = {0};

	GpioLed.pGPIOx = GPIOD;
	GpioLed.pGPIO_PinConfig = &GpioLedConfig;

	GpioLedConfig.PinNumber = 12;
	GpioLedConfig.PinMode = GPIO_MODE_OUTPUT;
	GpioLedConfig.PinSpeed = GPIO_SPEED_LOW;
	GpioLedConfig.PinOutputType = GPIO_OP_TYPE_OPEN_DRAIN;
	GpioLedConfig.PulUpPulDonw = GPIO_PIN_PU;

	GPIO_ClockControl(GpioLed.pGPIOx, ENABLE);
	GPIO_Init(&GpioLed);

	SysTick_Init_1ms();

	uint32_t last_led_toggle = millis();

	while(1)
	{
		uint32_t now = millis();

		if ((now - last_led_toggle) >= 1000U)
		{
			last_led_toggle = now;
			GPIO_ToggleOutputPin(GpioLed.pGPIOx, GpioLed.pGPIO_PinConfig->PinNumber);
		}
	}

	return 0;
}
