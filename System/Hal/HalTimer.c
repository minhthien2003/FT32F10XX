/**
 * @file		HalTimer.c
 * @brief		Timer Hal Layer
 * @author		Nguyen Minh Thien  (minhthien.ng)
 */

#include "HalTimer.h"
#include "stdint.h"
#include "HalGPIO.h"


/* ===================== SYSTICK ===================== */

static volatile uint32_t g_tick = 0;

void SysTick_Handler(void)
{
    g_tick++;
}

void TIMER_SysTickInit(void)
{
    SysTick_Config(SystemCoreClock / 1000); // 1ms tick
}

uint32_t TIMER_GetTick(void)
{
    return g_tick;
}

void TIMER_DelayMs(uint32_t ms)
{
    uint32_t start = g_tick;
    while ((g_tick - start) < ms);
}




/* ===================== TIMER BASE ===================== */

static void (*tim_cb[4])(void) = {0};

static uint8_t TIMER_GetIndex(TIM_TypeDef *tim)
{
    if (tim == TIM1) return 0;
    if (tim == TIM2) return 1;
    if (tim == TIM3) return 2;
    if (tim == TIM4) return 3;
    return 0xFF;
}

void TIMER_BaseInit(TIM_TypeDef *tim, uint32_t freq)
{
    TIM_TimeBaseInitTypeDef tb;

    uint32_t timer_clk = 72000000;

    // Enable clock
    if (tim == TIM1)
        RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM1, ENABLE);
    else if (tim == TIM2)
        RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);
    else if (tim == TIM3)
        RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE);
    else if (tim == TIM4)
        RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM4, ENABLE);

    uint16_t prescaler = (timer_clk / 1000000) - 1; // 1MHz
    uint16_t period = (1000000 / freq) - 1;

    tb.TIM_Prescaler = prescaler;
    tb.TIM_Period = period;
    tb.TIM_ClockDivision = 0;
    tb.TIM_CounterMode = TIM_CounterMode_Up;

    TIM_TimeBaseInit(tim, &tb);
}

void TIMER_Start(TIM_TypeDef *tim)
{
    TIM_Cmd(tim, ENABLE);
}

void TIMER_EnableIRQ(TIM_TypeDef *tim, void (*cb)(void))
{
    uint8_t idx = TIMER_GetIndex(tim);
    tim_cb[idx] = cb;

    TIM_ITConfig(tim, TIM_IT_Update, ENABLE);

    NVIC_InitTypeDef nvic;

    if (tim == TIM1) nvic.NVIC_IRQChannel = TIM1_UP_IRQn;
    else if (tim == TIM2) nvic.NVIC_IRQChannel = TIM2_IRQn;
    else if (tim == TIM3) nvic.NVIC_IRQChannel = TIM3_IRQn;
    else if (tim == TIM4) nvic.NVIC_IRQChannel = TIM4_IRQn;

    nvic.NVIC_IRQChannelPreemptionPriority = 2;
    nvic.NVIC_IRQChannelSubPriority = 0;
    nvic.NVIC_IRQChannelCmd = ENABLE;

    NVIC_Init(&nvic);
}





/* ===================== ISR ===================== */

void TIM2_IRQHandler(void)
{
    if (TIM_GetITStatus(TIM2, TIM_IT_Update) != RESET)
    {
        if (tim_cb[1]) tim_cb[1]();
        TIM_ClearITPendingBit(TIM2, TIM_IT_Update);
    }
}

void TIM3_IRQHandler(void)
{
    if (TIM_GetITStatus(TIM3, TIM_IT_Update) != RESET)
    {
        if (tim_cb[2]) tim_cb[2]();
        TIM_ClearITPendingBit(TIM3, TIM_IT_Update);
    }
}

void TIM4_IRQHandler(void)
{
    if (TIM_GetITStatus(TIM4, TIM_IT_Update) != RESET)
    {
        if (tim_cb[3]) tim_cb[3]();
        TIM_ClearITPendingBit(TIM4, TIM_IT_Update);
    }
}

void TIM1_UP_IRQHandler(void)
{
    if (TIM_GetITStatus(TIM1, TIM_IT_Update) != RESET)
    {
        if (tim_cb[0]) tim_cb[0]();
        TIM_ClearITPendingBit(TIM1, TIM_IT_Update);
    }
}

/* ===================== PWM ===================== */

static void TIMER_PWM_GPIO_Config(TIM_TypeDef *tim, uint8_t ch)
{
    if (tim == TIM1)
    {
        RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);

        if (ch == 1) GPIO_Config(GPIOA, GPIO_Pin_8, GPIO_Mode_AF_PP);
        if (ch == 2) GPIO_Config(GPIOA, GPIO_Pin_9, GPIO_Mode_AF_PP);
        if (ch == 3) GPIO_Config(GPIOA, GPIO_Pin_10, GPIO_Mode_AF_PP);
        if (ch == 4) GPIO_Config(GPIOA, GPIO_Pin_11, GPIO_Mode_AF_PP);
    }
    else if (tim == TIM2)
    {
        RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);

        if (ch == 1) GPIO_Config(GPIOA, GPIO_Pin_0, GPIO_Mode_AF_PP);
        if (ch == 2) GPIO_Config(GPIOA, GPIO_Pin_1, GPIO_Mode_AF_PP);
        if (ch == 3) GPIO_Config(GPIOA, GPIO_Pin_2, GPIO_Mode_AF_PP);
        if (ch == 4) GPIO_Config(GPIOA, GPIO_Pin_3, GPIO_Mode_AF_PP);
    }
}

void TIMER_PWM_Init(TIM_TypeDef *tim, uint8_t ch, uint32_t freq, uint16_t duty)
{
    TIM_TimeBaseInitTypeDef tb;
    TIM_OCInitTypeDef oc;

    uint32_t timer_clk = 72000000;

    // Enable clock
    if (tim == TIM1)
        RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM1, ENABLE);
    else if (tim == TIM2)
        RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);

    TIMER_PWM_GPIO_Config(tim, ch);

    uint16_t prescaler = (timer_clk / 1000000) - 1;
    uint16_t period = (1000000 / freq) - 1;

    tb.TIM_Prescaler = prescaler;
    tb.TIM_Period = period;
    tb.TIM_ClockDivision = 0;
    tb.TIM_CounterMode = TIM_CounterMode_Up;

    TIM_TimeBaseInit(tim, &tb);

    oc.TIM_OCMode = TIM_OCMode_PWM1;
    oc.TIM_OutputState = TIM_OutputState_Enable;
    oc.TIM_Pulse = (period + 1) * duty / 1000; // duty 0–1000
    oc.TIM_OCPolarity = TIM_OCPolarity_High;

    if (ch == 1) { TIM_OC1Init(tim, &oc); TIM_OC1PreloadConfig(tim, ENABLE); }
    if (ch == 2) { TIM_OC2Init(tim, &oc); TIM_OC2PreloadConfig(tim, ENABLE); }
    if (ch == 3) { TIM_OC3Init(tim, &oc); TIM_OC3PreloadConfig(tim, ENABLE); }
    if (ch == 4) { TIM_OC4Init(tim, &oc); TIM_OC4PreloadConfig(tim, ENABLE); }

    TIM_ARRPreloadConfig(tim, ENABLE);

    if (tim == TIM1)
        TIM_CtrlPWMOutputs(TIM1, ENABLE); // Important !!!

    TIM_Cmd(tim, ENABLE);
}

void TIMER_PWM_SetDuty(TIM_TypeDef *tim, uint8_t ch, uint16_t duty)
{
     uint16_t arr = tim->ARR;
    uint16_t val = (arr + 1) * duty / 1000;

    if (ch == 1) TIM_SetCompare1(tim, val);
    if (ch == 2) TIM_SetCompare2(tim, val);
    if (ch == 3) TIM_SetCompare3(tim, val);
    if (ch == 4) TIM_SetCompare4(tim, val);
}

