/**
 * @file		HalTimer.h
 * @brief		Timer Hal Layer
 * @author		Nguyen Minh Thien  (minhthien.ng)
 */

#ifndef _HAL_TIMER_H_
#define _HAL_TIMER_H_


#include "FT32F10x.h"

void TIMER_DelayMs(uint32_t ms);
void TIMER_BaseInit(TIM_TypeDef *tim, uint32_t freq);
void TIMER_Start(TIM_TypeDef *tim);
void TIMER_EnableIRQ(TIM_TypeDef *tim, void (*cb)(void));
static void TIMER_PWM_GPIO_Config(TIM_TypeDef *tim, uint8_t ch);
void TIMER_PWM_Init(TIM_TypeDef *tim, uint8_t ch, uint32_t freq, uint16_t duty);
void TIMER_PWM_SetDuty(TIM_TypeDef *tim, uint8_t ch, uint16_t duty);




#endif
