/**
 * @file		HalUART.h
 * @brief		UART Hal Layer
 * @author		Nguyen Minh Thien  (minhthien.ng)
 */

#ifndef _HAL_UART_H_
#define _HAL_UART_H_

#include <stdint.h>
#include "FT32F10x.h"
#include "string.h"
/***************************************************************************************************
 * [Enumeration & Type Declarations]
 **************************************************************************************************/
typedef void (*UartCb)(void);

typedef enum
{
	UART_ID1 = 0,
	UART_ID2,
	UART_ID_MAX_NUM,
	
} e_UART_ID;

typedef enum
{
	UART_IRQ_TX = 0,
	UART_IRQ_RX,
	UART_IRQ_TX_IDLE,
} e_UART_IRQ_Type;


typedef struct
{
	e_UART_ID	ID;
	uint32_t	baudrate;
	UartCb		cb_tx;		// callback
	UartCb		cb_rx;		// callback
}HUART;





/***************************************************************************************************
 * [Function Declaration]
 **************************************************************************************************/

/*Call this init macro in main or any app file relative to UART, ex: LOG, Module Interface,...*/

 #define UART_CONFIG(UARTID,BAUDRATE,CB_TX,CB_RX)		do {	HUART config;	\
																memset(&config, 0x00, sizeof(HUART)); \
																config.ID = UARTID; \
																config.baudrate = BAUDRATE; \
																config.cb_tx = CB_TX; \
																config.cb_rx = CB_RX; \
																HalUART_Init(&config); \
													} while (0)




void HalUART_Init(HUART* pCfg);
void HalGPIOUartInit(USART_TypeDef* pUartPort);

void HalUART_EnableIRQ(e_UART_ID ID, e_UART_IRQ_Type irqType);
void HalUART_DisableIRQ(e_UART_ID ID, e_UART_IRQ_Type irqType);

void HalUART_SendData(e_UART_ID uID, uint16_t data);

uint16_t HalUART_RecvData(e_UART_ID uID);

#endif
