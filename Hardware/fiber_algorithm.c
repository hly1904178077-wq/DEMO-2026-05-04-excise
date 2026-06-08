/*****************************************************
* File            :	fiber_algorithm.c
* Brief           :	双波长信号分离与含杂率核心算法
* Version         :	hly&&V1.0 
******************************************************/
#include "fiber_algorithm.h"
#include <stm32f4xx.h>
#include <math.h>
#include <usart.h>
#include "main.h"
u8 rs485buf[17];
u8 key;
u16 i;
// 先定义好数据结构，然后想函数逻辑。后续可以补充结构体成员。
// 1. 内部数据结构体定义（内存对齐不要忘记了）
typedef struct {   
    uint32_t voltageHigh_available_all;//高电压有效总数
    uint32_t voltageLow_available_all;//低电压有效总数
    uint16_t voltage_value_available_count; // 有效数据个数
    uint16_t voltageHigh_value; //高电压数据
    uint16_t voltageLow_value; //低电压数据
    uint16_t voltage_data_count;// 数据个数
} AlgoData_t;
// 2. 修正参数结构体
typedef struct {
    float factor_T;  // 全局光学-重量修正常数 T 
}AlgoConfig_t;

// 配置参数初始化，默认 T=1.0
static AlgoConfig_t static_Config = {1.0f};
//4.配置静态变量结构体
static AlgoData_t  static_Data = {0}; //初始化结构体
static AlgoResult_t static_Result = {0}; 
// 历史双精度大总账本
static double static_Sum_V_Cotton = 0.0;   
static double static_Sum_V_Impurity = 0.0;
// ==========================================
// 5.调试开关： 开启极限峰值捕获，专测空载最高值。
// ==========================================
#define DEBUG_MODE 1  

#if DEBUG_MODE
static uint16_t debug_low_max = 0;   //  低电压空载最值
static uint16_t debug_high_max = 0;  //  高电压空载最值
static uint32_t debug_count = 0;     // 跑满 5 秒的全局计步器
#endif
//6.声明函数
void obtain_two_effective_voltage_Function(uint16_t ad_value);
void Fiber_Calc_Instant_Impurity(void);
void Fiber_Calc_Total_Impurity(void);
AlgoResult_t Fiber_Get_Result(void);
void Modbus_Send_AlgoResult(void);
/* =========================================================
 * 1.函数功能：分离双波长电压值，并且得出有效值电压
 * 输入：uint16_t ad_value，adc当中的原始数据
 * 输出：无输出
 * ========================================================= */
void obtain_two_effective_voltage_Function(uint16_t ad_value) 
{    
    // 1. 判断高电压和低电压，双波长分离
  if((static_Data.voltage_data_count & 0x01) == 0)
  {
      static_Data.voltageLow_value= ad_value;
      #if DEBUG_MODE
        // 只留下最大值空载，方便后续过滤
        if(static_Data.voltageLow_value > debug_low_max) 
        {
            debug_low_max = static_Data.voltageLow_value;
        }
     #endif  
  }
  else
  {
    static_Data.voltageHigh_value=ad_value;
    #if DEBUG_MODE
        // 只留下最大值空载，方便后续过滤
        if(static_Data.voltageHigh_value > debug_high_max) 
        {
            debug_high_max = static_Data.voltageHigh_value;
        }      
  
        // 凑齐一对后，统一记数
        debug_count++;        
        // 跑满 50000 对数据（在 10kHz 频率下刚好跑满 5 秒钟）
        if(debug_count == 50000) 
        {          
            __NOP(); //停止，挂仿真器看数值debug_high_max和debug_low_max，调试完设置DEBUG_MODE 0 
        }
        #endif 
  }
   //2.过滤空载,提取有效值.
  if((static_Data.voltage_data_count & 0x01) == 1)
  {
      if (static_Data.voltageHigh_value>static_Data.voltageLow_value)
      {
        if(static_Data.voltageHigh_value>0&&static_Data.voltageHigh_value<32768
              &&static_Data.voltageLow_value>0&&static_Data.voltageLow_value<32768)
              {              
                static_Data.voltage_value_available_count++;
                static_Data.voltageHigh_available_all+= static_Data.voltageHigh_value;
                static_Data.voltageLow_available_all+=static_Data.voltageLow_value;           
              }   
        }             
   }    
      static_Data.voltage_data_count++;
      //1s发送一次数据
      if (static_Data.voltage_data_count>=20000)
      {
              if (static_Data.voltage_value_available_count>0)//防止分母为0
              {
              static_Result.average_High_Voltage=(float)static_Data.voltageHigh_available_all/static_Data.voltage_value_available_count;
              static_Result.average_Low_Voltage=(float)static_Data.voltageLow_available_all/static_Data.voltage_value_available_count;
              //传入计算瞬时含杂率的公式当中
              Fiber_Calc_Instant_Impurity();
              }              
              else 
              {
                //如果没有有效值，就直接发0
                static_Result.average_High_Voltage=0.0f;
                static_Result.average_Low_Voltage=0.0f;
              }              
                flag_can_send=1;
               //数据清零等待下一波1s的数据
                static_Data.voltage_value_available_count = 0; 
                static_Data.voltageHigh_available_all = 0;
                static_Data.voltageLow_available_all = 0;
                static_Data.voltage_data_count = 0;
      }
}
/*================================================================================================================
* 2.函数功能：计算瞬时含杂率（根据void obtain_two_effective_voltage_Function(uint16_t ad_value函数当中的两个有效电压值）
*输入：无输入
*输出：无输出
* ============================================================================================================*/
void Fiber_Calc_Instant_Impurity(void)
{
   //定义四个变量存放高低电压值，k值和含杂率
    float raw_v1_high = static_Result.average_High_Voltage; 
    float raw_v2_low  = static_Result.average_Low_Voltage;  
    float k_ratio = 0.0f;
    float impurity_percent = 0.0f;
    // 避免高电压当分母为0。
    if (raw_v1_high > 0.1f) 
    {
        k_ratio = raw_v2_low / raw_v1_high;        
        // 代入含杂率和k的函数模型
        float denominator = -15.273116f * k_ratio + 1.388942f;
        // 4. 第二次防崩溃检查：分母绝对不能为 0
        if (denominator > 0.0001f || denominator < -0.0001f)
        {
            float afa = (26.985409f / denominator) + 3.676826f;
            impurity_percent = afa * 100.0f; // 放大为百分比
        }        
        //含杂率阈值设置
        if (impurity_percent < 0.0f) 
        {
            impurity_percent = 0.0f;
        }
        else if (impurity_percent > 100.0f) 
        {
            impurity_percent = 100.0f;
        }
    }
    // 得出最终结果
    static_Result.instant_impurity = impurity_percent;
    Fiber_Calc_Total_Impurity();
}
/*===================================================================
* 3.函数功能：计算累积含杂率
*输入：无参数
*输出：无参数
*===================================================================*/ 
void Fiber_Calc_Total_Impurity(void)
{
    float u1 = static_Result.average_High_Voltage;
    float u2 = static_Result.average_Low_Voltage;
    uint16_t current_count = static_Data.voltage_value_available_count;
    if (current_count > 0)
    {
        float Ui = (u1 + u2) / 2.0f; // 单次事件平均电压
        float a_i = static_Result.instant_impurity / 100.0f; // 还原成比例小数
        
        float v_cotton_i = 0.0f;
        float v_impurity_i = 0.0f;
        
        // 三段式分类定理逻辑
        if (a_i < 0.10f) {
            v_cotton_i = Ui;
            v_impurity_i = 0.0f;
        } 
        else if (a_i > 0.90f) {
            v_cotton_i = 0.0f;
            v_impurity_i = Ui;
        } 
        else {
            v_cotton_i = Ui * (1.0f - a_i);
            v_impurity_i = Ui * a_i;
        }        
       // 积分并存入双精度历史总账本 (加上 double 强转)
        static_Sum_V_Cotton   += (double)(v_cotton_i * current_count);
        static_Sum_V_Impurity += (double)(v_impurity_i * current_count);
        
        // 引入全局修正常数 T (加上 double 强转)
        double denominator = (static_Sum_V_Cotton * (double)static_Config.factor_T) + static_Sum_V_Impurity;
        if (denominator > 0.0001) 
        {
            static_Result.total_impurity = (float)((static_Sum_V_Impurity / denominator) * 100.0);            
        }
    }
}
/*===================================================================
* 4.函数功能：编译器会自动把结构体内容复制一份给调用者
*输入：无参数
*输出static_Result结构体
*===================================================================*/
AlgoResult_t Fiber_Get_Result(void)
{
    return static_Result; 
}
// =========================================================
//5.函数功能：将结构体的 4 个参数结果打包为 Modbus RTU 03功能码响应帧并发送
//输入：无输入
//输出：无输出
// =========================================================
void Modbus_Send_AlgoResult(void)
{    
    // 1. 调用搬运工函数
    AlgoResult_t result = Fiber_Get_Result(); 
    // 2. 强制转换
    uint16_t reg_high_volt = (uint16_t)(result.average_High_Voltage * 100.0f);
    uint16_t reg_low_volt  = (uint16_t)(result.average_Low_Voltage * 100.0f);
    uint16_t reg_inst_imp  = (uint16_t)(result.instant_impurity * 100.0f);
    uint16_t reg_total_imp = (uint16_t)(result.total_impurity * 100.0f);
    // 3. 按照 Modbus RTU 标准协议进行封包 (共 13 字节)
    rs485buf[0] = 0x01; // 从机设备地址
    rs485buf[1] = 0x03; // 功能码
    rs485buf[2] = 0x08; // 数据区字节总数
    // 寄存器 1：高电压
    rs485buf[3] = (reg_high_volt >> 8) & 0xFF; 
    rs485buf[4] = reg_high_volt & 0xFF;        
    // 寄存器 2：低电压
    rs485buf[5] = (reg_low_volt >> 8) & 0xFF;
    rs485buf[6] = reg_low_volt & 0xFF;
    // 寄存器 3：瞬时含杂率
    rs485buf[7] = (reg_inst_imp >> 8) & 0xFF;
    rs485buf[8] = reg_inst_imp & 0xFF;
    // 寄存器 4：累积含杂率
    rs485buf[9] = (reg_total_imp >> 8) & 0xFF;
    rs485buf[10]= reg_total_imp & 0xFF;
    // 4. 计算 CRC 校验码
    uint16_t crc_value = Modbus_CRC16(rs485buf, 11);  
    // 5. 填入 CRC (保持低位在前，高位在后)
    rs485buf[11] = crc_value & 0xFF;         // CRC 低字节
    rs485buf[12] = (crc_value >> 8) & 0xFF;  // CRC 高字节    
    // 6. 呼叫底层驱动发送
    UART2_SendData(rs485buf, 13);
}