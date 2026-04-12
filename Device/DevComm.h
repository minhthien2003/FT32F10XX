/**
 * @file		DevComm.h
 * @brief		Device Layer
 * @author		Nguyen Minh Thien  (minhthien.ng)
 */


#ifndef _DEV_COMM_H_
#define _DEV_COMM_H_



#include "stdint.h"
#include "HalUart.h"

#define DEVCOM      GetDevCommIF()

/*Function Pointer for process data*/
typedef void (*fpCbRx)(uint8_t u8Data);




typedef struct 
{
	void	(*Initialize)(void);
	void	(*SendData)(const uint8_t* pTxData, uint16_t u16TxSize);
	void	(*GetRxQueue)(uint8_t** Qbuf, uint16_t* Qin, uint16_t* buf_size);
	void	(*AddCbRx)(fpCbRx);
    void	(*fProcData)(void);
} DevCommInterFace;


DevCommInterFace* GetDevCommIF(void);

#endif
