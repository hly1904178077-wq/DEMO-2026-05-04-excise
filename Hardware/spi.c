/*****************************************************
* File      		:	ad7606.c
* Brief		       :        AD7606
* Date           Author        Version
* 2024-04-28     sgy           V1.0
//////////////////////////////////////////////////////////////////////////////////	
* 硬件链接  SCK —— PB3
            MISO —— PB4
******************************************************/
#include "spi.h"

////////////////////////////////////////////////////////////////////////////////// 	 
//以下是SPI模块的初始化代码，配置成主机模式 						  
//SPI口初始化
//这里针是对SPI1的初始化
////PB3***SCK
////PB4***MISO
////PB5***MOSI
//这个三根线是不需要变动的
/*****************************************************************************************
*CS (Chip Select) ：片选信号线。由主机控制，通常是低电平有效。用于选中总线上的特定从机设备，拉低表示开始通信。
*SCK (Serial Clock)：串行时钟线。由主机产生，用于同步主机和从机之间的数据传输节拍。
*MOSI (Master Output Slave Input)：主出从入数据线。主机通过这条线向从机发送数据。
*MISO (Master Input Slave Output)：主入从出数据线。从机通过这条线向主机返回数据。
*面试官深挖：“如果总线挂了 3 个 SPI 设备，需要几根线？”
*你的回答：“需要 6 根线。因为 SCK、MOSI、MISO 是三个设备共用的（3根），
但为了区分这 3 个设备，主机需要额外引出 3 个独立的普通 GPIO 作为各自的 CS 线（3根）。
想跟谁说话，就拉低谁的 CS 线，同时保证另外两个的 CS 是高电平。”
***********************************************************************************/
void SPI1_Init(void)
{	 
    GPIO_InitTypeDef  GPIO_InitStructure;
    SPI_InitTypeDef  SPI_InitStructure;
	
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB, ENABLE);//使能GPIOB时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_SPI1, ENABLE);//使能SPI1时钟
 
    //GPIOB3,4,5初始化设置
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_3|GPIO_Pin_4|GPIO_Pin_5;//PB3~5复用功能输出	
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;//复用功能
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;//推挽输出
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;//100MHz
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;//上拉
    GPIO_Init(GPIOB, &GPIO_InitStructure);//初始化
	
    GPIO_PinAFConfig(GPIOB,GPIO_PinSource3,GPIO_AF_SPI1); //PB3复用为 SPI1
    GPIO_PinAFConfig(GPIOB,GPIO_PinSource4,GPIO_AF_SPI1); //PB4复用为 SPI1
    GPIO_PinAFConfig(GPIOB,GPIO_PinSource5,GPIO_AF_SPI1); //PB5复用为 SPI1
 
    //这里只针对SPI口初始化
    RCC_APB2PeriphResetCmd(RCC_APB2Periph_SPI1,ENABLE);//复位SPI1
    RCC_APB2PeriphResetCmd(RCC_APB2Periph_SPI1,DISABLE);//停止复位SPI1
    //“极性（CPOL）和相位（CPHA）是定义 SPI 时钟和数据同步方式的两个核心参数：
    //时钟极性 (CPOL - Clock Polarity)：决定了 SPI 总线在空闲状态（没有传输数据时）的电平高低。
    //CPOL=0 表示空闲时 SCK 为低电平；CPOL=1 表示空闲时 SCK 为高电平。
    //时钟相位 (CPHA - Clock Phase)：决定了数据是在时钟的第几个跳变沿被采
    //CPHA=0 表示在时钟的第一个跳变沿采样数据；CPHA=1 表示在时钟的第二个跳变沿采样数据。
   
    SPI_InitStructure.SPI_Direction = SPI_Direction_2Lines_FullDuplex;  //双线全双工（同时使用 MISO 和 MOSI）。
    //只要是单片机主动去读传感器（比如 AD7606），单片机永远是 Master。
    //除非你是用两块 STM32 互相通信，才有一个要做 Slave。	 	
    SPI_InitStructure.SPI_Mode = SPI_Mode_Master;	
    //因为 AD7606 是一个 16 位的 ADC，每次吐出的数据都是 16 位的，所以这里配成 16b 是正确的。
    // 大多数普通传感器（如 MPU6050 陀螺仪）是 8b 的。
    SPI_InitStructure.SPI_DataSize = SPI_DataSize_16b;		
    SPI_InitStructure.SPI_CPOL = SPI_CPOL_High;		
    SPI_InitStructure.SPI_CPHA = SPI_CPHA_1Edge;	
    //含义：用软件（普通 GPIO）来模拟控制 CS 片选引脚。
    //选择依据：强烈建议永远选 Soft。STM32 的硬件 NSS 非常死板，如果你要在一根 SPI 总线上挂载两个以上的设备，硬件 NSS 根本搞不定
   //像你的代码里自己用 AD_CS_LOW() 去拉低电平，就是非常标准且安全的做法。
    SPI_InitStructure.SPI_NSS = SPI_NSS_Soft;		
    //选择依据：单片机总线频率 ÷ 分频系数 ≤ 传感器支持的最大频率。
   //例如你的 STM32F4 如果主频是 168MHz，SPI1 挂在 APB2 总线上（通常是 84MHz）。
    //84MHz ÷ 64 = 1.3125 MHz。
   //只要这个速度不超过 AD7606 允许的极限（通常高达十几兆），通信就是稳定的。
    SPI_InitStructure.SPI_BaudRatePrescaler = SPI_BaudRatePrescaler_64;		
   // 含义：高位在前（Most Significant Bit）。比如发数字 5 (0b00000101)，先发最左边的 0。
   //选择依据：默认选 MSB。只有极少数的非主流芯片会要求 LSB 在前，除非通信失败，否则不用怀疑这项。
    SPI_InitStructure.SPI_FirstBit = SPI_FirstBit_MSB;	
    SPI_InitStructure.SPI_CRCPolynomial = 7;
    
    SPI_Init(SPI1, &SPI_InitStructure);  
    
    SPI_Cmd(SPI1, ENABLE); //使能SPI外设
    
    SPI1_ReadWriteByte(0xff);//启动传输		 
}   
//SPI1速度设置函数
//SPI速度=fAPB2/分频系数
//@ref SPI_BaudRate_Prescaler:SPI_BaudRatePrescaler_2~SPI_BaudRatePrescaler_256  
//fAPB2时钟一般为84Mhz：
void SPI1_SetSpeed(u8 SPI_BaudRatePrescaler)
{
        assert_param(IS_SPI_BAUDRATE_PRESCALER(SPI_BaudRatePrescaler));//判断有效性
	SPI1->CR1&=0XFFC7;//位3-5清零，用来设置波特率
	SPI1->CR1|=SPI_BaudRatePrescaler;	//设置SPI1速度 
	SPI_Cmd(SPI1,ENABLE); //使能SPI1
} 
//SPI1 读写一个字节
//TxData:要写入的字节
//返回值:读取到的字节
u16 SPI1_ReadWriteByte(u16 TxData)
{		 			 
 
  while (SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_TXE) == RESET){}//等待发送区空  
	
	SPI_I2S_SendData(SPI1, TxData); //通过外设SPIx发送一个byte  数据
     
		
  while (SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_RXNE) == RESET){} //等待接收完一个byte  
 
	return SPI_I2S_ReceiveData(SPI1); //返回通过SPIx最近接收的数据	
 		    
}







