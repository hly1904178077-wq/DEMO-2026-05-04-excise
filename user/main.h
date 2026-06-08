#ifndef _MAIN_H_
#define _MAIN_H_ 

#include <stdint.h>

#ifdef   GLOBALS
#define  EXTERN
#else
#define EXTERN  extern
#endif


#define EPS 1e-7
#define uartReceivecount_Max 50

/////////程序指示灯//////////////////////
EXTERN uint16_t led_count; 


EXTERN uint32_t test_count;
EXTERN uint32_t send_count; 
EXTERN uint8_t uartReceivebuf[uartReceivecount_Max];
EXTERN uint8_t uartReceivecount;
EXTERN uint8_t flag_uarthmi_receive;
EXTERN uint8_t flag_sendCommand;

EXTERN uint8_t flag_can_send;
EXTERN uint32_t adc_count; 


EXTERN uint16_t ad_value;

EXTERN uint16_t voltageHigh_value[10000];
EXTERN uint16_t voltageLow_value[10000];

////////有效电压的计数值
EXTERN uint32_t voltage_value_available_count;
EXTERN uint32_t voltage_value_available_temp;

EXTERN uint32_t voltageHigh_all,voltageLow_all;
EXTERN uint32_t voltageHigh_all_temp,voltageLow_all_temp;

EXTERN uint16_t voltageHigh_value_filtered,voltageLow_value_filtered;
EXTERN uint16_t voltageHigh_value_filtered_temp,voltageLow_value_filtered_temp;

EXTERN float voltageHigh_actual,voltageLow_actual;

EXTERN float K_voltage_ratio;

EXTERN uint16_t m;

EXTERN uint16_t voltage_data[5000];
EXTERN uint16_t voltage_data_count;

#endif

