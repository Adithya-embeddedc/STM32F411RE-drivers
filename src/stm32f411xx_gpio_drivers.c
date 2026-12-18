#include<stdio.h>
#include<stdint.h>
#include"stm32f411xx_gpio_drivers.h"

//for clock enable or disable.

/************************************************************
 * @fn             -  GPIO_PHclkCtrl
 *
 * @brief          - enable or disable peripheral clock for different GPIO ports.
 *
 * @param1         - base address of selected gpiox peripheral.
 * @param2         - (int) type enable(1) or disable(0).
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
 * @brief          - initializing port and port pin configuration.
 *
 * @param1         - base address for gpiox peripherals and their configuration.
 * @param2         -
 * @param3         -
 *
 * @return         - none
 *
 * @note           - nothing
 */

void GPIO_init(GPIO_Handle_t *pGPIOhandle )
{
  //1. configure the mode of gpio port.
	 uint32_t temp=0;
	if(pGPIOhandle->GPIO_Pinconfig.GPIO_PINMODE <= GPIO_MODE_ANLG)
	{
		temp= pGPIOhandle->GPIO_Pinconfig.GPIO_PINMODE <<(2*pGPIOhandle->GPIO_Pinconfig.GPIO_PINNUMBER);
		pGPIOhandle->pGPIOx->MODER &= ~(3<<(2*pGPIOhandle->GPIO_Pinconfig.GPIO_PINNUMBER)); //clearing.
		pGPIOhandle->pGPIOx->MODER |= temp; //setting.
	}
	else
		{
		    //a.configuring edge detection.

			if(pGPIOhandle->GPIO_Pinconfig.GPIO_PINMODE == GPIO_MODE_IP_FT)
			{
				//configure the FTSR(falling edge trigger reg).
	            EXTI->FTSR |= (1<<pGPIOhandle->GPIO_Pinconfig.GPIO_PINNUMBER);

	            //clear the corresponding edge trigger bit.
	            EXTI->RTSR &= ~(1<<pGPIOhandle->GPIO_Pinconfig.GPIO_PINNUMBER);
			}
			else if(pGPIOhandle->GPIO_Pinconfig.GPIO_PINMODE == GPIO_MODE_IP_RT)
			{
				//configure the RTSR(rising edge trigger reg).
				EXTI->RTSR |= (1<<pGPIOhandle->GPIO_Pinconfig.GPIO_PINNUMBER);

				//clear the corresponding edge trigger bit.
				EXTI->FTSR &= ~(1<<pGPIOhandle->GPIO_Pinconfig.GPIO_PINNUMBER);

			}

			else if(pGPIOhandle->GPIO_Pinconfig.GPIO_PINMODE == GPIO_MODE_IP_RTFT)
			{
				//configure the FTSR(falling edge trigger reg).
				EXTI->FTSR |= (1<<pGPIOhandle->GPIO_Pinconfig.GPIO_PINNUMBER);

				//configure the RTSR(rising edge trigger reg).
				EXTI->RTSR |= (1<<pGPIOhandle->GPIO_Pinconfig.GPIO_PINNUMBER);
			}

			//b. configure the GPIO port selection in SYSCFG_EXTICR
			    uint8_t temp1 = pGPIOhandle->GPIO_Pinconfig.GPIO_PINNUMBER / 4; //decides which SYSCFG_EXTICRx register it refers to.
			    uint8_t temp2 = pGPIOhandle->GPIO_Pinconfig.GPIO_PINNUMBER % 4; //decides which section bit fields are to be modified from the corresponding SYSCFG_EXTICRx.
			    SYSCFG_PCLK_EN;
			    uint8_t portcode= GPIO_BASE_ADDR_TOCODE(pGPIOhandle->pGPIOx);
		        SYSCFG->SYSCFG_EXTICR[temp1] |= (portcode <<(temp2*4));

			//c. enable the exti interrupt delivery using IMR.
			    EXTI->IMR |= (1<<pGPIOhandle->GPIO_Pinconfig.GPIO_PINNUMBER);
	    }



  //2. configure output speed register.
	temp=0;
	if(pGPIOhandle->GPIO_Pinconfig.GPIO_PINMODE <= GPIO_MODE_ANLG)
		{
			temp= pGPIOhandle->GPIO_Pinconfig.GPIO_PINSPEED<<(2*pGPIOhandle->GPIO_Pinconfig.GPIO_PINNUMBER);
			pGPIOhandle->pGPIOx->OSPEEDR &= ~(3<<(2*pGPIOhandle->GPIO_Pinconfig.GPIO_PINNUMBER));//clearing.
			pGPIOhandle->pGPIOx->OSPEEDR |= temp; //setting.
	    }

  //3. configure internal pull-up / pull-down register.
	temp=0;
	if(pGPIOhandle->GPIO_Pinconfig.GPIO_PINMODE <= GPIO_MODE_ANLG)
			{
				temp= pGPIOhandle->GPIO_Pinconfig.GPIO_PINPUPDR <<(2*pGPIOhandle->GPIO_Pinconfig.GPIO_PINNUMBER);
				pGPIOhandle->pGPIOx->PUPDR &= ~(3<<(2* pGPIOhandle->GPIO_Pinconfig.GPIO_PINNUMBER));//clearing.
				pGPIOhandle->pGPIOx->PUPDR |= temp;//setting.

		    }

  //4. configure gpio output type register.
	 temp=0;
	 if(pGPIOhandle->GPIO_Pinconfig.GPIO_PINMODE <= GPIO_MODE_ANLG)
	 {
		temp= pGPIOhandle->GPIO_Pinconfig.GPIO_PINOPTYPE << pGPIOhandle->GPIO_Pinconfig.GPIO_PINNUMBER;
		pGPIOhandle->pGPIOx->OTYPER &= ~(1<<pGPIOhandle->GPIO_Pinconfig.GPIO_PINNUMBER);//clearing.
		pGPIOhandle->pGPIOx->OTYPER |= temp;//setting

	 }

  //5.configure alternate functionality register.
	 temp=0;
	 if(pGPIOhandle->GPIO_Pinconfig.GPIO_PINMODE == GPIO_MODE_ALTFN)
	 {
		 uint8_t temp1 = pGPIOhandle->GPIO_Pinconfig.GPIO_PINNUMBER/8;
		 uint8_t temp2 = pGPIOhandle->GPIO_Pinconfig.GPIO_PINNUMBER%8;
		 pGPIOhandle->pGPIOx->AFR[temp1] &= ~(0xf<<(4*temp2)); //clearing.
		 pGPIOhandle->pGPIOx->AFR[temp1] |=  (pGPIOhandle->GPIO_Pinconfig.GPIO_PINALTFUN <<(4*temp2)); //setting

	 }

}

/************************************************************
 * @fn             - GPIO_deinit
 *
 * @brief          - de-initializing gpiox port and port pin configuration to their default state.
 *
 * @param1         - base address of selected gpiox peripheral.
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
 * @fn             - GPIO_Readfrominputpin.
 *
 * @brief          - reads from selected gpiox pin and returns it.
 *
 * @param1         - base address of selected  gpiox peripheral.
 * @param2         - integer value capable of holding pin number.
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
 * @fn             - GPIO_Readfrominputport.
 *
 * @brief          - reads from selected gpiox port and returns it.
 *
 * @param1         - base address of selected gpiox peripheral.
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
 * @fn             - GPIO_Writeto_outpin.
 *
 * @brief          - writes to selected gpiox port's pin.
 *
 * @param1         - base address of selected gpiox peripheral.
 * @param2         - integer value capable of holding pin number.
 * @param3         - integer type capable of holding written data.
 *
 * @return         - none
 *
 * @note           - nothing
 */

void GPIO_Writeto_outpin(GPIO_RegDef_t *pGPIOx , uint8_t pinnumber,uint8_t value)
{
	if(value == SET)
	{
		//write 1 to the bit field corresponding to the pin number.
		pGPIOx->ODR |= (1<< pinnumber);
	}
	else
		//clearing
		pGPIOx->ODR &= ~(1<<pinnumber);



}
/************************************************************
 * @fn             - GPIO_Writeto_outport
 *
 * @brief          - writes to selected gpiox port's.
 *
 * @param1         - base address of selected gpiox peripheral.
 * @param2         - integer type capable of holding output data.
 * @param3         -
 *
 * @return         - none
 *
 * @note           - nothing
 */

void GPIO_Writeto_outport(GPIO_RegDef_t *pGPIOx, uint16_t value)
{

//writing the value to the gpio port.
pGPIOx->ODR |=value;

}

//to toggle pins
/************************************************************
 * @fn             - GPIO_Output_Toggle
 *
 * @brief          - Toggles the state of selected gpiox pin.
 *
 * @param1         - base address of selected gpiox peripherals.
 * @param2         - integer type capable of holding pin number.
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
 * @fn             - GPIO_IRQconfig
 *
 * @brief          - Enables/clears/configures processor side interrupts with their respective IRQ numbers.
 *
 * @param1         - IRQ number corresponding to the interrupt from vector table of the MCU(0-85).
 * @param2         - priority of the IRQ number selected , can be modified according to the user interests.
 * @param3         - Enable /clear the selected register's bit field.
 *
 * @return         - none
 *
 * @note           - nothing
 */

void GPIO_IRQ_ITconfig(uint8_t IRQnumber, uint8_t EnorDI)
{
    if(EnorDI==ENABLE)
    {
        if(IRQnumber<=31) // 0 to 31.
    	{
    		//enable ISER0.
        	*NVIC_ISER0 |= (1 << IRQnumber);
    	}
        else if(IRQnumber>31 && IRQnumber<64) // 32 to 63.
        {
        	//enable ISER1.
        	*NVIC_ISER1 |= (1 << (IRQnumber % 32)); // Because each register set has pin numbers from 0-31..
        }

        else if(IRQnumber>=64 && IRQnumber<96) //64 to 95.
        {
             //enable ISER1.
            *NVIC_ISER2 |= (1 << (IRQnumber % 64)); // Because each register set has pin numbers from 0-31.
        }
    }
    else
    {
    	if(IRQnumber<=31) // 0 to 31
    	        {
    	    		//enable ICER0.
    	        	*NVIC_ICER0 |= (1 << IRQnumber);
    	    	}
    	        else if(IRQnumber>31 && IRQnumber<64) // 32 to 63.
    	        {
    	        	//enable ICER1.
    	        	*NVIC_ICER1 |= (1 << (IRQnumber % 32)); // Because each register set has pin numbers from 0-31.
    	        }

    	        else if(IRQnumber>=64 && IRQnumber<96) //64 to 95
    	        {
    	             //enable ICER1.
    	            *NVIC_ICER2 |= (1 << (IRQnumber % 64)); // Because each register set has pin numbers from 0-31.
    	        }

    }

}
/************************************************************
 * @fn             - GPIO_IRQ_Priconfig.
 *
 * @brief          - configures the IRQ number priority
 *
 * @param1         - IRQ number corresponding to the interrupt from vector table of the MCU (0-85).
 * @param2         -
 * @param3         -
 *
 * @return         - none.
 *
 * @note           - nothing.
 */

void GPIO_IRQ_Priconfig(uint8_t IRQnumber, uint32_t IRQpriority)
{
	uint8_t Iprx = IRQnumber/4;
	uint8_t Iprx_section = IRQnumber % 4;
	uint8_t shift_amount = ((8*Iprx_section) + (8-NO_PR_BITS_IMPLEMENTED));

	*(NVIC_IPR_BASE_ADDR + Iprx) |= ( IRQpriority << shift_amount );

}


/************************************************************
 * @fn             - GPIO_IRQHandle.
 *
 * @brief          - clearing the exti pending register of the corresponding pin number so it would not
 *                   deliver interrupt continuously.
 *
 * @param1         - pin number ranging from (0-15).
 * @param2         -
 * @param3         -
 *
 * @return         - none
 *
 * @note           - To clear the EXTI pending Reg, you actually have to write '1' to it that actually
 *                   clears it.
 */

void GPIO_IRQHandle(uint8_t pinnumber)
{
  //clear the EXTI Pending register corresponding to it's pin number
   if(EXTI->PR &(1<<pinnumber))
   {
	   //clearing
	   EXTI->PR |= (1<< pinnumber);
   }

}

