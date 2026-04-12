/**
 * @file		DevADC.h
 * @brief		Device Layer
 * @author		Nguyen Minh Thien  (minhthien.ng)
 */


#include "DevADC.h"
#include "FT32F10x.h"
#include "HalADC.h"
#include "HalTimer.h"

void DevADCInit(void)
{
    HAL_ADC_Init(ADC1, 0);
    HAL_ADC_EnableIT(ADC1);

    while (1)
    {
        HAL_ADC_Start(ADC1);
        TIMER_DelayMs(100);
    }   
}


