#include "pwm.h"
#include "usart.h"
 
 

void TIM8_GPIO_Config(void) {

    GPIO_InitTypeDef GPIO_InitStruct;

    // 使能 GPIOC 时钟
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOC, ENABLE);

    // 配置 PC6（TIM8_CH1）和 PC7（TIM8_CH2）为复用功能
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_6 | GPIO_Pin_7;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF;       // 复用模式
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_100MHz; // 高速模式
    GPIO_InitStruct.GPIO_OType = GPIO_OType_PP;     // 推挽输出
    GPIO_InitStruct.GPIO_PuPd = GPIO_PuPd_NOPULL;   // 无上下拉
    GPIO_Init(GPIOC, &GPIO_InitStruct);

    // 映射 PC6 到 TIM8_CH1，PC7 到 TIM8_CH2
    GPIO_PinAFConfig(GPIOC, GPIO_PinSource6, GPIO_AF_TIM8);
    GPIO_PinAFConfig(GPIOC, GPIO_PinSource7, GPIO_AF_TIM8);
}

void TIM8_Init(void) 
{
    TIM_TimeBaseInitTypeDef TIM_TimeBaseStruct;
    TIM_OCInitTypeDef TIM_OCInitStruct;

    // 使能 TIM8 时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM8, ENABLE);

    // TIM8 时基配置
    TIM_TimeBaseStruct.TIM_Prescaler = 167;            // 分频至 1MHz（168MHz / 168）
    TIM_TimeBaseStruct.TIM_Period = 99;                // 自动重装载值（100 个计数周期）
    TIM_TimeBaseStruct.TIM_CounterMode = TIM_CounterMode_Up;
    TIM_TimeBaseStruct.TIM_ClockDivision = TIM_CKD_DIV1;
    TIM_TimeBaseStruct.TIM_RepetitionCounter = 0;      // 高级定时器特有参数
    TIM_TimeBaseInit(TIM8, &TIM_TimeBaseStruct);

    // PWM 模式配置（通道1）
    TIM_OCInitStruct.TIM_OCMode = TIM_OCMode_PWM1;     // PWM 模式1
    TIM_OCInitStruct.TIM_OutputState = TIM_OutputState_Enable;
    TIM_OCInitStruct.TIM_OutputNState = TIM_OutputNState_Disable; // 禁用互补通道
    TIM_OCInitStruct.TIM_Pulse = 50;                   // 初始占空比 50%（50/100）
    TIM_OCInitStruct.TIM_OCPolarity = TIM_OCPolarity_High;
    TIM_OCInitStruct.TIM_OCNPolarity = TIM_OCNPolarity_High;
    TIM_OCInitStruct.TIM_OCIdleState = TIM_OCIdleState_Reset;
    TIM_OCInitStruct.TIM_OCNIdleState = TIM_OCNIdleState_Reset;
    TIM_OC1Init(TIM8, &TIM_OCInitStruct);
    TIM_OC1PreloadConfig(TIM8, TIM_OCPreload_Enable);  // 使能预装载

    // PWM 模式配置（通道2）
    TIM_OC2Init(TIM8, &TIM_OCInitStruct);
    TIM_OC2PreloadConfig(TIM8, TIM_OCPreload_Enable);

    // 启动 TIM8 并使能主输出（高级定时器必须开启 MOE）
    TIM_CtrlPWMOutputs(TIM8, ENABLE);                  // 关键！
    TIM_Cmd(TIM8, ENABLE);
  

}
