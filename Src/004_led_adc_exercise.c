/*
 * 004_led_adc_exercise.c
 *
 *  Created on: Dec 2, 2026
 *      Author: oleks
 */


#include <stm32f407xx.h>

static GPIO_PinConfig GpioLedConfig = {0};
static GPIO_Handle GpioLed = {0};

static GPIO_PinConfig GpioAdcConfig = {0};
static GPIO_Handle GpioAdc = {0};

void LedToggle(uint8_t pinNumber);
void LedEnable(uint8_t pinNumber);
void LedDisable(uint8_t pinNumber);

static volatile uint16_t adc_raw = 0;

int main(void)
{
	GpioLed.pGPIOx = GPIOE;
	GpioLed.pGPIO_PinConfig = &GpioLedConfig;
	GpioAdc.pGPIOx = GPIOA;
	GpioAdc.pGPIO_PinConfig = &GpioAdcConfig;

	GpioLedConfig.PinMode = GPIO_MODE_OUTPUT;
	GpioLedConfig.PinSpeed = GPIO_SPEED_LOW;
	GpioLedConfig.PinOutputType = GPIO_OP_TYPE_PUSH_PULL;
	GpioLedConfig.PulUpPulDonw = GPIO_NO_PUPD;

	GpioAdcConfig.PinNumber = 1;
	GpioAdcConfig.PinMode = GPIO_MODE_ANALOG;
	GpioAdcConfig.PulUpPulDonw = GPIO_NO_PUPD;

	GPIO_ClockControl(GpioLed.pGPIOx, ENABLE);
	GPIO_ClockControl(GpioAdc.pGPIOx, ENABLE);

	GPIO_Init(&GpioAdc);

	/* Ініціалізація PE0..PE8 (9 світлодіодів) */
	for (uint8_t pin = 0; pin < 9U; pin++)
	{
		GpioLed.pGPIO_PinConfig->PinNumber = pin;
		GPIO_Init(&GpioLed);
	}

	/* Обов'язковий запуск та конфігурація ADC1 */
	ADC1_Init();
	SysTick_Init_1ms();

	uint8_t prev_level = 0U;

		while (1)
		{
			adc_raw = ADC1_Read();
			uint8_t level = (uint8_t)(((uint32_t)adc_raw * 10U) / 4096U);

			if (level > prev_level)
			{
				for (uint8_t i = prev_level; i < level; i++)
				{
					LedEnable(i);
				}
				prev_level = level;
			}
			else if (level < prev_level)
			{
				for (uint8_t i = level; i < prev_level; i++)
				{
					LedDisable(i);
				}
				prev_level = level;
			}

			if (level == 9U)
			{
				while (level == 9U)
				{
					for (uint8_t i = 0U; i <= 8U; i++)
					{
						LedToggle(i);
					}

					delay(200U);

					/* Оновлюємо значення АЦП, щоб можна було вийти з циклу */
					adc_raw = ADC1_Read();
					level = (uint8_t)(((uint32_t)adc_raw * 10U) / 4096U);
				}

				/* Відновлюємо всі 9 діодів у стан ON перед поверненням до шкали */
				for (uint8_t i = 0U; i <= 8U; i++)
				{
					LedEnable(i);
				}
				prev_level = 9U;
				}
		}
	return 0;
}


void EXTI0_IRQHandler(void)
{
//	LedToggle(&GpioLed);
	GPIO_IRQ_Handling(0);
}

void LedEnable(uint8_t pinNumber)
{
	GPIO_WriteToOutputPin(GpioLed.pGPIOx, pinNumber, ENABLE);
}

void LedDisable(uint8_t pinNumber)
{
	GPIO_WriteToOutputPin(GpioLed.pGPIOx, pinNumber, DISABLE);
}

void LedToggle(uint8_t pinNumber)
{
	GPIO_ToggleOutputPin(GpioLed.pGPIOx , pinNumber);
}
