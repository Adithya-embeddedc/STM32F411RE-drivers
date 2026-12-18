


//*************************************This is a MCU level Header File**************************


#ifndef INC_STM32F411XX_H_
#define INC_STM32F411XX_H_

#include<stdint.h>

/***********************************Processor specific Macros****************************************/

/*
 * Base addresses of ISER(Interrupt set-Enable Registers)
 */
#define NVIC_ISER0      ( (volatile uint32_t*)0xE000E100)
#define NVIC_ISER1      ( (volatile uint32_t*)0xE000E104)
#define NVIC_ISER2      ( (volatile uint32_t*)0xE000E108)
#define NVIC_ISER3      ( (volatile uint32_t*)0xE000E10C)
#define NVIC_ISER4      ( (volatile uint32_t*)0xE000E110)
#define NVIC_ISER5      ( (volatile uint32_t*)0xE000E114)
#define NVIC_ISER6      ( (volatile uint32_t*)0xE000E118)
#define NVIC_ISER7      ( (volatile uint32_t*)0xE000E11C)


/*
 * Base addresses of ICER(Interrupt clear-Enable Registers)
 */
#define NVIC_ICER0      ( (volatile uint32_t*)0XE000E180)
#define NVIC_ICER1      ( (volatile uint32_t*)0XE000E184)
#define NVIC_ICER2      ( (volatile uint32_t*)0XE000E188)
#define NVIC_ICER3      ( (volatile uint32_t*)0XE000E18C)
#define NVIC_ICER4      ( (volatile uint32_t*)0XE000E190)
#define NVIC_ICER5      ( (volatile uint32_t*)0XE000E194)
#define NVIC_ICER6      ( (volatile uint32_t*)0XE000E198)
#define NVIC_ICER7      ( (volatile uint32_t*)0XE000E19C)


/*
 * Base address of IPR(Interrupt priority Registers)
 */
#define NVIC_IPR_BASE_ADDR  ((volatile uint32_t *)0xE000E400U)

/*
 * Number of priority bits implemented in this MCU
 */
#define NO_PR_BITS_IMPLEMENTED     (4)

/*
 * Number of possible priority order for each NVIC IRQ
 */
#define NVIC_PRIO_0           (0)
#define NVIC_PRIO_1           (1)
#define NVIC_PRIO_2           (2)
#define NVIC_PRIO_3           (3)
#define NVIC_PRIO_4           (4)
#define NVIC_PRIO_5           (5)
#define NVIC_PRIO_6           (6)
#define NVIC_PRIO_7           (7)
#define NVIC_PRIO_8           (8)
#define NVIC_PRIO_9           (9)
#define NVIC_PRIO_10          (10)
#define NVIC_PRIO_11          (11)
#define NVIC_PRIO_12          (12)
#define NVIC_PRIO_13          (13)
#define NVIC_PRIO_14          (14)
#define NVIC_PRIO_15          (15)








/****************************************************************************************************/

//different memory's base addresses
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
#define GPIO_ERR           0xFFU


/**********************************peripheral register definiiton**********************************/


typedef struct

{

	volatile uint32_t MODER;       //PORT MODE CONFIGURATION                            (MOVES DOWN WITH OFFSET OF 4KB FROM 0X00)
	volatile uint32_t OTYPER;      //OUTPUT TYPE (PUSH-PULL/OPEN DRAIN)                 0X04
	volatile uint32_t OSPEEDR;     //OUTPUT SPEED REGISTER                              0X08
	volatile uint32_t PUPDR;       //INTERNAL PULLUP-DOWN REGISTER                      0X0C
	volatile uint32_t IDR;         //INPUT DATA REG (READ)                              0X10
	volatile uint32_t ODR;         //OUTPUT DATA REG (WRITE)                            0X14
	volatile uint32_t BSRR;        //BIT SET OR RESET REG                               0X18
	volatile uint32_t LCKR;        //GPIO PORT LOCK CONFIG REG                          0X1C
	volatile uint32_t AFR[2];      // AFR[0]: ALTERNATE FUNCTIONING LOW REG  AFR[1]: ALTERNATE FUNCTIONING HIGH REG  0X20-0X24

}GPIO_RegDef_t;


/*********************************** RCC register definition****************************************/

typedef struct

{

	volatile uint32_t RCC_CR;              //RCC clock control register               (MOVES DOWN WITH OFFSET OF 4KB FROM 0X00)
	volatile uint32_t RCC_PLLCFGR;         //RCC PLL configuration register                                            0x04
	volatile uint32_t RCC_CFGR;            //RCC clock configuration register                                          0x08
	volatile uint32_t RCC_CIR;             //RCC clock interrupt register                                              0x0C
	volatile uint32_t RCC_AHB1RSTR;        //RCC AHB1 peripheral reset register                                        0x10
	volatile uint32_t RCC_AHB2RSTR;        //RCC AHB2 peripheral reset register                                        0x14
	volatile uint32_t Reserved0[2];        // two reserved 4 bytes of memory                                           0x18-0x1C
	volatile uint32_t RCC_APB1RSTR;        //RCC APB1 peripheral reset register                                        0x20
	volatile uint32_t RCC_APB2RSTR;        //RCC APB2 peripheral reset register                                        0x24
	volatile uint32_t Reserved1[2];        // two reserved 4 bytes of memory                                           0x28-0x2C
	volatile uint32_t RCC_AHB1ENR;         //RCC AHB1 peripheral clock enable register                                 0x30
	volatile uint32_t RCC_AHB2ENR;         //RCC AHB2 peripheral clock enable register                                 0x34
	volatile uint32_t Reserved2[2];        // two reserved 4 bytes of memory                                           0x38-0x3C
	volatile uint32_t RCC_APB1ENR;         //RCC APB1 peripheral clock enable register                                 0x40
	volatile uint32_t RCC_APB2ENR;         //RCC APB2 peripheral clock enable register                                 0x44
	volatile uint32_t Reserved3[2];        // two reserved 4 bytes of memory                                           0x48-0x4C
	volatile uint32_t RCC_AHB1LPENR;       //RCC AHB1 peripheral clock enable in low power mode register               0x50
	volatile uint32_t RCC_AHB2LPENR;       //RCC AHB2 peripheral clock enable in low power mode register               0x54
	volatile uint32_t Reserved4[2];        // two reserved 4 bytes of memory                                           0x58-0x5C
	volatile uint32_t RCC_APB1LPENR;       //RCC APB1 peripheral clock enable in low power mode register               0x60
	volatile uint32_t RCC_APB2LPENR;       //RCC APB2 peripheral clock enable in low power mode register               0x64
	volatile uint32_t Reserved5[2];        // two reserved 4 bytes of memory                                           0x68-0x6C
	volatile uint32_t RCC_BDCR;            //RCC Backup domain control register                                        0x70
	volatile uint32_t RCC_CSR;             //RCC clock control & status register                                       0x74
	volatile uint32_t Reserved6[2];        // two reserved 4 bytes of memory                                           0x78-0x7C
	volatile uint32_t RCC_SSCGR;           //RCC spread spectrum clock generation register                             0x80
	volatile uint32_t RCC_PLLI2SCFGR;      //RCC PLLI2S configuration register                                         0x84
	volatile uint32_t Reserved7;           // one reserved 4 bytes of memory                                           0x88
	volatile uint32_t RCC_DCKCFGR;         //RCC Dedicated Clocks Configuration Register                               0x8C
}RCC_RegDef_t;


/**********************************EXTI register definition**********************************/

typedef struct

{

	volatile uint32_t IMR;     //Interrupt mask register                             (MOVES DOWN WITH OFFSET OF 4KB FROM 0X00)
	volatile uint32_t EMR;     //Event mask register                                                              0x04
	volatile uint32_t RTSR;    //Rising trigger selection register                                                0x08
	volatile uint32_t FTSR;    //Falling trigger selection register                                               0x0C
	volatile uint32_t SWIER;   //Software interrupt event register                                                0x10
	volatile uint32_t PR;      //Pending register                                                                 0x14

}EXTI_RegDef_t;

/**********************************SYSCFG register definition**********************************/


typedef struct
{
	volatile uint32_t SYSCFG_MEMRMP;      //SYSCFG memory re-map register                        (MOVES DOWN WITH OFFSET OF 4KB FROM 0X00)
	volatile uint32_t SYSCFG_PMC;         //SYSCFG peripheral mode configuration register                          0x04
	volatile uint32_t SYSCFG_EXTICR[4];   //SYSCFG external interrupt configuration register from 1 to 4           0x08-0x14
	uint32_t Reserved0[2];                // reserved memory                                                       0x18-0x1C
	volatile uint32_t SYSCFG_CMPCR;       //Compensation cell control register                                     0x20

}SYSCFG_RegDef_t;


//EXTI Register definition macro
#define EXTI   ((EXTI_RegDef_t*)EXTI_BASE_ADDR)

//SYSCFG Register definition macro
#define SYSCFG ((SYSCFG_RegDef_t*)SYSCFG_BASE_ADDR)

//peripheral registers typecasted by our structure (GPIO_RegDef_t) type

#define GPIOA  ((GPIO_RegDef_t*)GPIOA_BASE_ADDR)
#define GPIOB  ((GPIO_RegDef_t*)GPIOB_BASE_ADDR)
#define GPIOC  ((GPIO_RegDef_t*)GPIOC_BASE_ADDR)
#define GPIOD  ((GPIO_RegDef_t*)GPIOD_BASE_ADDR)
#define GPIOE  ((GPIO_RegDef_t*)GPIOE_BASE_ADDR)
#define GPIOH  ((GPIO_RegDef_t*)GPIOH_BASE_ADDR)


//peripheral registers typecasted by our structure (RCC_RegDef_t) type

#define RCC    ((RCC_RegDef_t*)RCC_BASE_ADDR)


//GPIO portcode which points to the corresponding GPIOx base address
#define GPIO_BASE_ADDR_TOCODE(x)  (x==GPIOA)?0:\
		                          (x==GPIOB)?1:\
		                          (x==GPIOC)?2:\
		                          (x==GPIOD)?3:\
		                          (x==GPIOE)?4:\
		                          (x==GPIOH)?7: GPIO_ERR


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


//Requested IRQ(Interrupt Request) numbers for stm32f411xx MCU (processor side)
//NOTE: Change these values according to user MCU specifications

#define IRQ_NO_EXTI0             (6)
#define IRQ_NO_EXTI1             (7)
#define IRQ_NO_EXTI2             (8)
#define IRQ_NO_EXTI3             (9)
#define IRQ_NO_EXTI4             (10)
#define IRQ_NO_EXTI9_5           (23)
#define IRQ_NO_EXTI15_10         (40)




#include "stm32f411xx_gpio_drivers.h"


#endif /* INC_STM32F411XX_H_ */
