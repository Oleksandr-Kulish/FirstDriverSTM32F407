/*
 * stm32f407xx_SPI_driver.c
 *
 *  Created on: Dec 7, 2026
 *      Author: oleks
 */

#include <stm32f407xx_spi_driver.h>

uint8_t SPI_GetFlagStatus(SPI_Reg* pSPIx , uint32_t FlagName)
{
	if(pSPIx->SR & FlagName)
	{
		return FLAG_SET;
	}

	return FLAG_RESET;
}

void SPI_ClockControl(SPI_Reg *pSPIx, uint8_t EnorDi)
{
	if(EnorDi == ENABLE)
	{
		if(pSPIX == SPI1) 			{ SPI1_CLK_EN(); }
		else if (pSPIX == SPI2) 	{ SPI2_CLK_EN(); }
		else if (pSPIX == SPI30) 	{ SPI3_CLK_EN(); }
	}
	else if (EnorDi == DISABLE)
	{
		if(pSPIX == SPI1) 			{ SPI1_CLK_DI(); }
		else if (pSPIX == SPI2) 	{ SPI2_CLK_DI(); }
		else if (pSPIX == SPI30) 	{ SPI3_CLK_DI(); }
	}
}

/*
 * Init and De-init
 */
void SPI_Init(SPI_Handle *pSPIHandle)
{
    if ((pSPIHandle == (void*)0) || (pSPIHandle->pSPIx == (void*)0) || (pSPIHandle->pSPI_Config == (void*)0))
    {
        return;
    }

    uint32_t temp_reg = 0U;
    SPI_Config *pConfig = pSPIHandle->pSPI_Config;

    /* 0. Вмикаємо тактування обраного модуля SPIx */
    SPI_ClockControl(pSPIHandle->pSPIx, ENABLE);

    /* 1. Режим пристрою: Master або Slave (біт MSTR) */
    temp_reg |= ((uint32_t)(pConfig->SPI_DeviceMode & 0x1U) << SPI_CR1_MSTR);

    /* 2. Конфігурація шини (Full-Duplex / Half-Duplex / Simplex RX-only) */
    if (pConfig->SPI_BusConfig == SPI_BUS_CONFIG_FD)
    {
        temp_reg &= ~(1U << SPI_CR1_BIDIMODE);
        temp_reg &= ~(1U << SPI_CR1_RXONLY);
    }
    else if (pConfig->SPI_BusConfig == SPI_BUS_CONFIG_HD)
    {
        temp_reg |=  (1U << SPI_CR1_BIDIMODE);
        temp_reg &= ~(1U << SPI_CR1_RXONLY);
    }
    else if (pConfig->SPI_BusConfig == SPI_BUS_CONFIG_SIMPLEX_RXONLY)
    {
        temp_reg &= ~(1U << SPI_CR1_BIDIMODE);
        temp_reg |=  (1U << SPI_CR1_RXONLY);
    }

    /* 3. Дільник тактової частоти SCK (біти BR[2:0]) */
    temp_reg |= ((uint32_t)(pConfig->SPI_SclkSpeed & 0x7U) << SPI_CR1_BR);

    /* 4. Розмір кадру даних: 8 або 16 біт (біт DFF) */
    temp_reg |= ((uint32_t)(pConfig->SPI_DFF & 0x1U) << SPI_CR1_DFF);

    /* 5. Полярність тактового сигналу (біт CPOL) */
    temp_reg |= ((uint32_t)(pConfig->SPI_CPOL & 0x1U) << SPI_CR1_CPOL);

    /* 6. Фаза тактового сигналу (біт CPHA) */
    temp_reg |= ((uint32_t)(pConfig->SPI_CPHA & 0x1U) << SPI_CR1_CPHA);

    /* 7. Програмне або апаратне керування NSS (біт SSM) */
    temp_reg |= ((uint32_t)(pConfig->SPI_SSM & 0x1U) << SPI_CR1_SSM);

    /* Записуємо сформовану конфігурацію в CR1 (біт SPE залишається 0 до виклику SPI_PeripheralControl) */
    pSPIHandle->pSPIx->CR1 = temp_reg;
}


void SPI_DeInit(SPI_Reg *pSPIx)
{
    if (pSPIx == (void*)0)
    {
        return;
    }

    /* 1. Апаратно скидаємо всі регістри обраного SPIx у стан за замовчуванням */
    if (pSPIx == SPI1)
    {
        SPI1_REG_RESET();
    }
    else if (pSPIx == SPI2)
    {
        SPI2_REG_RESET();
    }
    else if (pSPIx == SPI3)
    {
        SPI3_REG_RESET();
    }

    /* 2. Вимикаємо тактування периферії для економії енергії */
    SPI_ClockControl(pSPIx, DISABLE);
}

/*
 * Data Send and Receive (Blocking / Polling)
 */
void SPI_SendData(SPI_Reg *pSPIx, uint8_t *pTxBuffer, uint32_t Len)
{
	while(Len > 0)
	{
		while(SPI_GetFlagStatus(pSPIx, SPI_FLAG_TXE) == FLAG_ENABLE)
		{

		}
	}
}
//void SPI_ReceiveData(SPI_Reg *pSPIx, uint8_t *pRxBuffer, uint32_t Len);

/*
 * Other Peripheral Control APIs
 */
//void SPI_PeripheralControl(SPI_Reg *pSPIx, uint8_t EnorDi);
//void SPI_SSIConfig(SPI_Reg *pSPIx, uint8_t EnorDi);
//void SPI_SSOEConfig(SPI_Reg *pSPIx, uint8_t EnorDi);
//uint8_t SPI_GetFlagStatus(SPI_Reg *pSPIx, uint32_t FlagName);

/*
 * IRQ Configuration and ISR handling
 */
//void SPI_IRQInterruptConfig(uint8_t IRQNumber, uint8_t EnorDi);
//void SPI_IRQPriorityConfig(uint8_t IRQNumber, uint32_t IRQPriority);
//void SPI_IRQHandling(SPI_Handle *pHandle);
