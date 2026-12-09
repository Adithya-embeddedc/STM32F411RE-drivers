


//*************************************This is a MCU level Header File**************************


#ifndef INC_STM32F411XX_H_
#define INC_STM32F411XX_H_

#include<stdint.h>

//different memory's        base addresses
#define FLASH_BASE_ADDR          (0x08000000U)
#define SRAM1_BASE_ADDR          (0x20000000U)
#define FLASH                    (FLASH_BASE_ADDR)
#define SRAM                     (SRAM1_BASE_ADDR)
#define ROM_BASE_ADDR            (0x1FFF0000U)


//peripheral buses base address AHBX and APBX
#define PH_BASE_ADDR             (0x40000000U)
#define AHB1_BASE_ADDR           (0x40020000U)
#define AHB2_BASE_ADDR           (0x50000000U)
#define APB1_BASE_ADDR           (PH_BASE_ADDR)
#define APB2_BASE_ADDR           (0x40010000U)


//different peripherals base addresses on AHB1 bus
#define GPIOA_BASE_ADDR          (AHB1_BASE_ADDR + 0x0000) //base address of gpioA peripheral and it's registers
#define GPIOB_BASE_ADDR          (AHB1_BASE_ADDR + 0x0400) //offset of 4 bytes
#define GPIOC_BASE_ADDR          (AHB1_BASE_ADDR + 0x0800) //offset of 4 bytes
#define GPIOD_BASE_ADDR          (AHB1_BASE_ADDR + 0x0C00) //offset of 4 bytes
#define GPIOE_BASE_ADDR          (AHB1_BASE_ADDR + 0x1000) //offset of 4 bytes
#define GPIOH_BASE_ADDR          (AHB1_BASE_ADDR + 0x1C00) //offset of 4 bytes
#define RCC_BASE_ADDR            (AHB1_BASE_ADDR + 0x3800)

//different peripherals base addresses on APB1 bus
#define SPI2_I2S2_BASE_ADDR      (PH_BASE_ADDR +0x3800)
#define SPI3_I2S3_BASE_ADDR      (PH_BASE_ADDR +0x3C00) //peripheral base address is same as apb1 bus base address
#define USART2_BASE_ADDR         (PH_BASE_ADDR +0x4400)
#define I2C1_BASE_ADDR           (PH_BASE_ADDR +0x5400)
#define I2C2_BASE_ADDR           (PH_BASE_ADDR +0x5800)
#define I2C3_BASE_ADDR           (PH_BASE_ADDR +0x5C00)

//different peripherals base addresses on APB2 bus
#define USART1_BASE_ADDR         (APB2_BASE_ADDR + 0x1000)
#define USART6_BASE_ADDR         (APB2_BASE_ADDR + 0x1400)
#define SPI1_I2S1_BASE_ADDR      (APB2_BASE_ADDR + 0x3000)
#define SPI4_I2S4_BASE_ADDR      (APB2_BASE_ADDR + 0x3400)
#define SYSCFG_BASE_ADDR         (APB2_BASE_ADDR + 0x3800)
#define EXTI_BASE_ADDR           (APB2_BASE_ADDR + 0x3C00)
#define SPI5_I2S5_BASE_ADDR      (APB2_BASE_ADDR + 0x5000)


//some generic macros
#define ENABLE             1
#define DISABLE            0
#define SET                ENABLE
#define RESET              DISABLE
#define GPIO_PIN_SET       SET
#define GPIO_PIN_RESET     RESET


/**********************************peripheral register definiton**********************************/


typedef struct

{

	volatile uint32_t MODER;       //PORT MODE CONFIGURATION                            (MOVES DOWN WITH OFFSET OF 4B FROM 0X00
	volatile uint32_t OTYPER;      //OUTPUT TYPE (PUSH-PULL/OPEN DRAIN)                 0X04
	volatile uint32_t OSPEEDR;     //OUTPUT SPEED REGISTER                              0X08
	volatile uint32_t PUPDR;       //INTERNAL PULLUP-DOWN REGISTER                      0X0C
	volatile uint32_t IDR;         //INPUT DATA REG (READ)                              0X10
	volatile uint32_t ODR;         //OUTPUT DATA REG (WRITE)                            0X14
	volatile uint32_t BSRR;        //BIT SET OR RESET REG                               0X18
	volatile uint32_t LCKR;        //GPIO PORT LOCK CONFIG REG                          0X1C
	volatile uint32_t AFR[2];      // AFR[0]: ALTERNATE FUNCTIONING LOW REG  AFR[1]: ALTERNATE FUNCTIONING HIGH REG  0X20-0X24

}GPIO_RegDef_t;


/*********************************** RCC register defintion****************************************/

typedef struct

{
	//moves down with offset of 4 bytes fromm (0x00-0x8C)

	volatile uint32_t RCC_CR;              //RCC clock control register
	volatile uint32_t RCC_PLLCFGR;         //RCC PLL configuration register
	volatile uint32_t RCC_CFGR;            //RCC clock configuration register
	volatile uint32_t RCC_CIR;             //RCC clock interrupt register
	volatile uint32_t RCC_AHB1RSTR;        //RCC AHB1 peripheral reset register
	volatile uint32_t RCC_AHB2RSTR;        //RCC AHB2 peripheral reset register
	volatile uint32_t Reserved0[2];        // two reserved 4 bytes of memory
	volatile uint32_t RCC_APB1RSTR;        //RCC APB1 peripheral reset register
	volatile uint32_t RCC_APB2RSTR;        //RCC APB2 peripheral reset register
	volatile uint32_t Reserved1[2];        // two reserved 4 bytes of memory
	volatile uint32_t RCC_AHB1ENR;         //RCC AHB1 peripheral clock enable register
	volatile uint32_t RCC_AHB2ENR;         //RCC AHB2 peripheral clock enable register
	volatile uint32_t Reserved2[2];        // two reserved 4 bytes of memory
	volatile uint32_t RCC_APB1ENR;         //RCC APB1 peripheral clock enable register
	volatile uint32_t RCC_APB2ENR;         //RCC APB2 peripheral clock enable register
	volatile uint32_t Reserved3[2];        // two reserved 4 bytes of memory
	volatile uint32_t RCC_AHB1LPENR;       //RCC AHB1 peripheral clock enable in low power mode register
	volatile uint32_t RCC_AHB2LPENR;       //RCC AHB2 peripheral clock enable in low power mode register
	volatile uint32_t Reserved4[2];        // two reserved 4 bytes of memory
	volatile uint32_t RCC_APB1LPENR;       //RCC APB1 peripheral clock enable in low power mode register
	volatile uint32_t RCC_APB2LPENR;       //RCC APB2 peripheral clock enable in low power mode register
	volatile uint32_t Reserved5[2];        // two reserved 4 bytes of memory
	volatile uint32_t RCC_BDCR;            //RCC Backup domain control register
	volatile uint32_t RCC_CSR;             //RCC clock control & status register
	volatile uint32_t Reserved6[2];        // two reserved 4 bytes of memory
	volatile uint32_t RCC_SSCGR;           //RCC spread spectrum clock generation register
	volatile uint32_t RCC_PLLI2SCFGR;      //RCC PLLI2S configuration register
	volatile uint32_t Reserved7;           // one reserved 4 bytes of memory
	volatile uint32_t RCC_DCKCFGR;         //RCC Dedicated Clocks Configuration Register
}RCC_RegDef_t;


//peripheral registers typecasted by our structure (GPIO_RegDef_t) type

#define GPIOA  ((GPIO_RegDef_t*)GPIOA_BASE_ADDR)
#define GPIOB  ((GPIO_RegDef_t*)GPIOB_BASE_ADDR)
#define GPIOC  ((GPIO_RegDef_t*)GPIOC_BASE_ADDR)
#define GPIOD  ((GPIO_RegDef_t*)GPIOD_BASE_ADDR)
#define GPIOE  ((GPIO_RegDef_t*)GPIOE_BASE_ADDR)
#define GPIOH  ((GPIO_RegDef_t*)GPIOH_BASE_ADDR)


//peripheral registers typecasted by our structure (RCC_RegDef_t) type

#define RCC    ((RCC_RegDef_t*)RCC_BASE_ADDR)



/**************************************RCC CLOCK ENABLE REG*****************************************/


//clock enable macros for gpiox peripherals

#define GPIOA_PCLK_EN    (RCC->RCC_AHB1ENR|=(1<<0))
#define GPIOB_PCLK_EN    (RCC->RCC_AHB1ENR|=(1<<1))
#define GPIOC_PCLK_EN    (RCC->RCC_AHB1ENR|=(1<<2))
#define GPIOD_PCLK_EN    (RCC->RCC_AHB1ENR|=(1<<3))
#define GPIOE_PCLK_EN    (RCC->RCC_AHB1ENR|=(1<<4))
#define GPIOH_PCLK_EN    (RCC->RCC_AHB1ENR|=(1<<7))

//clock enable for i2c peripherals

#define I2C1_PCLK_EN     (RCC->RCC_APB1ENR|=(1<<21))
#define I2C2_PCLK_EN     (RCC->RCC_APB1ENR|=(1<<22))
#define I2C3_PCLK_EN     (RCC->RCC_APB1ENR|=(1<<23))

//CLOCK ENABLE 	USARTS peripherals

#define USART1_PCLK_EN   (RCC->RCC_APB2ENR|=(1<<4))
#define USART2_PCLK_EN   (RCC->RCC_APB1ENR|=(1<<17))
#define USART6_PCLK_EN   (RCC->RCC_APB2ENR|=(1<<5))

//clock enable for spi peripherals

//UNDER APB2
#define SPI1_PCLK_EN     (RCC->RCC_APB2ENR|=(1<<12))
#define SPI4_PCLK_EN     (RCC->RCC_APB2ENR|=(1<<13))
#define SPI5_PCLK_EN     (RCC->RCC_APB2ENR|=(1<<20))

//UNDER APB1
#define SPI2_PCLK_EN     (RCC->RCC_APB1ENR|=(1<<14))
#define SPI3_PCLK_EN     (RCC->RCC_APB1ENR|=(1<<15))


//CLOCK enable for SYSCFG
#define SYSCFG_PCLK_EN   (RCC->RCC_APB2ENR|=(1<<14))


/**************************************RCC CLOCK DISABLE REG*****************************************/


//clock DISABLE macros for gpiox peripherals

#define GPIOA_PCLK_DI    (RCC->RCC_AHB1ENR &= ~(1<<0))
#define GPIOB_PCLK_DI    (RCC->RCC_AHB1ENR &= ~(1<<1))
#define GPIOC_PCLK_DI    (RCC->RCC_AHB1ENR &= ~(1<<2))
#define GPIOD_PCLK_DI    (RCC->RCC_AHB1ENR &= ~(1<<3))
#define GPIOE_PCLK_DI    (RCC->RCC_AHB1ENR &= ~(1<<4))
#define GPIOH_PCLK_DI    (RCC->RCC_AHB1ENR &= ~(1<<7))

//clock DISABLE macros for i2c peripherals

#define I2C1_PCLK_DI     (RCC->RCC_APB1ENR &= ~(1<<21))
#define I2C2_PCLK_DI     (RCC->RCC_APB1ENR &= ~(1<<22))
#define I2C3_PCLK_DI     (RCC->RCC_APB1ENR &= ~(1<<23))

//CLOCK DISABLE	macros USARTS peripherals

#define USART1_PCLK_DI   (RCC->RCC_APB2ENR &= ~(1<<4))
#define USART2_PCLK_DI   (RCC->RCC_APB1ENR &= ~(1<<17))
#define USART6_PCLK_DI   (RCC->RCC_APB2ENR &= ~(1<<5))

//clock DISABLE macros for spi peripherals

//UNDER APB2
#define SPI1_PCLK_DI     (RCC->RCC_APB2ENR &= ~(1<<12))
#define SPI4_PCLK_DI     (RCC->RCC_APB2ENR &= ~(1<<13))
#define SPI5_PCLK_DI     (RCC->RCC_APB2ENR &= ~(1<<20))

//UNDER APB1
#define SPI2_PCLK_DI     (RCC->RCC_APB1ENR &= ~(1<<14))
#define SPI3_PCLK_DI     (RCC->RCC_APB1ENR &= ~(1<<15))


//CLOCK DISABLE macro for SYSCFG
#define SYSCFG_PCLK_DI   (RCC->RCC_APB2ENR &= ~(1<<14))


/******************************GPIO port RESET macros***************************************************/

#define GPIOA_REG_RESET     do{ (RCC->RCC_APB1RSTR |=(1<<0)); (RCC->RCC_APB1RSTR &= ~(1<<0)); }while(0)
#define GPIOB_REG_RESET     do{ (RCC->RCC_APB1RSTR |=(1<<1)); (RCC->RCC_APB1RSTR &= ~(1<<1)); }while(0)
#define GPIOC_REG_RESET     do{ (RCC->RCC_APB1RSTR |=(1<<2)); (RCC->RCC_APB1RSTR &= ~(1<<2)); }while(0)
#define GPIOD_REG_RESET     do{ (RCC->RCC_APB1RSTR |=(1<<3)); (RCC->RCC_APB1RSTR &= ~(1<<3)); }while(0)
#define GPIOE_REG_RESET     do{ (RCC->RCC_APB1RSTR |=(1<<4)); (RCC->RCC_APB1RSTR &= ~(1<<4)); }while(0)
#define GPIOH_REG_RESET     do{ (RCC->RCC_APB1RSTR |=(1<<7)); (RCC->RCC_APB1RSTR &= ~(1<<7)); }while(0)


#include "stm32f411xx_gpio_drivers.h"


#endif /* INC_STM32F411XX_H_ */
