/**
 * @file		HalADC.h
 * @brief		ADC Hal Layer
 * @author		Nguyen Minh Thien  (minhthien.ng)
 */

#ifndef _HAL_ADC_H_
#define _HAL_ADC_H_

#include "FT32F10x.h"



void HAL_ADC_Init(ADC_TypeDef *adc, uint8_t channel);
void HAL_ADC_EnableIT(ADC_TypeDef *adc);
void HAL_ADC_Start(ADC_TypeDef *adc);
uint16_t HAL_ADC_GetValue(ADC_TypeDef *adc);



#endif
