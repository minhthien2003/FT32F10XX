/**
 * @file		HalGPIO.h
 * @brief		GPIO Hal Layer
 * @author		Nguyen Minh Thien  (minhthien.ng)
 */

#ifndef _HAL_GPIO_H_
#define _HAL_GPIO_H_

#include "FT32F10x.h"
#include "FT32F10x_gpio.h"



typedef enum {
    EXTI_TRIGGER_RISING,
    EXTI_TRIGGER_FALLING,
    EXTI_TRIGGER_BOTH
} EXTI_Trigger_t;

typedef struct {
    GPIO_TypeDef *port;
    uint16_t pin;
    EXTI_Trigger_t trigger;
    void (*callback)(void);
} HalExti_Config_t;

static void (*exti_cb[16])(void) = {0};




void GPIO_Config(GPIO_TypeDef *port, uint16_t pin, GPIOMode_TypeDef mode);
void EXTI_Config(GPIO_TypeDef *port,uint16_t pin, EXTITrigger_TypeDef trigger,void (*cb)(void));

#endif
