/**
  ******************************************************************************
  * @file    system_ft32f10x.h
  * @author  FMD_AE
  * @version V1.0.0
  * @date    08-February-2023
  * @brief   CMSIS Cortex-M3 Device Peripheral Access Layer System Header File.
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; COPYRIGHT 2023 FMD</center></h2>
  *
  *
  *        http://www.fremontmicro.com
  ******************************************************************************
  */

/** @addtogroup CMSIS
  * @{
  */

/** @addtogroup ft32f10x_system
  * @{
  */  
  
/**
  * @brief Define to prevent recursive inclusion
  */
#ifndef __SYSTEM_FT32F10X_H
#define __SYSTEM_FT32F10X_H

#ifdef __cplusplus
 extern "C" {
#endif 

/** @addtogroup FT32F10x_System_Includes
  * @{
  */

/**
  * @}
  */


/** @addtogroup FT32F10x_System_Exported_types
  * @{
  */

extern uint32_t SystemCoreClock;          /*!< System Clock Frequency (Core Clock) */

/**
  * @}
  */

/** @addtogroup FT32F10x_System_Exported_Constants
  * @{
  */

/**
  * @}
  */

/** @addtogroup FT32F10x_System_Exported_Macros
  * @{
  */

/**
  * @}
  */

/** @addtogroup FT32F10x_System_Exported_Functions
  * @{
  */
  
extern void SystemInit(void);
extern void SystemCoreClockUpdate(void);
/**
  * @}
  */

#ifdef __cplusplus
}
#endif

#endif /*__SYSTEM_FT32F10X_H */

/**
  * @}
  */
  
/**
  * @}
  */  
