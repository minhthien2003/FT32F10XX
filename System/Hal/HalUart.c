/**
 * @file		HalUART.c
 * @brief		UART Hal Layer
 * @author		Nguyen Minh Thien  (minhthien.ng)
 */

#include "HalUART.h"
#include "FT32F10x_usart.h"
#include "FT32F10x_rcc.h"


/***************************************************************************************************
 * [Constant & Variable Declarations]
 **************************************************************************************************/

void USART1_IRQHandler(void);
static void _Handler(e_UART_Channel ch);




static USART_TypeDef* const UART_INSTANCE[] = {
	USART1, USART2,
};

static HUART CONFIG[UART_CH_NUM];





void HalUART_Init(HUART* pCfg)
{
    USART_InitTypeDef USART_InitStructure;
    
    e_UART_Channel eCH = pCfg->channel;

    if (eCH >= UART_CH_NUM)
    {
        return;
    }

    memcpy(&CONFIG[eCH], pCfg, sizeof(HUART)); // Copy Init Data into loopkup table


    if (UART_INSTANCE[pCfg->channel] == USART1)
    {
        RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1, ENABLE); 
    }

    if (UART_INSTANCE[pCfg->channel] == USART2)
    {
        RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART2, ENABLE); 
    }
    

    USART_InitStructure.USART_BaudRate = pCfg->baudrate;
    USART_InitStructure.USART_WordLength = USART_WordLength_8b;
    USART_InitStructure.USART_StopBits = USART_StopBits_1;
    USART_InitStructure.USART_Parity = USART_Parity_No;
    USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;

    USART_Init(UART_INSTANCE[pCfg->channel], &USART_InitStructure);
    /* Enable USARTy Receive and Transmit interrupts */
    USART_ITConfig(UART_INSTANCE[pCfg->channel], USART_IT_RXNE, ENABLE);
    USART_ITConfig(UART_INSTANCE[pCfg->channel], USART_IT_TXE, ENABLE);
    /*Enable*/
    USART_Cmd(UART_INSTANCE[pCfg->channel], ENABLE);

    
}


void GPIOUartInit();
{
    
}

void USART1_IRQHandler(void)
{
	_Handler(UART_CH1);
}

static void _Handler(e_UART_Channel ch)
{
    //Check Tx, Rx
    //CallBack
    // if (CONFIG[ch].irq_cb_rx)
    // {
    //     CONFIG[ch].irq_cb_rx();
    // }
    
}

void _Tx_Handler(void)
{

	//while (CommTx.Qout != CommTx.Qin)
	if (CommTx.Qout != CommTx.Qin)
	{
		//DBG_PRINTF("%02X ", CommTx.buffer[CommTx.Qout]);
		HalUART_SendData(UART_CH_BLE, CommTx.buffer[CommTx.Qout]);
		CommTx.Qout = ((CommTx.Qout + 1) % MAX_SCUBE_LENGTH);
	}
	else
	{
		HalUART_DisableIRQ(UART_CH_BLE, UART_IRQ_TX);
	}

}

PRIVATE void _Rx_Handler(void)
{
	CommRx.buffer[CommRx.Qin] = HalUART_RecvData(UART_CH_BLE);
	CommRx.Qin = ((CommRx.Qin + 1) % MAX_SCUBE_LENGTH);

}

