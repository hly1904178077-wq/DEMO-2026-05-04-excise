/*
*********************************************************************************************************
*	                                  
*	模块名称 : AD7606驱动模块 
*	文件名称 : bsp_ad7606.h
 
*********************************************************************************************************
*/

#include "stdint.h"
#include "sys.h"

#ifndef __BSP_AD7606_H
#define __BSP_AD7606_H

/* 开关全局中断的宏 */
#define ENABLE_INT()	__set_PRIMASK(0)	/* 使能全局中断 */
#define DISABLE_INT()	__set_PRIMASK(1)	/* 禁止全局中断 */

/* 每个样本2字节，采集通道 */
//#define CH_NUM			8				/* 采集2通道 */

/* 定义AD7606的SPI GPIO */

#define AD_CS_PIN                        GPIO_Pin_7
#define AD_CS_GPIO_PORT                  GPIOD
#define AD_CS_GPIO_CLK                   RCC_AHB1Periph_GPIOD

/*　定义AD7606其它的GPIO */
#define AD_RESET_PIN                     GPIO_Pin_5
#define AD_RESET_GPIO_PORT               GPIOD
#define AD_RESET_GPIO_CLK                RCC_AHB1Periph_GPIOD

#define AD_CONVST_PIN                    GPIO_Pin_12
#define AD_CONVST_GPIO_PORT              GPIOD		
#define AD_CONVST_GPIO_CLK               RCC_AHB1Periph_GPIOD

#define AD_RANGE_PIN                     GPIO_Pin_8
#define AD_RANGE_GPIO_PORT               GPIOC		
#define AD_RANGE_GPIO_CLK                RCC_AHB1Periph_GPIOC

#define AD_OS0_PIN                       GPIO_Pin_2
#define AD_OS0_GPIO_PORT                 GPIOD		
#define AD_OS0_GPIO_CLK                  RCC_AHB1Periph_GPIOD

#define AD_OS1_PIN                       GPIO_Pin_3
#define AD_OS1_GPIO_PORT                 GPIOD	
#define AD_OS1_GPIO_CLK                  RCC_AHB1Periph_GPIOD

#define AD_OS2_PIN                       GPIO_Pin_4
#define AD_OS2_GPIO_PORT                 GPIOD		
#define AD_OS2_GPIO_CLK                  RCC_AHB1Periph_GPIOD

#define AD_BUSY_PIN                      GPIO_Pin_6
#define AD_BUSY_GPIO_PORT                GPIOA		

#define AD_BUSY_GPIO_CLK                 RCC_AHB1Periph_GPIOA

#define AD_CS_LOW()     				AD_CS_GPIO_PORT->BSRRH = AD_CS_PIN
#define AD_CS_HIGH()     				AD_CS_GPIO_PORT->BSRRL = AD_CS_PIN

#define AD_RESET_LOW()					AD_RESET_GPIO_PORT->BSRRH = AD_RESET_PIN
#define AD_RESET_HIGH()					AD_RESET_GPIO_PORT->BSRRL = AD_RESET_PIN
	
#define AD_CONVST_LOW()					AD_CONVST_GPIO_PORT->BSRRH = AD_CONVST_PIN
#define AD_CONVST_HIGH()				AD_CONVST_GPIO_PORT->BSRRL = AD_CONVST_PIN

#define AD_RANGE_5V()					AD_RANGE_GPIO_PORT->BSRRH = AD_RANGE_PIN
#define AD_RANGE_10V()				        AD_RANGE_GPIO_PORT->BSRRL = AD_RANGE_PIN

#define AD_OS0_0()					AD_OS0_GPIO_PORT->BSRRH = AD_OS0_PIN
#define AD_OS0_1()					AD_OS0_GPIO_PORT->BSRRL = AD_OS0_PIN

#define AD_OS1_0()					AD_OS1_GPIO_PORT->BSRRH = AD_OS1_PIN
#define AD_OS1_1()					AD_OS1_GPIO_PORT->BSRRL = AD_OS1_PIN

#define AD_OS2_0()					AD_OS2_GPIO_PORT->BSRRH = AD_OS2_PIN
#define AD_OS2_1()					AD_OS2_GPIO_PORT->BSRRL = AD_OS2_PIN

#define BUSY_IS_LOW()				(GPIO_ReadInputDataBit(AD_BUSY_GPIO_PORT,AD_BUSY_PIN) == Bit_RESET)


/* AD数据采集缓冲区 */


/* 供外部调用的函数声明 */
void ad7606_Reset(void);
void ad7606_StartConv(void);
void ad7606_SetOS(uint8_t _ucMode);
void bsp_InitAD7606(void);
void ad7606_StartRecord(void);
void ad7606_StopRecord(void);

 

uint16_t ADRED_AD7606();

//uint16_t _ulFreq=2048;  //采样频率HZ


#endif


