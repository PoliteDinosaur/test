/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * File Name          : freertos.c
  * Description        : Code for freertos applications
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

/* Includes ------------------------------------------------------------------*/
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "tim.h"
#include "OLED.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */
void breath3(int value){
  int pwm_value=0;
  int direction=0;
  int step=1;
  if(value==1)      step=4;
  else if(value==2) step=2;
  else if(value==3) step=1;
  if(key3==0){
    for(;;)
  {
    if(key3){
      break;
    }
    if(direction==0)
{
    pwm_value+=step;
    if(pwm_value>=999)
    {
        direction=1;
    }
}
else
{
    pwm_value-=step;
    if(pwm_value<=0)
    {
      if(pwm_value<0){
        pwm_value=0;
      }  
      direction=0;
        key3=1;
        if(flag2==0){
          if(b==0){
          key4=0;
        }
        else if(b==1){
          key2=0;
          transformer(0,0,0);
        }
      }if(flag2){
        if(d==1){
          key4=0;
        }
        else if(d==2){
          key2=0;
          transformer(0,0,0);
        }
      }
        break;
  }
}
  __HAL_TIM_SetCompare(&htim3, TIM_CHANNEL_2, pwm_value);
    osDelay(1);
  }
}
}
void breath4(int value){
  int pwm_value=0;
  int direction=0;
  int step=1;
  if(value==1)      step=4;
  else if(value==2) step=2;
  else if(value==3) step=1;
  if(key4==0){
  for(;;)
  {
    if(key4){
      break;
    }
    if(direction==0)
{
    pwm_value+=step;
    if(pwm_value>=999)
    {
        direction=1;
    }
}
else
{
    pwm_value-=step;
    if(pwm_value<=0)
    {
      if(pwm_value<0){
        pwm_value=0;
      }    
      direction=0;
        key4=1;
        if(flag2==0){
          if(b==0){
            key1=0;
            cnt++;
            if(cnt>9){
              cnt=0;
            }
            transformer(1,(uint8_t)cnt,0);
            OLED_show_value_u32(4,cnt);
            oled_update=1;
          }
          else if(b==1){
            key3=0;
          }
        }
        if(flag2){
          if(d==1){
            key1=0;
            cnt++;
            if(cnt>9){
              cnt=0;
            }
            transformer(1,(uint8_t)cnt,0);
            OLED_show_value_u32(4,cnt);
            oled_update=1;
          }
          else if(d==2){
            key3=0;
          }
        }
        break;
    }
}
  __HAL_TIM_SetCompare(&htim3, TIM_CHANNEL_3, pwm_value);
    osDelay(1);
  }
}
}
/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN Variables */

/* USER CODE END Variables */
/* Definitions for LED3 */
osThreadId_t LED3Handle;
const osThreadAttr_t LED3_attributes = {
  .name = "LED3",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for LED4 */
osThreadId_t LED4Handle;
const osThreadAttr_t LED4_attributes = {
  .name = "LED4",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityLow,
};
/* Definitions for Servo */
osThreadId_t ServoHandle;
const osThreadAttr_t Servo_attributes = {
  .name = "Servo",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityLow,
};
/* Definitions for StartServo2 */
osThreadId_t StartServo2Handle;
const osThreadAttr_t StartServo2_attributes = {
  .name = "StartServo2",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityLow,
};
/* Definitions for weigou */
osThreadId_t weigouHandle;
const osThreadAttr_t weigou_attributes = {
  .name = "weigou",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityLow,
};
/* Definitions for oled */
osThreadId_t oledHandle;
const osThreadAttr_t oled_attributes = {
  .name = "oled",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityLow,
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */

void LED3START(void *argument);
void LED4START(void *argument);
void StartServo(void *argument);
void ServoStart2(void *argument);
void Startweigou(void *argument);
void Startoled(void *argument);

void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */

/**
  * @brief  FreeRTOS initialization
  * @param  None
  * @retval None
  */
void MX_FREERTOS_Init(void) {
  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of LED3 */
  LED3Handle = osThreadNew(LED3START, NULL, &LED3_attributes);

  /* creation of LED4 */
  LED4Handle = osThreadNew(LED4START, NULL, &LED4_attributes);

  /* creation of Servo */
  ServoHandle = osThreadNew(StartServo, NULL, &Servo_attributes);

  /* creation of StartServo2 */

  /* creation of weigou */
  weigouHandle = osThreadNew(Startweigou, NULL, &weigou_attributes);

  /* creation of oled */
  oledHandle = osThreadNew(Startoled, NULL, &oled_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

}

/* USER CODE BEGIN Header_LED3START */
/**
  * @brief  Function implementing the LED3 thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_LED3START */
void LED3START(void *argument)
{
  /* USER CODE BEGIN LED3START */
  /* Infinite loop */
  int led3=1;
  for(;;)
  {
    if(d==0&&c==0){
      __HAL_TIM_SetCompare(&htim3,TIM_CHANNEL_2,0);
    }
    if (comm_ok==0)
{
    __HAL_TIM_SetCompare(&htim3,TIM_CHANNEL_2,0);
    osDelay(20);
    continue;
}
  if(c==0){
    if(a!=0){
    breath3(a);
  }
}if(c==1){
  led3=1-led3;
  __HAL_TIM_SetCompare(&htim3, TIM_CHANNEL_2, led3 ? 999 : 0);
  osDelay(500);
  }
  osDelay(1);
  }
  /* USER CODE END LED3START */
}

/* USER CODE BEGIN Header_LED4START */
/**
* @brief Function implementing the LED4 thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_LED4START */
void LED4START(void *argument)
{
  /* USER CODE BEGIN LED4START */
  /* Infinite loop */
  int led4=1;
  for(;;)
  {
    if(d==0&&c==0){
      __HAL_TIM_SetCompare(&htim3,TIM_CHANNEL_3,0);
    }
    if (comm_ok==0)
{
    __HAL_TIM_SetCompare(&htim3,TIM_CHANNEL_3,0);
    osDelay(20);
    continue;
}
    if(c==0){
    if(a!=0){
    breath4(a);
  }
}if(c==1){
    led4=1-led4;
  __HAL_TIM_SetCompare(&htim3, TIM_CHANNEL_3, led4 ? 999 : 0);
  osDelay(500);
  }
  osDelay(1);
  }
  /* USER CODE END LED4START */
}

/* USER CODE BEGIN Header_StartServo */
/**
* @brief Function implementing the Servo thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartServo */
void StartServo(void *argument)
{
  uint32_t last=0;
  for(;;)
  {
    if(comm_ok==0)
    {
      dg=90;
    }
    if(dg!=last)
    {
      uint16_t ccr=(uint16_t)(500+(dg*2000)/180);
      __HAL_TIM_SetCompare(&htim2, TIM_CHANNEL_1, ccr);
      OLED_show_value_u32(1, dg);
      oled_update=1;
      last=dg;
    }
    osDelay(20);
  }
}

/* USER CODE BEGIN Header_ServoStart2 */
/**
* @brief Function implementing the StartServo2 thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_ServoStart2 */
void ServoStart2(void *argument)
{
  /* USER CODE BEGIN ServoStart2 */
  /* Infinite loop */
  uint16_t ccr;
  __HAL_TIM_SetCompare(&htim2,TIM_CHANNEL_1,1500);
  for(;;)
  {
    if (comm_ok==0)
{
    //__HAL_TIM_SetCompare(&htim2,TIM_CHANNEL_1,1500);
    servo_trigger=0;
    Servo=0;
    osDelay(20);
    continue;
}
    if (servo_trigger==1) 
    {
      if(servo_trigger==2500){
        osDelay(20);
    continue;
      }
      for(ccr=1500; ccr<=2500; ccr+=20)
      {
        __HAL_TIM_SetCompare(&htim2, TIM_CHANNEL_1, ccr);
        osDelay(20); 
      }
      __HAL_TIM_SetCompare(&htim2, TIM_CHANNEL_1, 2500);
      servo_trigger = 0; 
    }
    if(servo_trigger==2)
    {
      if(servo_trigger==500){
        osDelay(20);
    continue;
      }
      for(ccr=1500; ccr>=500; ccr-=20)
      {
        __HAL_TIM_SetCompare(&htim2, TIM_CHANNEL_1, ccr);
        osDelay(20); 
      }
      __HAL_TIM_SetCompare(&htim2, TIM_CHANNEL_1, 500);
      servo_trigger = 0;       
    }
    if (servo_trigger==3)
{
    cntdegree(&pwm);
    servo_trigger=0;
}
    osDelay(10); 
  }
  /* USER CODE END ServoStart2 */
}

/* USER CODE BEGIN Header_Startweigou */
/**
* @brief Function implementing the weigou thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_Startweigou */
void Startweigou(void *argument)
{
  /* USER CODE BEGIN Startweigou */
  /* Infinite loop */
  uint32_t pre=0;
  uint32_t tick=0;
  for(;;)
  {
    tick=HAL_GetTick();
    if (tick-pre>=333)
{
    pre=tick;
    transformer(0x55, 0x00, 0x00);
}   if (comm_ok&&(tick-last_rx>999)){
    comm_ok = 0;
    reset();
    OLED_show_value(5, "N");
    oled_update=1;
}
    else if(last_rx!=0&&comm_ok==0&&(tick-last_rx<=1200))
{
    comm_ok=1;
    reset();             
    OLED_show_value(5, "Y");
    oled_update=1;
}
  if(comm_ok==0)
{
    osDelay(1);
    continue;
}
    osDelay(1);
  }
  /* USER CODE END Startweigou */
}

/* USER CODE BEGIN Header_Startoled */
/**
* @brief Function implementing the oled thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_Startoled */
void Startoled(void *argument)
{
  /* USER CODE BEGIN Startoled */
  /* Infinite loop */
  for(;;)
  {
    if (oled_update)
{
    oled_update=0;
    OLED_refresh_gram();
}
    osDelay(1);
  }
  /* USER CODE END Startoled */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

/* USER CODE END Application */

