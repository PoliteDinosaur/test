/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f1xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */
extern volatile uint32_t key1;
extern volatile uint32_t key2;
extern volatile uint32_t key3;
extern volatile uint32_t key4;
extern volatile uint32_t b;
extern volatile uint32_t a;
extern volatile uint32_t c;
extern volatile uint32_t d;
extern volatile uint32_t flag1;
extern volatile uint32_t flag2;
extern volatile uint32_t flag3;
extern volatile uint32_t prek1;
extern volatile uint32_t prek2;
extern volatile uint32_t prek3;
extern volatile uint16_t adc[2];
extern int i;
extern uint8_t Rx_Data[3];
extern uint8_t Tx_Data[3];
extern volatile uint32_t judge;
extern volatile uint32_t cnt;
extern volatile uint32_t last_rx;
extern volatile uint8_t  comm_ok;
extern volatile int oled_update;
extern volatile uint8_t  k1_pressed;
extern volatile uint8_t  k1_event;
extern volatile uint32_t k1_duration;
/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/

/* USER CODE BEGIN Private defines */
extern void transformer(uint8_t a,uint8_t b,uint8_t c);
extern void reset(void);
extern void weigou(void);
/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
