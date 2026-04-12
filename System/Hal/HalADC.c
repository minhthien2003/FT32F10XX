/**
 * @file		HalADC.c
 * @brief		ADC Hal Layer
 * @author		Nguyen Minh Thien  (minhthien.ng)
 */


#include "HalADC.h"
#include "FT32F10x_adc.h"
#include "HalGPIO.h"




void HAL_ADC_Init(ADC_TypeDef *adc, uint8_t channel)
{
    ADC_InitTypeDef cfg;

    // Clock
    if (adc == ADC1)
    {
        RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC1, ENABLE);
        RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_GPIOB, ENABLE);
    }

    // GPIO analog
    if (channel <= 7)
        GPIO_Config(GPIOA, (1 << channel), GPIO_Mode_AIN);
    else
        GPIO_Config(GPIOB, (1 << (channel - 8)), GPIO_Mode_AIN);

    // ADC clock
    RCC_ADCCLKConfig(RCC_PCLK2_Div6);

    // Config
    cfg.ADC_Mode = ADC_Mode_Independent;
    cfg.ADC_ScanConvMode = DISABLE;
    cfg.ADC_ContinuousConvMode = DISABLE;
    cfg.ADC_ExternalTrigConv = ADC_ExternalTrigConv_None;
    cfg.ADC_DataAlign = ADC_DataAlign_Right;
    cfg.ADC_NbrOfChannel = 1;

    ADC_Init(adc, &cfg);

    // Channel
    ADC_RegularChannelConfig(adc, channel, 1, ADC_SampleTime_55Cycles5);

    // Enable
    ADC_Cmd(adc, ENABLE);

    // Calibration
    ADC_ResetCalibration(adc);
    while (ADC_GetResetCalibrationStatus(adc));

    ADC_StartCalibration(adc);
    while (ADC_GetCalibrationStatus(adc));
}

void HAL_ADC_EnableIT(ADC_TypeDef *adc)
{
    ADC_ITConfig(adc, ADC_IT_EOC, ENABLE);

    NVIC_InitTypeDef nvic;

    if (adc == ADC1)
        nvic.NVIC_IRQChannel = ADC1_2_IRQn;

    nvic.NVIC_IRQChannelPreemptionPriority = 2;
    nvic.NVIC_IRQChannelSubPriority = 0;
    nvic.NVIC_IRQChannelCmd = ENABLE;

    NVIC_Init(&nvic);
}



void HAL_ADC_Start(ADC_TypeDef *adc)
{
    ADC_SoftwareStartConvCmd(adc, ENABLE);
}

uint16_t HAL_ADC_GetValue(ADC_TypeDef *adc)
{
    return ADC_GetConversionValue(adc);
}



void ADC1_2_IRQHandler(void)
{
    if (ADC_GetITStatus(ADC1, ADC_IT_EOC) != RESET)
    {
        // Callback
        
        ADC_ClearITPendingBit(ADC1, ADC_IT_EOC);
    }
}

