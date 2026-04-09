/**
 * @file		HalUART.h
 * @brief		UART Hal Layer
 * @author		Nguyen Minh Thien  (minhthien.ng)
 */

#ifndef _HAL_UART_H_
#define _HAL_UART_H_

#include <stdint.h>
#include "FT32F10x.h"

/***************************************************************************************************
 * [Enumeration & Type Declarations]
 **************************************************************************************************/
typedef void (*UartCb)(void);

typedef enum
{
	UART_CH1 = 0,
	UART_CH2,
	UART_CH_NUM
} e_UART_Channel;

typedef enum
{
	UART_IRQ_TX = 0,
	UART_IRQ_RX,
	UART_IRQ_TX_IDLE,
} en_UART_IRQ_Type;

typedef struct
{
	e_UART_Channel	channel;
	uint32_t		baudrate;
	UartCb			irq_cb_tx;		// callback
	UartCb			irq_cb_rx;		// callback
}HUART;


typedef struct
{
	GPIO_TypeDef* txPort;
	uint16_t u16TxPin;
	GPIO_TypeDef* rxPort;
	uint16_t u16RxPin;
}UARTPin;




/***************************************************************************************************
 * [Function Declaration]
 **************************************************************************************************/
void		HalUART_Init(HUART* pCfg);
void		HalUART_EnableIRQ(e_UART_Channel id, en_UART_IRQ_Type irqType);
void		HalUART_DisableIRQ(e_UART_Channel id, en_UART_IRQ_Type irqType);
void		HalUART_SendData(e_UART_Channel id, uint16_t data);
uint16_t	HalUART_RecvData(e_UART_Channel id);
void		HalUART_Putc(e_UART_Channel id, uint8_t data);




#endif
