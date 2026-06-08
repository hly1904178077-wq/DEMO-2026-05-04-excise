/*****************************************************
* File      		:	ad7606.c
* Brief		       :        AD7606
* Date           Author        Version
* 2025-12-06     sgy           V1.0
//////////////////////////////////////////////////////////////////////////////////	
* 硬件链接  AD_CS_CLK —— PD7   
            AD_RESET ——  PD5
            AD_CONVST —— PD12 ----PWM波输入
            AD_RANGE ——  PC8

            AD_OS0 ——    PD2
            AD_OS1 ——    PD3
            AD_OS2 ——    PD4
******************************************************/
#include "ad7606.h"
#include "spi.h"

void bsp_InitAD7606(void)
{
	GPIO_InitTypeDef  GPIO_InitStructure;

        //////////AD_CS_CLK —— PD7    ///////////////////////////片选线
        //////////AD_RESET ——  PD5 ///////////////////////////
        ///////// AD_CONVST —— PD12 ----PWM波输入
        //////////AD_RANGE ——  PC8//////////////////////////
        //////////AD_OS0 ——    PD2 /////////////////////////
        //////////AD_OS1 ——    PD3/////////////////////////
        //////////AD_OS2 ——    PD4////////////////////////
        
        RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOC, ENABLE); //使能GPIOC时钟
        RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOD, ENABLE); //使能GPIOD时钟
	
        GPIO_InitStructure.GPIO_Pin = AD_RANGE_PIN;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;//普通输出模式
        GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;//推挽输出
        GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;//100MHz
        GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;  // 无上下拉
        /////////初始化GPIOC//////////////////////////////////////
        GPIO_Init(GPIOC, &GPIO_InitStructure);
        
        GPIO_InitStructure.GPIO_Pin = AD_CS_PIN |AD_RESET_PIN|AD_OS0_PIN|AD_OS1_PIN|AD_OS2_PIN;
        GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;       // 输出模式
        GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;      // 推挽输出
        GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;  // 输出速度
        GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;      // 无上下拉电阻
        /////////初始化GPIOD//////////////////////////////////////
        GPIO_Init(GPIOD, &GPIO_InitStructure);
    
	/* 设置过采样模式 */
	ad7606_SetOS(0);

	ad7606_Reset();				/* 硬件复位复AD7606 */
	
        ////CONVST脚为PWM波////////////////
	//AD_CONVST_HIGH();			/* CONVST脚设置为高电平 */
	//AD_RANGE_10V();
        
        AD_RANGE_5V();

}

void ad7606_Reset(void)
{
	/* AD7606是高电平复位，要求最小脉宽50ns */
	
	AD_RESET_LOW();
	
	AD_RESET_HIGH();
	AD_RESET_HIGH();
	AD_RESET_HIGH();
	AD_RESET_HIGH();
	
	AD_RESET_HIGH();
	AD_RESET_HIGH();
	AD_RESET_HIGH();
	AD_RESET_HIGH();

	
	AD_RESET_LOW();
	AD_RESET_LOW();
	AD_RESET_LOW();
}

//*********************************************************************************************************
//*	函 数 名: ad7606_SetOS
//*	功能说明: 设置过采样模式（数字滤波，硬件求平均值)
//*	形    参：_ucMode : 0-6  0表示无过采样，1表示2倍，2表示4倍，3表示8倍，4表示16倍
//*				5表示32倍，6表示64倍
//*	返 回 值: 无
//*********************************************************************************************************
//*/
void ad7606_SetOS(uint8_t _ucMode)
{
	if (_ucMode == 1)
	{
		AD_OS2_0();
		AD_OS1_0();
		AD_OS0_1();
	}
	else if (_ucMode == 2)
	{
		AD_OS2_0();
		AD_OS1_1();
		AD_OS0_0();
	}
	else if (_ucMode == 3)
	{
		AD_OS2_0();
		AD_OS1_1();
		AD_OS0_1();
	}
	else if (_ucMode == 4)
	{
		AD_OS2_1();
		AD_OS1_0();
		AD_OS0_0();
	}
	else if (_ucMode == 5)
	{
		AD_OS2_1();
		AD_OS1_0();
		AD_OS0_1();
	}
	else if (_ucMode == 6)
	{
		AD_OS2_1();
		AD_OS1_1();
		AD_OS0_0();
	}
	else	/* 按0处理 */
	{
		AD_OS2_0();
		AD_OS1_0();
		AD_OS0_0();
	}
}

///*
//*********************************************************************************************************
//*	函 数 名: ad7606_StartConv
//*	功能说明: 启动AD7606的ADC转换
//*	形    参：无
//*	返 回 值: 无
//*********************************************************************************************************
//*/
void ad7606_StartConv(void)
{
	/* 上升沿开始转换，低电平持续时间至少25ns  */
	AD_CONVST_LOW();
	AD_CONVST_LOW();
	AD_CONVST_LOW();	/* 连续执行2次，低电平约50ns */
	AD_CONVST_LOW();
	AD_CONVST_LOW();
	AD_CONVST_LOW();
	AD_CONVST_LOW();
	AD_CONVST_LOW();
	AD_CONVST_LOW();
	

	
	AD_CONVST_HIGH();
}
//只需要通过这个函数得到adc的数据就可以
//硬件spi方式读取
uint16_t ADRED_AD7606(){

	uint16_t data;

        //CS引脚拉低，表示进入SPI通信阶段，在此期间不再进行新一轮的数据传输
	AD_CS_LOW(); 
	data=SPI1_ReadWriteByte(0xff);
        //CS引脚拉高，表示可以再次进行SPI通信
	AD_CS_HIGH();

	return data;
        
}


