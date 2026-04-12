/**
 * @file		HalGPIO.h
 * @brief		GPIO Hal Layer
 * @author		Nguyen Minh Thien  (minhthien.ng)
 */


#ifndef _HAL_I2C_H
#define _HAL_I2C_H

#include "FT32F10x.h"


void I2C_InitBus(I2C_TypeDef *i2c, uint32_t clock);
int I2C_Write(I2C_TypeDef *i2c, uint8_t dev_addr,  uint8_t reg, uint8_t *data, uint16_t len);
int I2C_Read(I2C_TypeDef *i2c, uint8_t dev_addr,  uint8_t reg, uint8_t *data, uint16_t len);




#endif
