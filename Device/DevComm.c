/**
 * @file		DevComm.c
 * @brief		Device Layer
 * @author		Nguyen Minh Thien  (minhthien.ng)
 */

#include "DevComm.h"
#include "stdbool.h"

#define UART_ID_COMM        UART_ID1
#define UART_ID_BAUDRARE    115200
#define COMM_MAX_SIZE       64
#define MAX_UART_CB_NUM     1



/***************************************************************************************************
 * [Enumeration & Type Declarations]
 **************************************************************************************************/
typedef struct
{
	struct
	{
		uint8_t	data[COMM_MAX_SIZE];
		uint16_t	size;
	} tx;

	struct
	{
		uint8_t	data[COMM_MAX_SIZE];
		uint16_t	u16QueueIn;
	} rx;
    
} sCommData;



typedef struct
{
    fpCbRx fp[MAX_UART_CB_NUM];
    uint8_t u8Num;
}sCommCB;


/*Declare the Data*/
sCommCB CommDataCB;
sCommData CommData;



static void Tx_Handler(void);
static void Rx_Handler(void);
static void	AddCallbackRx(fpCbRx cbRx);



/*Initialize the UART, Register Function Handler into uart struct 
* Call InitUart() in main loop
*/

void DevCommUARTInit(void)
{
    UART_CONFIG(UART_ID_COMM, UART_ID_BAUDRARE, Tx_Handler, Rx_Handler);
}



//================================================================================
//	Send, Recieved Data
//================================================================================
static void SendPacket(const uint8_t* pu8Buff, uint16_t u16Size)
{
	if (u16Size <= COMM_MAX_SIZE)
	{
		memcpy(CommData.tx.data, pu8Buff, u16Size);
		CommData.tx.size = u16Size;
		HalUART_EnableIRQ(UART_ID_COMM, UART_IRQ_TX);
	}
}

static void GetRxQueue(uint8_t** Qbuf, uint16_t* Qin, uint16_t* buf_size)
{
	*Qbuf		= &CommData.rx.data[0];
	*Qin		= CommData.rx.u16QueueIn;
	*buf_size	= COMM_MAX_SIZE;
}




//================================================================================
//	Interrupt processing: Send and Recieved
//================================================================================
static void Tx_Handler(void)
{
	static uint16_t u16pos = 0;

	if (u16pos < CommData.tx.size)
	{
		HalUART_SendData(UART_ID_COMM, CommData.tx.data[u16pos++]);
	}
	else
	{
		HalUART_DisableIRQ(UART_ID_COMM, UART_IRQ_TX); //Important, need disable Interrupt TX when transmit done
		u16pos = 0;
	}
}

static void Rx_Handler(void)
{
    /*Put Data into Queue*/
	CommData.rx.data[CommData.rx.u16QueueIn] = HalUART_RecvData(UART_ID_COMM);
	CommData.rx.u16QueueIn = ((CommData.rx.u16QueueIn + 1) % COMM_MAX_SIZE);
}


static void	AddCallbackRx(fpCbRx cbRx)
{
    CommDataCB.fp[CommDataCB.u8Num++] = cbRx;
}


static void ProcWhileRecData(void)
{

    static uint8_t u8QueueOut = 0;
    static uint8_t u8QueueIn  = 0;

    u8QueueIn = CommData.rx.u16QueueIn;

    while (u8QueueOut != u8QueueIn)
    {
        CommDataCB.fp[0](CommData.rx.data[u8QueueOut]);
        u8QueueOut = (u8QueueOut + 1) %COMM_MAX_SIZE;
    }
    
}

/*Interface driver*/
DevCommInterFace DevCommIF = 
{
    DevCommUARTInit,
    SendPacket,
    GetRxQueue,
    AddCallbackRx,
    ProcWhileRecData
};

DevCommInterFace* GetDevCommIF(void)
{
    return &DevCommIF;
}


