/*****************************************************
* File      		:	gpio.c
* Brief		       :        gpio
* Date           Author        Version
* 2024-04-28     sgy           V1.0
//////////////////////////////////////////////////////////////////////////////////	
******************************************************/
#include <stm32f4xx.h>
#include "gpio.h" 
#include "main.h" 
#include "sys.h" 

//////////////////////////////////////////////////////////////////////////////////	 
 //这个部分不需要管，非常简单

//GPIO初始化
//PD1 —— 指示程序运行  PE10- 报警灯
void GPIO_my_Init(void)
{

    GPIO_InitTypeDef  GPIO_InitStructure;
   
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOE, ENABLE);
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOD, ENABLE);
    GPIO_InitStructure.GPIO_Pin   = GPIO_Pin_10;                 
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;               						
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;					
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;						
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOE, &GPIO_InitStructure);
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1;  
    GPIO_Init(GPIOD, &GPIO_InitStructure);
    
    PEout(10)=1;
    PDout(1)=1;
  
   

}

