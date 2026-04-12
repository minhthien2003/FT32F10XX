/**
 * @file		HalGPIO.h
 * @brief		GPIO Hal Layer
 * @author		Nguyen Minh Thien  (minhthien.ng)
 */



#include "HalI2C.h"
#include "FT32F10x_i2c.h"
#include "HalGPIO.h"




void I2C_InitBus(I2C_TypeDef *i2c, uint32_t clock)
{
    I2C_InitTypeDef i2c_cfg;

    // 1. Enable clock
    if (i2c == I2C1)
    {
        RCC_APB1PeriphClockCmd(RCC_APB1Periph_I2C1, ENABLE);
        RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);

        // PB6 = SCL, PB7 = SDA
        GPIO_Config(GPIOB, GPIO_Pin_6, GPIO_Mode_AF_OD);
        GPIO_Config(GPIOB, GPIO_Pin_7, GPIO_Mode_AF_OD);
    }

    // 2. Reset I2C
    I2C_DeInit(i2c);

    // 3. Config (SPL)
    i2c_cfg.I2C_ClockSpeed = clock;
    i2c_cfg.I2C_Mode = I2C_Mode_I2C;
    i2c_cfg.I2C_DutyCycle = I2C_DutyCycle_2;
    i2c_cfg.I2C_OwnAddress1 = 0x00;
    i2c_cfg.I2C_Ack = I2C_Ack_Enable;
    i2c_cfg.I2C_AcknowledgedAddress = I2C_AcknowledgedAddress_7bit;

    I2C_Init(i2c, &i2c_cfg);

    // 4. Enable I2C
    I2C_Cmd(i2c, ENABLE);

}


static int I2C_WaitFlag(I2C_TypeDef *i2c, uint32_t flag)
{
    uint32_t timeout = 100000;

    while (!(i2c->SR1 & flag))
    {
        if (--timeout == 0)
            return 0;
    }
    return 1;
}


int I2C_Write(I2C_TypeDef *i2c, uint8_t dev_addr, uint8_t reg, uint8_t *data, uint16_t len)
{
    // 1. Wait BUSY clear
    while (I2C_GetFlagStatus(i2c, I2C_FLAG_BUSY));

    // 2. START
    I2C_GenerateSTART(i2c, ENABLE);
    if (!I2C_WaitFlag(i2c, I2C_SR1_SB)) return 0;

    // 3. Address
    I2C_Send7bitAddress(i2c, dev_addr << 1, I2C_Direction_Transmitter);
    if (!I2C_WaitFlag(i2c, I2C_SR1_ADDR)) return 0;
    (void)i2c->SR2; // clear ADDR

    // 4. Send register
    I2C_SendData(i2c, reg);
    if (!I2C_WaitFlag(i2c, I2C_SR1_TXE)) return 0;

    // 5. Send data
    for (uint16_t i = 0; i < len; i++)
    {
        I2C_SendData(i2c, data[i]);
        if (!I2C_WaitFlag(i2c, I2C_SR1_TXE)) return 0;
    }

    // 6. STOP
    I2C_GenerateSTOP(i2c, ENABLE);

    return 1;
}



int I2C_Read(I2C_TypeDef *i2c, uint8_t dev_addr, uint8_t reg, uint8_t *data, uint16_t len)
{
    if (len == 0) return 0;

    while (I2C_GetFlagStatus(i2c, I2C_FLAG_BUSY));

    // Write register
    I2C_GenerateSTART(i2c, ENABLE);
    if (!I2C_WaitFlag(i2c, I2C_SR1_SB)) return 0;

    I2C_Send7bitAddress(i2c, dev_addr << 1, I2C_Direction_Transmitter);
    if (!I2C_WaitFlag(i2c, I2C_SR1_ADDR)) return 0;
    (void)i2c->SR2;

    I2C_SendData(i2c, reg);
    if (!I2C_WaitFlag(i2c, I2C_SR1_TXE)) return 0;

    // Restart
    I2C_GenerateSTART(i2c, ENABLE);
    if (!I2C_WaitFlag(i2c, I2C_SR1_SB)) return 0;

    I2C_Send7bitAddress(i2c, dev_addr << 1, I2C_Direction_Receiver);
    if (!I2C_WaitFlag(i2c, I2C_SR1_ADDR)) return 0;

    if (len == 1)
    {
        I2C_AcknowledgeConfig(i2c, DISABLE);
        (void)i2c->SR2;

        I2C_GenerateSTOP(i2c, ENABLE);

        if (!I2C_WaitFlag(i2c, I2C_SR1_RXNE)) return 0;
        data[0] = I2C_ReceiveData(i2c);
    }
    else
    {
        (void)i2c->SR2;

        for (uint16_t i = 0; i < len; i++)
        {
            if (i == (len - 2))
            {
                I2C_AcknowledgeConfig(i2c, DISABLE);
                I2C_GenerateSTOP(i2c, ENABLE);
            }

            if (!I2C_WaitFlag(i2c, I2C_SR1_RXNE)) return 0;
            data[i] = I2C_ReceiveData(i2c);
        }
    }

    I2C_AcknowledgeConfig(i2c, ENABLE);

    return 1;
}

