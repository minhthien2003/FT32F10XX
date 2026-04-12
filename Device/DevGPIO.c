/**
 * @file		DevGPIO.c
 * @brief		Device GPIO Layer
 * @author		Nguyen Minh Thien  (minhthien.ng)
 */


#include "DevGPIO.h"
#include "HalGPIO.h"
#include "FT32F10x_rcc.h"




void Button_CB(void)
{
    // Handler interrupt
}


/* Init GPIO */
//GPIO_Config(GPIOA, GPIO_Pin_0, GPIO_Mode_IPU);

/* Init GPIO with Interrupt */
//EXTI_Config(GPIOA, GPIO_Pin_0, EXTI_Trigger_Falling, Button_CB);

void DevGPIOInit(void)
{
    GPIO_Config(GPIOA, GPIO_Pin_0, GPIO_Mode_IPU);
    EXTI_Config(GPIOA, GPIO_Pin_0, EXTI_Trigger_Falling, Button_CB);

}


