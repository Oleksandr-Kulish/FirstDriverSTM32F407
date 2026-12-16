/*
 * stm32f407xx.h
 *
 *  Created on: Nov 17, 2026
 *      Author: oleks
 */

#include <stdint.h>
#include <stm32f407xx_gpio_driver.h>
#include <stm32f407xx_systick_driver.h>
#include <stm32f407xx_ADC_driver.h>
#include <stm32f407xx_spi_driver.h>

#ifndef INC_STM32F407XX_H_
#define INC_STM32F407XX_H_

#define FLASH_BASEADDR 		0x08000000UL ///< Base address of FLASH main memory
#define SRAM1_BASEADDR 		0x20000000UL
#define SRAM2_BASEADDR		0x2001C000UL
#define SRAM 				SRAM1_BASEADDR ///< SRAM1 base address
#define ROM 				0x1FFF0000UL // Base address of system FLASH memory . Read-only

#define AHB1_BASEADDR		0x40020000UL
#define AHB2_BASEADDR		0x50000000UL
#define APB1_BASEADDR 		0x40000000UL
#define APB2_BASEADDR		0x40010000UL

#define GPIOA_BASEADDR      (AHB1_BASEADDR + 0x0000UL) // 0x40020000UL
#define GPIOB_BASEADDR      (AHB1_BASEADDR + 0x0400UL) // 0x40020400UL
#define GPIOC_BASEADDR      (AHB1_BASEADDR + 0x0800UL) // 0x40020800UL
#define GPIOD_BASEADDR      (AHB1_BASEADDR + 0x0C00UL) // 0x40020C00UL
#define GPIOE_BASEADDR      (AHB1_BASEADDR + 0x1000UL) // 0x40021000UL
#define GPIOF_BASEADDR      (AHB1_BASEADDR + 0x1400UL) // 0x40021400UL
#define GPIOG_BASEADDR      (AHB1_BASEADDR + 0x1800UL) // 0x40021800UL
#define GPIOH_BASEADDR      (AHB1_BASEADDR + 0x1C00UL) // 0x40021C00UL
#define GPIOI_BASEADDR      (AHB1_BASEADDR + 0x2000UL) // 0x40022000UL

/* Периферія на шині APB1 */
#define SPI2_BASEADDR       (APB1_BASEADDR + 0x3800UL) // 0x40003800UL
#define SPI3_BASEADDR       (APB1_BASEADDR + 0x3C00UL) // 0x40003C00UL
#define USART2_BASEADDR     (APB1_BASEADDR + 0x4400UL) // 0x40004400UL
#define USART3_BASEADDR     (APB1_BASEADDR + 0x4800UL) // 0x40004800UL
#define UART4_BASEADDR      (APB1_BASEADDR + 0x4C00UL) // 0x40004C00UL
#define UART5_BASEADDR      (APB1_BASEADDR + 0x5000UL) // 0x40005000UL
#define I2C1_BASEADDR       (APB1_BASEADDR + 0x5400UL) // 0x40005400UL
#define I2C2_BASEADDR       (APB1_BASEADDR + 0x5800UL) // 0x40005800UL
#define I2C3_BASEADDR       (APB1_BASEADDR + 0x5C00UL) // 0x40005C00UL

/* Периферія на шині APB2 */
#define USART1_BASEADDR     (APB2_BASEADDR + 0x1000UL) // 0x40011000UL
#define USART6_BASEADDR     (APB2_BASEADDR + 0x1400UL) // 0x40011400UL
#define SPI1_BASEADDR       (APB2_BASEADDR + 0x3000UL) // 0x40013000UL
#define SYSCFG_BASEADDR     (APB2_BASEADDR + 0x3800UL) // 0x40013800UL
#define EXTI_BASEADDR       (APB2_BASEADDR + 0x3C00UL) // 0x40013C00UL
#define RCC_BASEADDR    	(AHB1_BASEADDR + 0x3800UL)

#define NVIC_ISER0 			0xE000E100U
#define NVIC_ISER1 			0xE000E104U
#define NVIC_ISER2 			0xE000E108U

#define NVIC_ICER0 			0xE000E180U
#define NVIC_ICER1 			0xE000E184U
#define NVIC_ICER2 			0xE000E188U

#define NVIC_IPR_BASEADDR 	0xE000E400U // interrupt priority register base address

#define NO_PR_BITS_IMPLEMENTED 4U

typedef struct
{
	volatile uint32_t MODER; // port mode register
	volatile uint32_t OTYPER; // port output type register
	volatile uint32_t OSPEEDR; //port output speed register
	volatile uint32_t PUPDR; // port pull-up/pull-down register
	volatile uint32_t IDR; // port input data register
	volatile uint32_t ODR; //port output data register
	volatile uint32_t BSRR; // port bit set/reset register
	volatile uint32_t LCKR; //  port configuration lock register
	volatile uint32_t AFRL; // alternate function low register
	volatile uint32_t AFRH; //  alternate function high register

}GPIO_Reg;

typedef struct
{
    volatile uint32_t CR;            ///< RCC clock control register,                                  Address offset: 0x00
    volatile uint32_t PLLCFGR;       ///< RCC PLL configuration register,                              Address offset: 0x04
    volatile uint32_t CFGR;          ///< RCC clock configuration register,                            Address offset: 0x08
    volatile uint32_t CIR;           ///< RCC clock interrupt register,                                Address offset: 0x0C
    volatile uint32_t AHB1RSTR;      ///< RCC AHB1 peripheral reset register,                          Address offset: 0x10
    volatile uint32_t AHB2RSTR;      ///< RCC AHB2 peripheral reset register,                          Address offset: 0x14
    volatile uint32_t AHB3RSTR;      ///< RCC AHB3 peripheral reset register,                          Address offset: 0x18
    uint32_t          RESERVED0;     ///< Reserved,                                                    Address offset: 0x1C
    volatile uint32_t APB1RSTR;      ///< RCC APB1 peripheral reset register,                          Address offset: 0x20
    volatile uint32_t APB2RSTR;      ///< RCC APB2 peripheral reset register,                          Address offset: 0x24
    uint32_t          RESERVED1[2];  ///< Reserved,                                                    Address offset: 0x28-0x2C
    volatile uint32_t AHB1ENR;       ///< RCC AHB1 peripheral clock enable register,                   Address offset: 0x30
    volatile uint32_t AHB2ENR;       ///< RCC AHB2 peripheral clock enable register,                   Address offset: 0x34
    volatile uint32_t AHB3ENR;       ///< RCC AHB3 peripheral clock enable register,                   Address offset: 0x38
    uint32_t          RESERVED2;     ///< Reserved,                                                    Address offset: 0x3C
    volatile uint32_t APB1ENR;       ///< RCC APB1 peripheral clock enable register,                   Address offset: 0x40
    volatile uint32_t APB2ENR;       ///< RCC APB2 peripheral clock enable register,                   Address offset: 0x44
    uint32_t          RESERVED3[2];  ///< Reserved,                                                    Address offset: 0x48-0x4C
    volatile uint32_t AHB1LPENR;     ///< RCC AHB1 peripheral clock enable in low power mode register, Address offset: 0x50
    volatile uint32_t AHB2LPENR;     ///< RCC AHB2 peripheral clock enable in low power mode register, Address offset: 0x54
    volatile uint32_t AHB3LPENR;     ///< RCC AHB3 peripheral clock enable in low power mode register, Address offset: 0x58
    uint32_t          RESERVED4;     ///< Reserved,                                                    Address offset: 0x5C
    volatile uint32_t APB1LPENR;     ///< RCC APB1 peripheral clock enable in low power mode register, Address offset: 0x60
    volatile uint32_t APB2LPENR;     ///< RCC APB2 peripheral clock enable in low power mode register, Address offset: 0x64
    uint32_t          RESERVED5[2];  ///< Reserved,                                                    Address offset: 0x68-0x6C
    volatile uint32_t BDCR;          ///< RCC Backup domain control register,                          Address offset: 0x70
    volatile uint32_t CSR;           ///< RCC clock control & status register,                         Address offset: 0x74
    uint32_t          RESERVED6[2];  ///< Reserved,                                                    Address offset: 0x78-0x7C
    volatile uint32_t SSCGR;         ///< RCC spread spectrum clock generation register,               Address offset: 0x80
    volatile uint32_t PLLI2SCFGR;    ///< RCC PLLI2S configuration register,                           Address offset: 0x84
} RCC_Reg;


typedef struct
{
    volatile uint32_t IMR;    /* Interrupt mask register,            offset: 0x00 */
    volatile uint32_t EMR;    /* Event mask register,                offset: 0x04 */
    volatile uint32_t RTSR;   /* Rising trigger selection register,  offset: 0x08 */
    volatile uint32_t FTSR;   /* Falling trigger selection register, offset: 0x0C */
    volatile uint32_t SWIER;  /* Software interrupt event register,  offset: 0x10 */
    volatile uint32_t PR;     /* Pending register,                   offset: 0x14 */
} EXTI_Reg;

typedef struct
{
    volatile uint32_t MEMRMP;       /* Memory remap register,                        offset: 0x00 */
    volatile uint32_t PMC;          /* Peripheral mode configuration register,       offset: 0x04 */
    volatile uint32_t EXTICR[4];    /* External interrupt configuration registers 1-4, offset: 0x08 - 0x14 */
    uint32_t          RESERVED[2];  /* Reserved,                                     offset: 0x18 - 0x1C */
    volatile uint32_t CMPCR;        /* Compensation cell control register,           offset: 0x20 */
} SYSCFG_Reg;

#define GPIOA				((GPIO_Reg*)GPIOA_BASEADDR)
#define GPIOB				((GPIO_Reg*)GPIOB_BASEADDR)
#define GPIOC				((GPIO_Reg*)GPIOC_BASEADDR)
#define GPIOD				((GPIO_Reg*)GPIOD_BASEADDR)
#define GPIOE				((GPIO_Reg*)GPIOE_BASEADDR)
#define GPIOF				((GPIO_Reg*)GPIOF_BASEADDR)
#define GPIOG				((GPIO_Reg*)GPIOG_BASEADDR)
#define GPIOH				((GPIO_Reg*)GPIOH_BASEADDR)
#define GPIOI				((GPIO_Reg*)GPIOI_BASEADDR)

#define RCC 				((RCC_Reg*)RCC_BASEADDR)
#define EXTI 				((EXTI_Reg*)EXTI_BASEADDR)
#define SYSCFG      		((SYSCFG_Reg*) SYSCFG_BASEADDR)

#define GPIOA_CLK_EN()      (RCC->AHB1ENR |= (1 << 0))
#define GPIOB_CLK_EN()      (RCC->AHB1ENR |= (1 << 1))
#define GPIOC_CLK_EN()      (RCC->AHB1ENR |= (1 << 2))
#define GPIOD_CLK_EN()      (RCC->AHB1ENR |= (1 << 3))
#define GPIOE_CLK_EN()      (RCC->AHB1ENR |= (1 << 4))

#define GPIOA_CLK_DI()      (RCC->AHB1ENR &= ~(1 << 0))
#define GPIOB_CLK_DI()      (RCC->AHB1ENR &= ~(1 << 1))
#define GPIOC_CLK_DI()      (RCC->AHB1ENR &= ~(1 << 2))
#define GPIOD_CLK_DI()      (RCC->AHB1ENR &= ~(1 << 3))
#define GPIOE_CLK_DI()      (RCC->AHB1ENR &= ~(1 << 4))

#define GPIOA_REG_RESET()   do { (RCC->AHB1RSTR |= (1U << 0)); (RCC->AHB1RSTR &= ~(1U << 0)); } while(0)
#define GPIOB_REG_RESET()   do { (RCC->AHB1RSTR |= (1U << 1)); (RCC->AHB1RSTR &= ~(1U << 1)); } while(0)
#define GPIOC_REG_RESET()   do { (RCC->AHB1RSTR |= (1U << 2)); (RCC->AHB1RSTR &= ~(1U << 2)); } while(0)
#define GPIOD_REG_RESET()   do { (RCC->AHB1RSTR |= (1U << 3)); (RCC->AHB1RSTR &= ~(1U << 3)); } while(0)
#define GPIOE_REG_RESET()   do { (RCC->AHB1RSTR |= (1U << 4)); (RCC->AHB1RSTR &= ~(1U << 4)); } while(0)

#define GPIO_PORT_TO_NUMBER(address) ( ((address) == GPIOA) ? 0U : \
                                       ((address) == GPIOB) ? 1U : \
                                       ((address) == GPIOC) ? 2U : \
                                       ((address) == GPIOD) ? 3U : \
                                       ((address) == GPIOE) ? 4U : \
                                       ((address) == GPIOF) ? 5U : \
                                       ((address) == GPIOG) ? 6U : \
                                       ((address) == GPIOH) ? 7U : \
                                       ((address) == GPIOI) ? 8U : 0U )

#define SYSCFG_CLK_EN()		(RCC->APB2ENR |= (1 << 14))

#define ENABLE 				1
#define DISABLE 			0
#define SET 				ENABLE
#define RESET 				DISABLE
#define GPIO_PIN_SET 		1
#define GPIO_PIN_RESET  	0
#define FLAG_SET			1
#define FLAG_RESET			0

#define IRQ_EXTI0           6U
#define IRQ_EXTI1           7U
#define IRQ_EXTI2           8U
#define IRQ_EXTI3           9U
#define IRQ_EXTI4           10U
#define IRQ_EXTI9_5         23U
#define IRQ_EXTI15_10       40U

#define SPI1_BASE_ADDR          0x40013000UL    /* APB2 */
#define SPI2_BASE_ADDR          0x40003800UL    /* APB1 */
#define SPI3_BASE_ADDR          0x40003C00UL    /* APB1 */

/*
 * Peripheral register definition structure for SPI (RM0090, section 28)
 */
typedef struct
{
    volatile uint32_t CR1;          /* SPI control register 1,              offset: 0x00 */
    volatile uint32_t CR2;          /* SPI control register 2,              offset: 0x04 */
    volatile uint32_t SR;           /* SPI status register,                 offset: 0x08 */
    volatile uint32_t DR;           /* SPI data register,                   offset: 0x0C */
    volatile uint32_t CRCPR;        /* SPI CRC polynomial register,         offset: 0x10 */
    volatile uint32_t RXCRCR;       /* SPI RX CRC register,                 offset: 0x14 */
    volatile uint32_t TXCRCR;       /* SPI TX CRC register,                 offset: 0x18 */
    volatile uint32_t I2SCFGR;      /* SPI_I2S configuration register,      offset: 0x1C */
    volatile uint32_t I2SPR;        /* SPI_I2S prescaler register,          offset: 0x20 */
} SPI_Reg;

/*
 * Peripheral definitions (Peripheral base addresses typecasted to SPI_Reg*)
 */
#define SPI1                    ((SPI_Reg*) SPI1_BASE_ADDR)
#define SPI2                    ((SPI_Reg*) SPI2_BASE_ADDR)
#define SPI3                    ((SPI_Reg*) SPI3_BASE_ADDR)

/*
 * Clock Enable Macros for SPIx peripherals
 */
#define SPI1_CLK_EN()           (RCC->APB2ENR |= (1U << 12U))
#define SPI2_CLK_EN()           (RCC->APB1ENR |= (1U << 14U))
#define SPI3_CLK_EN()           (RCC->APB1ENR |= (1U << 15U))

/*
 * Clock Disable Macros for SPIx peripherals
 */
#define SPI1_CLK_DI()           (RCC->APB2ENR &= ~(1U << 12U))
#define SPI2_CLK_DI()           (RCC->APB1ENR &= ~(1U << 14U))
#define SPI3_CLK_DI()           (RCC->APB1ENR &= ~(1U << 15U))

/*
 * Macros to reset SPIx peripherals
 */
#define SPI1_REG_RESET()        do { (RCC->APB2RSTR |= (1U << 12U)); (RCC->APB2RSTR &= ~(1U << 12U)); } while(0)
#define SPI2_REG_RESET()        do { (RCC->APB1RSTR |= (1U << 14U)); (RCC->APB1RSTR &= ~(1U << 14U)); } while(0)
#define SPI3_REG_RESET()        do { (RCC->APB1RSTR |= (1U << 15U)); (RCC->APB1RSTR &= ~(1U << 15U)); } while(0)

/*
 * Bit position definitions of SPI_CR1 register
 */
#define SPI_CR1_CPHA            0U
#define SPI_CR1_CPOL            1U
#define SPI_CR1_MSTR            2U
#define SPI_CR1_BR              3U
#define SPI_CR1_SPE             6U
#define SPI_CR1_LSBFIRST        7U
#define SPI_CR1_SSI             8U
#define SPI_CR1_SSM             9U
#define SPI_CR1_RXONLY          10U
#define SPI_CR1_DFF             11U
#define SPI_CR1_CRCNEXT         12U
#define SPI_CR1_CRCEN           13U
#define SPI_CR1_BIDIOE          14U
#define SPI_CR1_BIDIMODE        15U

/*
 * Bit position definitions of SPI_CR2 register
 */
#define SPI_CR2_RXDMAEN         0U
#define SPI_CR2_TXDMAEN         1U
#define SPI_CR2_SSOE            2U
#define SPI_CR2_FRF             4U
#define SPI_CR2_ERRIE           5U
#define SPI_CR2_RXNEIE          6U
#define SPI_CR2_TXEIE           7U

/*
 * Bit position definitions of SPI_SR register
 */
#define SPI_SR_RXNE             0U
#define SPI_SR_TXE              1U
#define SPI_SR_CHSIDE           2U
#define SPI_SR_UDR              3U
#define SPI_SR_CRCERR           4U
#define SPI_SR_MODF             5U
#define SPI_SR_OVR              6U
#define SPI_SR_BSY              7U
#define SPI_SR_FRE              8U
#endif /* INC_STM32F407XX_H_ */
