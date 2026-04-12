/**
 * @file		HalGPIO.c
 * @brief		GPIO Hal Layer
 * @author		Nguyen Minh Thien  (minhthien.ng)
 */


#include "HalGPIO.h"

/*GPIO Init config*/
void GPIO_Config(GPIO_TypeDef *port, uint16_t pin, GPIOMode_TypeDef mode)
{
    GPIO_InitTypeDef gpio;

    // 1. Enable clock
    if      (port == GPIOA) RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
    else if (port == GPIOB) RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
    else if (port == GPIOC) RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE);
    else if (port == GPIOD) RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOD, ENABLE);

    // 2. Config
    gpio.GPIO_Pin = pin;
    gpio.GPIO_Mode = mode;

    // 3. Speed
    if (mode == GPIO_Mode_Out_PP ||
        mode == GPIO_Mode_Out_OD ||
        mode == GPIO_Mode_AF_PP ||
        mode == GPIO_Mode_AF_OD)
    {
        gpio.GPIO_Speed = GPIO_Speed_50MHz;
    }

    GPIO_Init(port, &gpio);
}


/*Funtion Init for gpio interrupt*/

void EXTI_Config(GPIO_TypeDef *port,
                 uint16_t pin,
                 EXTITrigger_TypeDef trigger,
                 void (*cb)(void))
{
    uint8_t pin_source = 0;
    uint8_t port_source = 0;

    // 1. Enable clock (SPL)
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);

    if (port == GPIOA) port_source = GPIO_PortSourceGPIOA;
    else if (port == GPIOB) port_source = GPIO_PortSourceGPIOB;
    else if (port == GPIOC) port_source = GPIO_PortSourceGPIOC;

    // 2. Find pin_source (reuse logic not in SPL)
    pin_source = __builtin_ctz(pin);   // GCC: Find the lowest bit

    // 3. Map EXTI line (SPL)
    GPIO_EXTILineConfig(port_source, pin_source);

    // 4. EXTI init (SPL)
    EXTI_InitTypeDef exti;
    exti.EXTI_Line = (1 << pin_source);
    exti.EXTI_Mode = EXTI_Mode_Interrupt;
    exti.EXTI_Trigger = trigger;
    exti.EXTI_LineCmd = ENABLE;

    EXTI_Init(&exti);

    // 5. Save callback
    exti_cb[pin_source] = cb;

    // 6. NVIC (SPL)
    NVIC_InitTypeDef nvic;

    if (pin_source <= 4)
        nvic.NVIC_IRQChannel = EXTI0_IRQn + pin_source;
    else if (pin_source <= 9)
        nvic.NVIC_IRQChannel = EXTI9_5_IRQn;
    else
        nvic.NVIC_IRQChannel = EXTI15_10_IRQn;

    nvic.NVIC_IRQChannelPreemptionPriority = 2;
    nvic.NVIC_IRQChannelSubPriority = 0;
    nvic.NVIC_IRQChannelCmd = ENABLE;

    NVIC_Init(&nvic);
}




/*Interrupt Handler Line from 0 - 4, the bellow is for LINE 0, other LINE is similar*/
void EXTI0_IRQHandler(void)
{
    if (EXTI_GetITStatus(EXTI_Line0) != RESET)
    {
        if (exti_cb[0]) exti_cb[0]();

        EXTI_ClearITPendingBit(EXTI_Line0);
    }
}



/*Interrupt Handler Line from 5 - 9*/
void EXTI9_5_IRQHandler(void)
{
    uint32_t u32LINE = 0;

    for (u32LINE = 5; u32LINE <= 9; u32LINE++)
    {
        if (EXTI_GetITStatus(1 << u32LINE) != RESET)
        {
            if (exti_cb[u32LINE]) exti_cb[u32LINE]();

            EXTI_ClearITPendingBit(1 << u32LINE);
        }
    }
}



void EXTI15_10_IRQHandler(void)
{
    uint32_t u32LINE = 0;


    for (u32LINE = 10; u32LINE <= 15; u32LINE++)
    {
        if (EXTI_GetITStatus(1 << u32LINE) != RESET)
        {
            if (exti_cb[u32LINE]) exti_cb[u32LINE]();

            EXTI_ClearITPendingBit(1 << u32LINE);
        }
    }
}


