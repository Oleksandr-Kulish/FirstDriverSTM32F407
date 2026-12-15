/*
 * stm32f407xx_spi_driver.h
 *
 *  Created on: Dec 7, 2026
 *      Author: oleks
 */
#include <stm32f407xx.h>

#ifndef INC_STM32F407XX_SPI_DRIVER_H_
#define INC_STM32F407XX_SPI_DRIVER_H_

#include <stm32f407xx.h>

/*
 * Configuration structure for SPIx peripheral
 */
typedef struct
{
    uint8_t SPI_DeviceMode;     /* @SPI_DeviceMode */
    uint8_t SPI_BusConfig;      /* @SPI_BusConfig */
    uint8_t SPI_SclkSpeed;      /* @SPI_SclkSpeed */
    uint8_t SPI_DFF;            /* @SPI_DFF */
    uint8_t SPI_CPOL;           /* @SPI_CPOL */
    uint8_t SPI_CPHA;           /* @SPI_CPHA */
    uint8_t SPI_SSM;            /* @SPI_SSM */
} SPI_Config;

/*
 * Handle structure for SPIx peripheral
 */
typedef struct
{
    SPI_Reg     *pSPIx;         /* Базова адреса периферії SPIx (SPI1, SPI2 або SPI3) */
    SPI_Config  *pSPI_Config;   /* Вказівник на структуру конфігурації SPI */
} SPI_Handle;

/*
 * @SPI_DeviceMode
 */
#define SPI_DEVICE_MODE_SLAVE           0U
#define SPI_DEVICE_MODE_MASTER          1U

/*
 * @SPI_BusConfig
 */
#define SPI_BUS_CONFIG_FD               1U
#define SPI_BUS_CONFIG_HD               2U
#define SPI_BUS_CONFIG_SIMPLEX_RXONLY   3U
#define SPI_BUS_CONFIG_SIMPLEX_TXONLY	4U

/*
 * @SPI_SclkSpeed
 */
#define SPI_SCLK_SPEED_DIV2             0U
#define SPI_SCLK_SPEED_DIV4             1U
#define SPI_SCLK_SPEED_DIV8             2U
#define SPI_SCLK_SPEED_DIV16            3U
#define SPI_SCLK_SPEED_DIV32            4U
#define SPI_SCLK_SPEED_DIV64            5U
#define SPI_SCLK_SPEED_DIV128           6U
#define SPI_SCLK_SPEED_DIV256           7U

/*
 * @SPI_DFF
 */
#define SPI_DFF_8BITS                   0U
#define SPI_DFF_16BITS                  1U

/*
 * @SPI_CPOL
 */
#define SPI_CPOL_LOW                    0U
#define SPI_CPOL_HIGH                   1U

/*
 * @SPI_CPHA
 */
#define SPI_CPHA_LOW                    0U
#define SPI_CPHA_HIGH                   1U

/*
 * @SPI_SSM
 */
#define SPI_SSM_DI                      0U
#define SPI_SSM_EN                      1U

/*
 * SPI related status flags definitions
 */
#define SPI_FLAG_RXNE                   (1U << SPI_SR_RXNE)
#define SPI_FLAG_TXE                    (1U << SPI_SR_TXE)
#define SPI_FLAG_BUSY                   (1U << SPI_SR_BSY)

/******************************************************************************************
 *                              APIs supported by this driver
 ******************************************************************************************/

/*
 * Peripheral Clock setup
 */
void SPI_ClockControl(SPI_Reg *pSPIx, uint8_t EnorDi);

/*
 * Init and De-init
 */
void SPI_Init(SPI_Handle *pSPIHandle);
void SPI_DeInit(SPI_Reg *pSPIx);

/*
 * Data Send and Receive (Blocking / Polling)
 */
void SPI_SendData(SPI_Reg *pSPIx, uint8_t *pTxBuffer, uint32_t Len);
void SPI_ReceiveData(SPI_Reg *pSPIx, uint8_t *pRxBuffer, uint32_t Len);

/*
 * Other Peripheral Control APIs
 */
void SPI_PeripheralControl(SPI_Reg *pSPIx, uint8_t EnorDi);
void SPI_SSIConfig(SPI_Reg *pSPIx, uint8_t EnorDi);
void SPI_SSOEConfig(SPI_Reg *pSPIx, uint8_t EnorDi);
uint8_t SPI_GetFlagStatus(SPI_Reg *pSPIx, uint32_t FlagName);

/*
 * IRQ Configuration and ISR handling
 */
void SPI_IRQInterruptConfig(uint8_t IRQNumber, uint8_t EnorDi);
void SPI_IRQPriorityConfig(uint8_t IRQNumber, uint32_t IRQPriority);
void SPI_IRQHandling(SPI_Handle *pHandle);

#endif /* INC_STM32F407XX_SPI_DRIVER_H_ */
