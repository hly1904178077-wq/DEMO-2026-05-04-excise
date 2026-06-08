/*****************************************************
* File      		:	sys.c
* Brief		       :        延时
* Date           Author        Version
* 2023-08-03     sgy           V1.0	
******************************************************/


#include "sys.h"

////////////////////////////////////////////////////////////////////////////////// 
/**
  * @brief  delay_ms
  * @param  None
  * @retval None
  */
void delay_ms(u16 nms)
{

  
	u16 i = 0;
	while(nms--)
	{
            i = 41750;
            while(i--);
	};
                
}


void delay_us(u32 us)
{//对于stm32f4系列 168mhz大致是1us
		u8 i = 0;
		while(us--)
		{
			i = 42;
			while(i--);
		};
}
