

//***********This is a gpio driver specific header consisting of MCU specific header file****************

#ifndef INC_STM32F411XX_GPIO_DRIVERS_H_
#define INC_STM32F411XX_GPIO_DRIVERS_H_

#include "stm32f411xx.h"

typedef struct
{
	uint8_t GPIO_PINNUMBER;         /***possible values from @GPIOpinnumbers*/
	uint8_t GPIO_PINMODE;           /***possible values from @gpioportmode*/
	uint8_t GPIO_PINSPEED;          /***possible values from @gpio_outtype*/
	uint8_t GPIO_PINPUPDR;          /***possible values from @gpiooutspeed*/
	uint8_t GPIO_PINOPTYPE;         /***possible values from @gpiointernalpupd*/
    uint8_t	GPIO_PINALTFUN;

}GPIO_Pinconfig_t;


typedef struct{

	GPIO_RegDef_t *pGPIOx ;           //this holds base address of gpio port which the pin belongs
	GPIO_Pinconfig_t GPIO_Pinconfig;    //this contains different pin configurations

}GPIO_Handle_t;


/****************************************function prototypes for GPIO API****************************/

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
void GPIO_IRQ_ITconfig(uint8_t IRQnumber, uint8_t EnorDI);
void GPIO_IRQ_Priconfig(uint8_t IRQnumber, uint32_t IRQpriority);
void GPIO_IRQHandle(uint8_t pinnumber);



/*************************enums for different gpio config*********************************/

//for variable pin numbers (@GPIOpinnumbers)
enum{ GPIO_PIN0,
	  GPIO_PIN1,
	  GPIO_PIN2,
	  GPIO_PIN3,
	  GPIO_PIN4,
	  GPIO_PIN5,
	  GPIO_PIN6,
	  GPIO_PIN7,
	  GPIO_PIN8,
	  GPIO_PIN9,
	  GPIO_PIN10,
	  GPIO_PIN11,
	  GPIO_PIN12,
	  GPIO_PIN13,
	  GPIO_PIN14,
	  GPIO_PIN15
};

//for gpio port mode (@gpioportmode)
//in input gpio can also function as interrupt deliverer so we can two more modes during rising and falling edge
enum { GPIO_MODE_IN, GPIO_MODE_OUT, GPIO_MODE_ALTFN, GPIO_MODE_ANLG, GPIO_MODE_IP_FT, GPIO_MODE_IP_RT, GPIO_MODE_IP_RTFT};

//for gpio output type (@gpio_outtype)
enum {GPIO_OUTTYPE_PP, GPIO_OUTTYPE_OD};

//for gpio output speed (@gpiooutspeed)
enum {GPIO_SPEED_L, GPIO_SPEED_M, GPIO_SPEED_F, GPIO_SPEED_H};

//for gpio internal pullup or pulldown (@gpiointernalpupd)
enum {GPIO_NOPUPDR, GPIO_PU, GPIO_PD};









#endif /* INC_STM32F411XX_GPIO_DRIVERS_H_ */
