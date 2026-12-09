#include<stdio.h>
#include<stdint.h>
#include"stm32f411xx_gpio_drivers.h"

//for clock enable or disable

/************************************************************
 * @fn             -  GPIO_PHclkCtrl
 *
 * @brief          - enable or disable peripheral clock for different GPIO ports
 *
 * @param1         - base address of selected gpiox peripheral
 * @param2         - (int) type enable(1) or disable(0)
 * @param3         -
 *
 * @return         - none
 *
 * @note           - nothing
 */

void GPIO_PHclkCtrl(GPIO_RegDef_t *pGPIOx, uint8_t EnorDi) {
if (EnorDi == ENABLE)
{

		if (pGPIOx == GPIOA)
		{
			GPIOA_PCLK_EN;
		}

		  else if (pGPIOx == GPIOB)
		  {
			GPIOB_PCLK_EN;
		  }
		  else if (pGPIOx == GPIOC)
		  {

			GPIOC_PCLK_EN;
		  }
		  else if (pGPIOx == GPIOD)
		  {

			GPIOD_PCLK_EN;
		  }
		  else if (pGPIOx == GPIOE)
		  {

			GPIOE_PCLK_EN;
		  }
		  else if (pGPIOx == GPIOH)
		  {

			GPIOH_PCLK_EN;
		  }
}

else
{
	  if (pGPIOx == GPIOA) {
	  			GPIOA_PCLK_DI;
	  		}

	  		  else if (pGPIOx == GPIOB)
	  		  {
	  			GPIOB_PCLK_DI;
	  		  }
	  		  else if (pGPIOx == GPIOC)
	  		  {

	  			GPIOC_PCLK_DI;
	  		  }
	  		  else if (pGPIOx == GPIOD)
	  		  {

	  			GPIOD_PCLK_DI;
	  		  }
	  		  else if (pGPIOx == GPIOE)
	  		  {

	  			GPIOE_PCLK_DI;
	  		  }
	  		  else if (pGPIOx == GPIOH)
	  		  {

	  			GPIOH_PCLK_DI;
	  		  }


}

}

//for to initialize/deinitialize gpio port
/************************************************************
 * @fn             - GPIO_init
 *
 * @brief          - initializing port and port pin configuration
 *
 * @param1         - base address for gpiox peripherals and their configuration
 * @param2         -
 * @param3         -
 *
 * @return         - none
 *
 * @note           - nothing
 */

void GPIO_init(GPIO_Handle_t *pGPIOhandle )
{
  //1. configure the mode of gpio port
	 uint32_t temp=0;
	if(pGPIOhandle->GPIO_Pinconfig.GPIO_PINMODE <= GPIO_MODE_ANLG)
	{
		temp= pGPIOhandle->GPIO_Pinconfig.GPIO_PINMODE <<(2*pGPIOhandle->GPIO_Pinconfig.GPIO_PINNUMBER);
		pGPIOhandle->pGPIOx->MODER &= ~(3<<(2*pGPIOhandle->GPIO_Pinconfig.GPIO_PINNUMBER)); //clearing
		pGPIOhandle->pGPIOx->MODER |= temp; //setting
	}

  //2. configure output speed
	temp=0;
	if(pGPIOhandle->GPIO_Pinconfig.GPIO_PINMODE <= GPIO_MODE_ANLG)
		{
			temp= pGPIOhandle->GPIO_Pinconfig.GPIO_PINSPEED<<(2*pGPIOhandle->GPIO_Pinconfig.GPIO_PINNUMBER);
			pGPIOhandle->pGPIOx->OSPEEDR &= ~(3<<(2*pGPIOhandle->GPIO_Pinconfig.GPIO_PINNUMBER));//clearing
			pGPIOhandle->pGPIOx->OSPEEDR |= temp; //setting
	    }

  //3. configure internal pupd
	temp=0;
	if(pGPIOhandle->GPIO_Pinconfig.GPIO_PINMODE <= GPIO_MODE_ANLG)
			{
				temp= pGPIOhandle->GPIO_Pinconfig.GPIO_PINPUPDR <<(2*pGPIOhandle->GPIO_Pinconfig.GPIO_PINNUMBER);
				pGPIOhandle->pGPIOx->PUPDR &= ~(3<<(2* pGPIOhandle->GPIO_Pinconfig.GPIO_PINNUMBER));//clearing
				pGPIOhandle->pGPIOx->PUPDR |= temp;//setting

		    }

  //4. configure gpio output type
	 temp=0;
	 if(pGPIOhandle->GPIO_Pinconfig.GPIO_PINMODE <= GPIO_MODE_ANLG)
	 {
		temp= pGPIOhandle->GPIO_Pinconfig.GPIO_PINOPTYPE << pGPIOhandle->GPIO_Pinconfig.GPIO_PINNUMBER;
		pGPIOhandle->pGPIOx->OTYPER &= ~(1<<pGPIOhandle->GPIO_Pinconfig.GPIO_PINNUMBER);//clearing
		pGPIOhandle->pGPIOx->OTYPER |= temp;//setting

	 }

  //5.configure alternate functionality
	 temp=0;
	 if(pGPIOhandle->GPIO_Pinconfig.GPIO_PINMODE == GPIO_MODE_ALTFN)
	 {
		 uint8_t temp1 = pGPIOhandle->GPIO_Pinconfig.GPIO_PINNUMBER/8;
		 uint8_t temp2 = pGPIOhandle->GPIO_Pinconfig.GPIO_PINNUMBER%8;
		 pGPIOhandle->pGPIOx->AFR[temp1] &= ~(0xf<<(4*temp2)); //clearing
		 pGPIOhandle->pGPIOx->AFR[temp1] |=  (pGPIOhandle->GPIO_Pinconfig.GPIO_PINALTFUN <<(4*temp2)); //setting

	 }
	else
	{

	}

}

/************************************************************
 * @fn             -  GPIO_deinit
 *
 * @brief          - de-initializing gpiox port and port pin configuration to their default state
 *
 * @param1         - base address of selected gpiox peripheral
 * @param2         -
 * @param3         -
 *
 * @return         - none
 *
 * @note           - nothing
 */

void GPIO_deinit(GPIO_RegDef_t *pGPIOx)
{
	   if (pGPIOx == GPIOA)
			{
				GPIOA_REG_RESET;
			}

			  else if (pGPIOx == GPIOB)
			  {

				  GPIOB_REG_RESET;
			  }
			  else if (pGPIOx == GPIOC)
			  {

				  GPIOC_REG_RESET;
			  }
			  else if (pGPIOx == GPIOD)
			  {

				  GPIOD_REG_RESET;
			  }
			  else if (pGPIOx == GPIOE)
			  {

				  GPIOE_REG_RESET;
			  }
			  else if (pGPIOx == GPIOH)
			  {

				  GPIOH_REG_RESET;
			  }



}

//prototype to read from input pin/port
/************************************************************
 * @fn             -  GPIO_Readfrominputpin
 *
 * @brief          - reads from selected gpiox pin and returns it
 *
 * @param1         - base address of selected  gpiox peripheral
 * @param2         - integer value capable of holding pin number
 * @param3         -
 *
 * @return         - 0 or 1
 *
 * @note           - nothing
 */

uint8_t GPIO_Readfrominputpin(GPIO_RegDef_t *pGPIOx , uint8_t pinnumber)
{
  uint8_t value;
  value= (uint8_t)(pGPIOx->IDR >> pinnumber) & 0x00000001;
  return value;
}

/************************************************************
 * @fn             -  GPIO_Readfrominputport
 *
 * @brief          - reads from selected gpiox port and returns it
 *
 * @param1         - base address of selected gpiox peripheral
 * @param2         -
 * @param3         -
 *
 * @return         - 0 or 1
 * @note           - nothing
 */

uint16_t GPIO_Readfrominputport(GPIO_RegDef_t *pGPIOx)
{

	  uint16_t value;
	  value= (uint8_t)(pGPIOx->IDR);
	  return value;

}

//prototype to write to output pin/port
/************************************************************
 * @fn             -  GPIO_Writeto_outpin
 *
 * @brief          - writes to selected gpiox port's pin
 *
 * @param1         - base address of selected gpiox peripheral
 * @param2         - integer value capable of holding pin number
 * @param3         - integer type capable of holding written data
 *
 * @return         - none
 *
 * @note           - nothing
 */

void GPIO_Writeto_outpin(GPIO_RegDef_t *pGPIOx , uint8_t pinnumber,uint8_t value)
{
	if(value == SET)
	{
		//write 1 to the bit field corresponding to the pin number
		pGPIOx->ODR |= (1<< pinnumber);
	}
	else
		//clearing
		pGPIOx->ODR &= ~(1<<pinnumber);



}
/************************************************************
 * @fn             -  GPIO_Writeto_outport
 *
 * @brief          - writes to selected gpiox port's
 *
 * @param1         - base address of selected gpiox peripheral
 * @param2         - integer type capable of holding output data
 * @param3         -
 *
 * @return         - none
 *
 * @note           - nothing
 */

void GPIO_Writeto_outport(GPIO_RegDef_t *pGPIOx, uint16_t value)
{

//writing the value to the gpio port
pGPIOx->ODR |=value;

}

//to toggle pins
/************************************************************
 * @fn             -  GPIO_Output_Toggle
 *
 * @brief          - Toggles the state of selected gpiox pin
 *
 * @param1         - base address of selected gpiox peripherals
 * @param2         - integer type capable of holding pin number
 * @param3         -
 *
 * @return         - none
 *
 * @note           - nothing
 */

void GPIO_Output_Toggle(GPIO_RegDef_t *pGPIOx , uint8_t pinnumber)
{
    pGPIOx->ODR ^=(1<<pinnumber);


}


//to handle IRQS and ISR
/************************************************************
 * @fn             -
 *
 * @brief          -
 *
 * @param1         -
 * @param2         -
 * @param3         -
 *
 * @return         - none
 *
 * @note           - nothing
 */

void GPIO_IRQconfig(uint8_t IRQnumber ,uint8_t IRQpriority, uint8_t EnorDI)
{





}

/************************************************************
 * @fn             -
 *
 * @brief          -
 *
 * @param1         -
 * @param2         -
 * @param3         -
 *
 * @return         - none
 *
 * @note           - nothing
 */

void GPIO_IRQHandle(uint8_t pinnumber)
{





}
