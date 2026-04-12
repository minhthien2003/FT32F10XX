/**
 * @file		DevTimer.h
 * @brief		Device Layer
 * @author		Nguyen Minh Thien  (minhthien.ng)
 */


#include "DevTimer.h"
#include "HalTimer.h"
#include "FT32F10x.h"

void Tick(void)
{
    //Run each 1ms callback
}


void DevTimerInit(void)
{
    TIMER_BaseInit(TIM2, 1000);
    TIMER_EnableIRQ(TIM2, Tick);
    TIMER_Start(TIM2);

}




#if 0 // example for pwm
TIMER_PWM_Init(TIM1, 1, 1000, 500); // 50%

while (1)
{
    TIMER_PWM_SetDuty(TIM1, 1, 800);
}
#endif

