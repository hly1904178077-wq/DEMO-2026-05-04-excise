#ifndef __FIBER_ALGORITHM_H
#define __FIBER_ALGORITHM_H

#include <stdint.h> // 使用标准的整型定义

// 1. 算法结果账本结构体（对外公开，主循环、Modbus 文件都需要读它）
typedef struct {
    float average_High_Voltage; // 有效平均高电压 
    float average_Low_Voltage;  // 有效平均低电压
    float instant_impurity;     // 瞬时含杂率 
    float total_impurity;       // 累积含杂率
} AlgoResult_t;

void obtain_two_effective_voltage_Function(uint16_t ad_value);
void Fiber_Calc_Instant_Impurity(void);
void Fiber_Calc_Instant_Impurity(void);
AlgoResult_t Fiber_Get_Result(void);
void Modbus_Send_AlgoResult(void);
#endif