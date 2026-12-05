

//***********This is a gpio driver specific header consisting of MCU specific header file****************

#ifndef INC_STM32F411XX_GPIO_DRIVERS_H_
#define INC_STM32F411XX_GPIO_DRIVERS_H_

#include "stm32f411xx.h"

typedef struct
{
	uint8_t GPIO_PINNUMBER;
	uint8_t GPIO_PINMODE;
	uint8_t GPIO_PINSPEED;
	uint8_t GPIO_PINPUPDR;
	uint8_t GPIO_PINOPTYPE;
    uint8_t	GPIO_PINALTFUN;

}GPIO_Pinconfig_t;


typedef struct{

	uint32_t *pGPIOx ;           //this holds base address of gpio port which the pin belongs
	uint32_t *GPIO_Pinconfig;    //this holds address of each pin different configurations

}GPIO_Handle_t;


//function prototypes for gpio api

//for clock enable or disable
void GPIO_PHclkCtrl( GPIO_RegDef_t *pGPIOx, uint8_t EnorDi);

//for to initialize/deinitialize gpio port
void GPIO_init(GPIO_Handle_t *pGPIOhandle );
void GPIO_deinit(GPIO_RegDef_t *pGPIOx);

//prototype to read from input pin/port
uint8_t GPIO_Readfrominputpin(GPIO_RegDef_t *pGPIOx , uint8_t pinnumber);
uint16_t GPIO_Readfrominputport(GPIO_RegDef_t *pGPIOx);

//prototype to write to output pin/port
void GPIO_Writeto_outpin(GPIO_RegDef_t *pGPIOx , uint8_t pinnumber,uint8_t value);
void GPIO_Writeto_outport(GPIO_RegDef_t *pGPIOx, uint16_t value);

//to toggle pins
void GPIO_Output_Toggle(GPIO_RegDef_t *pGPIOx , uint8_t pinnumber);


//to handle IRQS and ISR
void GPIO_IRQconfig(uint8_t IRQnumber ,uint8_t IRQpriority, uint8_t EnorDI);
void GPIO_IRQHandle(uint8_t pinnumber);














#endif /* INC_STM32F411XX_GPIO_DRIVERS_H_ */
