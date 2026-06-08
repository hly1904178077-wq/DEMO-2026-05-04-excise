/*****************************************************
* File      		:      timer.c
* Brief		       :       timer
* Date           Author        Version
* 2024-04-28     sgy           V1.0
//////////////////////////////////////////////////////////////////////////////////	
******************************************************/
//////////////////////////////////////////////////////////////////
#include <stm32f4xx.h>
#include "fiber_algorithm.h"
#include "timer.h"
#include "main.h"
#include "ad7606.h"
/**
  * @brief  TIM7
  * @param  None
  * @retval 1ms
  */
void TIM7_Init()
{
	
 	NVIC_InitTypeDef NVIC_InitStructure;
	TIM_TimeBaseInitTypeDef  TIM_TimeBaseStructure;
	
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM7, ENABLE);	        //定时器TIM7时钟使能
	
        NVIC_PriorityGroupConfig(NVIC_PriorityGroup_3);  
	NVIC_InitStructure.NVIC_IRQChannel = TIM7_IRQn;			//中断的入口地址的TIM7_IRQn
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 3;       //抢占式优先级别2  -改为3 
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;		//优先级，3  -改为1
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStructure);
	
	TIM_TimeBaseStructure.TIM_Period = 1000-1;          //总的值设置为0xFFFF，时间周期，定时时间
	TIM_TimeBaseStructure.TIM_Prescaler = 84-1;	    //分频值  定时器APB1时钟(SYSCLK/4)*2
	TIM_TimeBaseStructure.TIM_ClockDivision = 0;
	TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;	//向上计数
	TIM_TimeBaseInit(TIM7, &TIM_TimeBaseStructure);
	
	TIM_Cmd(TIM7, ENABLE);//开启定时器
	TIM_ITConfig(TIM7, TIM_IT_Update, ENABLE);//开启定时器更新中断
     
  
}



/*
函数功能：定时器中断服务函数
          定时时间： 1 ms
*/
void TIM7_IRQHandler(void)
{

	
      if(TIM_GetITStatus(TIM7, TIM_IT_Update) == SET) 
      {
         
          TIM_ClearITPendingBit(TIM7, TIM_IT_Update); //进来先清零。清除TIM7的中断待处理位
          
          send_count++;
          if(send_count>=1000) send_count=1000;
          
          
          led_count++;
          if(led_count>=1000) led_count=1000;
            


          adc_count++;
          if(adc_count>=5) adc_count=5;
               

      }
              
           
}


//////////////////////////////////////////////
void TIM3_Init()
{
  
    GPIO_InitTypeDef GPIO_InitStruct;
    
    // 使能GPIOA时钟
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA, ENABLE);
    
    //  AD - BUSY PA6 
    // 配置PA6为复用功能
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_6;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_100MHz;
    GPIO_InitStruct.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStruct.GPIO_PuPd = GPIO_PuPd_UP;
    GPIO_Init(GPIOA, &GPIO_InitStruct);
    
    // 连接PA6到TIM3_CH1
    GPIO_PinAFConfig(GPIOA, GPIO_PinSource6, GPIO_AF_TIM3);
    
    TIM_TimeBaseInitTypeDef TIM_TimeBaseStruct;
    TIM_ICInitTypeDef TIM_ICInitStruct;
    NVIC_InitTypeDef NVIC_InitStruct;
  
    // 使能TIM3时钟
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE);

    // 定时器基础配置
    TIM_TimeBaseStruct.TIM_Prescaler = 84 - 1;   // 84MHz/84 = 1MHz (1us/tick)
    TIM_TimeBaseStruct.TIM_CounterMode = TIM_CounterMode_Up;
    TIM_TimeBaseStruct.TIM_Period = 0xFFFFFFFF;  // 32位最大值
    TIM_TimeBaseStruct.TIM_ClockDivision = TIM_CKD_DIV1;
    TIM_TimeBaseInit(TIM3, &TIM_TimeBaseStruct);

    // 输入捕获配置（下降沿）
    TIM_ICInitStruct.TIM_Channel = TIM_Channel_1;
    TIM_ICInitStruct.TIM_ICPolarity = TIM_ICPolarity_Falling;
    TIM_ICInitStruct.TIM_ICSelection = TIM_ICSelection_DirectTI;
    TIM_ICInitStruct.TIM_ICPrescaler = TIM_ICPSC_DIV1;
    TIM_ICInitStruct.TIM_ICFilter = 0x0;
    TIM_ICInit(TIM3, &TIM_ICInitStruct);

    // 使能中断
    TIM_ITConfig(TIM3, TIM_IT_CC1 | TIM_IT_Update, ENABLE);

    // NVIC配置
    NVIC_InitStruct.NVIC_IRQChannel = TIM3_IRQn;
    NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 0x0F;
    NVIC_InitStruct.NVIC_IRQChannelSubPriority = 0x0F;
    NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStruct);

    // 启动定时器
    TIM_Cmd(TIM3, ENABLE);
    
    
  
    
    
}


// TIM3中断服务函数
void TIM3_IRQHandler(void) {
    // 处理溢出中断
    if(TIM_GetITStatus(TIM3, TIM_IT_Update) != RESET) {
       
        TIM_ClearITPendingBit(TIM3, TIM_IT_Update);
    }
    
    // 处理捕获中断
    if(TIM_GetITStatus(TIM3, TIM_IT_CC1) != RESET) {
        
        TIM_ClearITPendingBit(TIM3, TIM_IT_CC1);
        
        ad_value= ADRED_AD7606();
        obtain_two_effective_voltage_Function(ad_value);
      
    }
}



///////////PD12  TIM4- CH1 
void TIM4_Init()
{
  
    GPIO_InitTypeDef GPIO_InitStruct;
    TIM_TimeBaseInitTypeDef TIM_TimeBaseStruct;
    TIM_OCInitTypeDef TIM_OCInitStruct;

    //-------------------------- 1. GPIO配置 --------------------------
    // 使能GPIOD时钟
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOD, ENABLE);
    
    // 配置PD12为复用功能（TIM4_CH1）
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_12;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_100MHz;
    GPIO_InitStruct.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStruct.GPIO_PuPd = GPIO_PuPd_NOPULL;
    GPIO_Init(GPIOD, &GPIO_InitStruct);
    
    // 映射PD12到TIM4_CH1
    GPIO_PinAFConfig(GPIOD, GPIO_PinSource12, GPIO_AF_TIM4);

    //-------------------------- 2. 定时器配置 ------------------------
    // 使能TIM4时钟
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM4, ENABLE);

    // 时基配置
    TIM_TimeBaseStruct.TIM_Prescaler = 84 - 1;     // 分频系数（APB1时钟84MHz → 1MHz）
    TIM_TimeBaseStruct.TIM_Period = 50 - 1;        // 自动重载值（ARR = 50-1 → 20kHz）
    TIM_TimeBaseStruct.TIM_CounterMode = TIM_CounterMode_Up;
    TIM_TimeBaseStruct.TIM_ClockDivision = TIM_CKD_DIV1;
    TIM_TimeBaseInit(TIM4, &TIM_TimeBaseStruct);

    // PWM通道配置
    TIM_OCInitStruct.TIM_OCMode = TIM_OCMode_PWM1;       // PWM模式1
    TIM_OCInitStruct.TIM_OutputState = TIM_OutputState_Enable;
    TIM_OCInitStruct.TIM_Pulse = 25;                     // 初始占空比50%（25/50）
    TIM_OCInitStruct.TIM_OCPolarity = TIM_OCPolarity_High;
    TIM_OC1Init(TIM4, &TIM_OCInitStruct);

    // 启用预装载寄存器
    TIM_OC1PreloadConfig(TIM4, TIM_OCPreload_Enable);
    TIM_ARRPreloadConfig(TIM4, ENABLE);

    // 启动定时器
    TIM_Cmd(TIM4, ENABLE);



}


