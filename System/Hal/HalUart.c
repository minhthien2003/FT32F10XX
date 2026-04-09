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

static UARTPin UART_PIN[] = 
{
    {GPIOB, GPIO_Pin_2, GPIOB, GPIO_Pin_3},
};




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

#if 0

void HalUART_SendData(en_UART_Channel ch, uint16_t data)
{
	UART_SendByte(UART_INSTANCE[ch], data);
}

uint16_t HalUART_RecvData(en_UART_Channel ch)
{
	return UART_ReceiveByte(UART_INSTANCE[ch]);
}


void USARTy_IRQHandler(void)
{
  if(USART_GetITStatus(USARTy, USART_IT_RXNE) != RESET)
  {
    /* Read one byte from the receive data register */
    RxBuffer1[RxCounter1++] = USART_ReceiveData(USARTy);

    if(RxCounter1 == NbrOfDataToRead1)
    {
      /* Disable the USARTy Receive interrupt */
      USART_ITConfig(USARTy, USART_IT_RXNE, DISABLE);
    }
  }
  
  if(USART_GetITStatus(USARTy, USART_IT_TXE) != RESET)
  {   
    /* Write one byte to the transmit data register */
    USART_SendData(USARTy, TxBuffer1[TxCounter1++]);

    if(TxCounter1 == NbrOfDataToTransfer1)
    {
      /* Disable the USARTy Transmit interrupt */
      USART_ITConfig(USARTy, USART_IT_TXE, DISABLE);
    }    
  }
}


typedef struct
{
	UINT8	buffer[MAX_LENGTH];
	UINT16	Qin, Qout;
}queue;
queue		CommRx;
queue		CommTx;


//======================
//	Interrupt
//===================
 void _Tx_Handler(void)
{
#if defined UART_CH_BLE
	//while (CommTx.Qout != CommTx.Qin)
	if (CommTx.Qout != CommTx.Qin)
	{
		//DBG_PRINTF("%02X ", CommTx.buffer[CommTx.Qout]);
		HalUART_SendData(UART_CH_BLE, CommTx.buffer[CommTx.Qout]);
		CommTx.Qout = ((CommTx.Qout + 1) % MAX_LENGTH);
	}
	else
	{
		HalUART_DisableIRQ(UART_CH_BLE, UART_IRQ_TX);
	}
#endif
}

 void _Rx_Handler(void)
{
#if defined UART_CH_BLE
	CommRx.buffer[CommRx.Qin] = HalUART_RecvData(UART_CH_BLE);
	CommRx.Qin = ((CommRx.Qin + 1) % MAX_LENGTH);
#endif
}


#endif

