/*****************************************************
* File      		:	main.c
* Brief		       :       主函数
* Date           Author        Version
* 2023-08-03     sgy           V1.0	
******************************************************/
#define GLOBALS  
#include "main.h"
#include <stm32f4xx.h>
#include <sys.h>
#include <timer.h>
#include <gpio.h>
#include <usart.h>
#include <pwm.h>
#include "ad7606.h"
#include "spi.h"
#include "fiber_algorithm.h"
int main(void)
{

  TIM7_Init();   //基础定时器
  TIM3_Init();  //输入捕获 
  GPIO_my_Init();
  Uart1_init(115200);  //串口一用于观察
  UART2_RS485_Init(115200); //串口2用于485通讯
  SPI1_Init();
  bsp_InitAD7606();  //AD7606芯片初始化 
  TIM8_GPIO_Config(); //输出PWM驱动Led灯         
  TIM8_Init();       //10Khz----ch1 驱动
  TIM4_Init();       //20kHZ---启动adc采样 
  while(1)
  {
///////////////////////现场应用，与屏幕通讯////////////////////////////   
          if( flag_can_send==1)
          {
             flag_can_send=0;
             test_count++;
             // 直接呼叫通讯模块发货！
             Modbus_Send_AlgoResult();           
          }         
  }
}




