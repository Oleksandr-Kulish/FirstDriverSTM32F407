/*
 * stm32f407xx_SPI_driver.c
 *
 *  Created on: Dec 7, 2026
 *      Author: oleks
 */

#include <stm32f407xx_spi_driver.h>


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
void SPI_Init(SPI_Handle *pSPIHandle);


void SPI_DeInit(SPI_Reg *pSPIx);

/*
 * Data Send and Receive (Blocking / Polling)
 */
//void SPI_SendData(SPI_Reg *pSPIx, uint8_t *pTxBuffer, uint32_t Len);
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
