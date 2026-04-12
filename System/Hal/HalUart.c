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


#define UART1_PORT      GPIOA
#define UART2_PORT      GPIOA
#define UART1_RX_PIN    GPIO_Pin_3
#define UART1_TX_PIN    GPIO_Pin_2
#define UART2_RX_PIN    GPIO_Pin_10
#define UART2_TX_PIN    GPIO_Pin_9



static USART_TypeDef* const UART_INSTANCE[] = {
	USART1, USART2,
};

static HUART CONFIG[UART_ID_MAX_NUM];




/*Function defination*/
static void HalGPIOUartInit(USART_TypeDef* pUart);
void USART1_IRQHandler(void);
static void _Handler(e_UART_ID ID);



static void HalGPIOUartInit(USART_TypeDef* pUart)
{
    GPIO_InitTypeDef GPIO_InitStructure;


    if (pUart == USART1)
	{
        /* Configure USARTy Rx as input floating */
        GPIO_InitStructure.GPIO_Pin = UART1_RX_PIN;
        GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
        GPIO_Init(UART1_PORT, &GPIO_InitStructure);

        /* Configure USARTy Tx as alternate function push-pull */
        GPIO_InitStructure.GPIO_Pin = UART1_TX_PIN;
        GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
        GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
        GPIO_Init(UART1_PORT, &GPIO_InitStructure);
	}
    else if (pUart == USART2)
    {
        /* Configure USARTy Rx as input floating */
        GPIO_InitStructure.GPIO_Pin = UART2_RX_PIN;
        GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
        GPIO_Init(UART2_PORT, &GPIO_InitStructure);

        /* Configure USARTy Tx as alternate function push-pull */
        GPIO_InitStructure.GPIO_Pin = UART2_TX_PIN;
        GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
        GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
        GPIO_Init(UART2_PORT, &GPIO_InitStructure);
    }
    
}



void HalUART_Init(HUART* pCfg)
{
    USART_InitTypeDef USART_InitStructure;
    
    e_UART_ID uID = pCfg->ID;

    if (uID >= UART_ID_MAX_NUM)
    {
        return;
    }

    memcpy(&CONFIG[uID], pCfg, sizeof(HUART)); // Copy Init Data into loopkup table

    HalGPIOUartInit(UART_INSTANCE[uID]); //GPIO UART Init

    //Init Clock
    if (UART_INSTANCE[uID] == USART1)
    {
        RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1, ENABLE); 
    }

    if (UART_INSTANCE[uID] == USART2)
    {
        RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART2, ENABLE); 
    }
    

    USART_InitStructure.USART_BaudRate = pCfg->baudrate;
    USART_InitStructure.USART_WordLength = USART_WordLength_8b;
    USART_InitStructure.USART_StopBits = USART_StopBits_1;
    USART_InitStructure.USART_Parity = USART_Parity_No;
    USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;

    USART_Init(UART_INSTANCE[uID], &USART_InitStructure);


    /* NVIC setting */

    if ((CONFIG[uID].cb_tx) || (CONFIG[uID].cb_rx))
    {
        IRQn_Type IRQNum;

        switch (uID)
		{
		case UART_ID1:	IRQNum = USART1_IRQn;		break;
		case UART_ID2:	IRQNum = USART2_IRQn;		break;
		default:		return;
		}


        NVIC_ClearPendingIRQ(IRQNum);
		//NVIC_SetPriority(irqNum, 3);
		NVIC_EnableIRQ(IRQNum);
        /* Enable USARTx Receive and Transmit interrupts */
        USART_ITConfig(UART_INSTANCE[uID], USART_IT_RXNE, ENABLE);
        USART_ITConfig(UART_INSTANCE[uID], USART_IT_TXE, ENABLE);

    }

    /*Enable*/
    USART_Cmd(UART_INSTANCE[uID], ENABLE); 
}



void HalUART_EnableIRQ(e_UART_ID ID, e_UART_IRQ_Type irqType)
{
	USART_TypeDef* pUART = UART_INSTANCE[ID];

	switch (irqType)
	{
	case UART_IRQ_TX:		USART_ITConfig(pUART, USART_IT_TXE,  ENABLE);	break;
	case UART_IRQ_RX:		USART_ITConfig(pUART, USART_IT_RXNE, ENABLE);	break;
	default:	break;
	}
}

void HalUART_DisableIRQ(e_UART_ID ID, e_UART_IRQ_Type irqType)
{
	USART_TypeDef* pUART = UART_INSTANCE[ID];

	switch (irqType)
	{
	case UART_IRQ_TX:		USART_ITConfig(pUART, USART_IT_TXE,  DISABLE);	break;
	case UART_IRQ_RX:		USART_ITConfig(pUART, USART_IT_RXNE, DISABLE);	break;
	default:	break;
	}
}





void HalUART_SendData(e_UART_ID uID, uint16_t data)
{
	USART_SendData(UART_INSTANCE[uID], data);
}

uint16_t HalUART_RecvData(e_UART_ID uID)
{
	return USART_ReceiveData(UART_INSTANCE[uID]);
}




void USART1_IRQHandler(void)
{
	_Handler(UART_ID1);
}

void USART2_IRQHandler(void)
{
	_Handler(UART_ID1);
}

static void _Handler(e_UART_ID uID)
{
    if(USART_GetITStatus(UART_INSTANCE[uID], USART_IT_RXNE) != RESET)
    {
        if (CONFIG[uID].cb_rx)
        {
            CONFIG[uID].cb_rx();
        }
        
    }
  
    if(USART_GetITStatus(UART_INSTANCE[uID], USART_IT_TXE) != RESET)
    {   
        if (CONFIG[uID].cb_tx)
        {
            CONFIG[uID].cb_tx();
        }
        
    }
    
}
