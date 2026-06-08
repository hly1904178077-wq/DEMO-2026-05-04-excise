#ifndef __USART_H
#define __USART_H

#include <stm32f4xx.h>
#include <sys.h>


void Uart1_init(uint32_t baudrate);
void SendChar_USART1(u8 t);


void UART2_RS485_Init(uint32_t baudrate);
void UART2_SendData(uint8_t *data, uint16_t len);	

u16  Modbus_CRC16( u8 *puchMsg, u16 usDataLen );

#endif

