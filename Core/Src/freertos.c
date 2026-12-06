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
#include "adc.h"
#include "OLED.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
static uint32_t angle=90;
static uint32_t last_sent_angle=0xFFFF;
static uint32_t scan=0;
static int angle_dir=1;
static int scan_dir=1;
static uint8_t last_joy_x=0;
static uint8_t last_joy_y=0;
static uint32_t joy_tick=0;
static uint32_t servo_tick=0;
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN Variables */

/* USER CODE END Variables */
/* Definitions for LED1 */
osThreadId_t LED1Handle;
const osThreadAttr_t LED1_attributes = {
  .name = "LED1",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for LED2 */
osThreadId_t LED2Handle;
const osThreadAttr_t LED2_attributes = {
  .name = "LED2",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for Centralcontrol */
osThreadId_t CentralcontrolHandle;
const osThreadAttr_t Centralcontrol_attributes = {
  .name = "Centralcontrol",
  .stack_size = 384 * 4,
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
void breath1(int value){
  int pwm_value=0;
  int direction=0;
  int step=1;
  if(value==1)      step=4;
  else if(value==2) step=2;
  else if(value==3) step=1;
  if(key1==0){
    for(;;)
  {
    if(key1){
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
        key1=1;
        if(flag2==0){
          if(b==0){
          key2=0;
        }
        else if(b==1){
          key4=0;
          transformer(0,0,1);
          if(cnt==0) cnt=9;
          else cnt--;
          OLED_show_value_u32(4,cnt);
          oled_update=1;
          transformer(1,(uint8_t)cnt,2);
        }
      }if(flag2){
        if(d==1){
          key2=0;
        }
        else if(d==2){
          key4=0;
          transformer(0,0,1);
          if(cnt==0) cnt=9;
          else cnt--;
          OLED_show_value_u32(4,cnt);
          oled_update=1;
          transformer(1,(uint8_t)cnt,2);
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
void breath2(int value){
  int pwm_value=0;
  int direction=0;
  int step=1;
  if(value==1)      step=4;
  else if(value==2) step=2;
  else if(value==3) step=1;
  if(key2==0){
  for(;;)
  {
    if(key2){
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
      direction = 0;
        key2=1;
        if(flag2==0){if(b==0){
          key3=0;
          transformer(0,1,0);
        }
        else if(b==1){
          key1=0;
        }
      }if(flag2){
        if(d==1){
          key3=0;
          transformer(0,1,0);
        }
        else if(d==2){
          key1=0;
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
void send_angle(uint32_t a)
{
    if (a>180)
    {
        a=180;
    }
    angle=a;
    if (a!=last_sent_angle)
    {
      last_sent_angle=a;
      transformer(1, (uint8_t)a, 1);
      OLED_show_value_u32(1, a);
      oled_update=1;
    }
}
/* USER CODE END FunctionPrototypes */

void LED1START(void *argument);
void LED2START(void *argument);
void StartCentralcontrol(void *argument);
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
  /* creation of LED1 */
  LED1Handle = osThreadNew(LED1START, NULL, &LED1_attributes);

  /* creation of LED2 */
  LED2Handle = osThreadNew(LED2START, NULL, &LED2_attributes);

  /* creation of Centralcontrol */
  CentralcontrolHandle = osThreadNew(StartCentralcontrol, NULL, &Centralcontrol_attributes);

  /* creation of oled */
  oledHandle = osThreadNew(Startoled, NULL, &oled_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

}

/* USER CODE BEGIN Header_LED1START */
/**
  * @brief  Function implementing the LED1 thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_LED1START */
void LED1START(void *argument)
{
  /* USER CODE BEGIN LED1START */
  /* Infinite loop */
  int led1=1;
  for(;;){
    if (comm_ok==0)
{
    __HAL_TIM_SetCompare(&htim3,TIM_CHANNEL_2,0);
    osDelay(20);
    continue;
}
    if(c==0){
    if(a!=0){
    breath1(a);
  }
}if(c==1){
  led1=1-led1;
  __HAL_TIM_SetCompare(&htim3, TIM_CHANNEL_2, led1 ? 999 : 0);
  osDelay(500);
  }
  osDelay(1);
  }
  /* USER CODE END LED1START */
}

/* USER CODE BEGIN Header_LED2START */
/**
* @brief Function implementing the LED2 thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_LED2START */
void LED2START(void *argument)
{
  /* USER CODE BEGIN LED2START */
  /* Infinite loop */
  int led2=1;
  for(;;){
    if (comm_ok==0)
{
    __HAL_TIM_SetCompare(&htim3,TIM_CHANNEL_3,0);
    osDelay(20);
    continue;
}
    if(c==0){
    if(a!=0){
    breath2(a);
  }
}if(c==1){
    led2=1-led2;
  __HAL_TIM_SetCompare(&htim3, TIM_CHANNEL_3, led2 ? 999 : 0);
  osDelay(500);
  }
  osDelay(1);
}
  /* USER CODE END LED2START */
}

/* USER CODE BEGIN Header_StartCentralcontrol */
/**
* @brief Function implementing the Centralcontrol thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartCentralcontrol */
void StartCentralcontrol(void *argument)
{
  /* USER CODE BEGIN StartCentralcontrol */
  /* Infinite loop */
  uint32_t pre=0;
  uint32_t tick=0;
  for (;;)
  {
      tick=HAL_GetTick();
      if (tick-pre>=333)/*weigou*/
        {
          pre=tick;
          transformer(0x55,0x00,0x00);
        }
      if (comm_ok&&(tick-last_rx>999))/*大狗叫*/
        {
          comm_ok=0;
          reset();
          OLED_show_value(5, "N");
          oled_update=1;
          angle=90;
          scan=0;
          scan_dir=1;
          angle_dir=1;
          k1_event=0;
      }
      else if (last_rx!=0&&comm_ok==0&&(tick-last_rx<=1200))/*恢复*/
      {
        comm_ok=1;
        reset();
        OLED_show_value(5,"Y");
        oled_update=1;
        angle=90;
        scan=0;
        scan_dir=1;
        angle_dir=1;
        k1_event=0;
      }
      if (comm_ok==0)
      {
        osDelay(1);
        continue;
      }
      if (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_10)==0&&judge==1)/*k2*/
      {
        flag2=1-flag2;
        a=0;
        c=0;
        d=0;
        key1=1;
        key2=1;
        key3=1;
        key4=1;
        __HAL_TIM_SetCompare(&htim3, TIM_CHANNEL_2, 0);
        __HAL_TIM_SetCompare(&htim3, TIM_CHANNEL_3, 0);
        scan=0;
        last_joy_x=0;
        last_joy_y=0;
        if(flag3)
        {
          angle=90;
          send_angle(angle);
        }
        transformer(2,0,0);
        OLED_show_value(2,flag2?"joystick":"K1");
        oled_update=1;
        judge=0;
      }
      if (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_8)==0&&judge==1)/*k3*/
      {
        flag3=1-flag3;
        transformer(3,0,0);
        if(flag3)
        {
          a=0;
          c=0;
          d=0;
          key1=1;
          key2=1;
          key3=1;
          key4=1;
          __HAL_TIM_SetCompare(&htim3, TIM_CHANNEL_2, 0);
          __HAL_TIM_SetCompare(&htim3, TIM_CHANNEL_3, 0);
          scan=0;
          angle=90;
          scan_dir=1;
          last_joy_x=0;
          last_joy_y=0;
          send_angle(angle);
        }
        else
        { 
          a=0;
          c=0;
          d=0;
          key1=1;
          key2=1;
          key3=1;
          key4=1;
          __HAL_TIM_SetCompare(&htim3, TIM_CHANNEL_2, 0);
          __HAL_TIM_SetCompare(&htim3, TIM_CHANNEL_3, 0);      
          scan = 0;
          last_joy_x=0;
          last_joy_y=0;
        }
        OLED_show_value(3,flag3?"Servo":"LED");
        oled_update=1;
        judge=0;
      }
      if(flag2==0&&flag3==0&&k1_event)
        {
          uint32_t dt=k1_duration;
          k1_event=0;
          if (dt>1000)/*长按*/
          {              
            b = 1 - b;
            transformer(0,(uint8_t)b,2);
          }
          else if(dt>30)/*短按*/
          {                
            a++;
            if(a>3)
            {
              a=0;
            }
          key1=0;
          key2=1;
          key3=1;
          key4=1;
          transformer(1,(uint8_t)a,0);
          OLED_show_value_u32(0,a);
          oled_update=1;
          if(a==0)
          {                    
            __HAL_TIM_SetCompare(&htim3, TIM_CHANNEL_2, 0);
            __HAL_TIM_SetCompare(&htim3, TIM_CHANNEL_3, 0);
          }
          }
        }
        if(flag2==0&&flag3==1&&k1_event)
        {
          uint32_t dt=k1_duration;
          k1_event = 0;
          if (dt>1000)/*changan*/
          {
            scan=1-scan;
            if(scan)
            {
              angle=90;
              scan_dir=1;
              send_angle(angle);
            }
          }
          else if(dt>30)/*daunan*/
          {                
            scan=0;
            if(angle_dir>0)
            {
              angle+=10;
              if (angle>=180)
              {
                angle=180;
                angle_dir=-1;
              }
              }
            else
            {
              if (angle<=0)
              {
                angle=0;
                angle_dir=1;
              }
              else
              {
                angle -= 10;
              }
              }
              send_angle(angle);
          }
        }
      if(flag2)/*yaogan*/
      {
      k1_event = 0;
      if(tick-joy_tick>=20)
      {
        uint8_t x=0;
        uint8_t y=0;
        uint16_t x_value;
        uint16_t y_value;
        joy_tick=tick;
        x_value = adc[0];
        y_value = adc[1];        /*siqv*/
        if (x_value>2350)
        {
          x=1;
        }
        else if(x_value<1750)
        {
          x=2;
        }
        if(y_value>2350)
        {
          y=1;
        }
        else if(y_value<1750)
        {
          y=2;
        }
        if (flag3==0)
        {
          if(x!=last_joy_x||y!=last_joy_y)
          {
            if(x==1)/*x+*/
            {                            
              a=2;
              c=0;
              d=1;
              key1=0;
              key2=1;
              key3=1;
              key4=1;
              transformer(2,3,2);
          }
          else if(x==2)/*x-*/
          {
            a=2;
            c=0;
            d=2;
            key1=1;
            key2=1;
            key3=1;
            key4=0;
            transformer(2,3,3);
        }
        else if(y==1)
        {/*y+*/
          a=0;
          c=1;
          d=0;
          key1=1;
          key2=1;
          key3=1;
          key4=1;
          __HAL_TIM_SetCompare(&htim3, TIM_CHANNEL_2, 0);
          __HAL_TIM_SetCompare(&htim3, TIM_CHANNEL_3, 0);
          transformer(2,3,0);
        }
        else if(y==2)/*y-*/
        {
          a=0;
          c=0;
          d=0;
          key1=1;
          key2=1;
          key3=1;
          key4=1;
          __HAL_TIM_SetCompare(&htim3, TIM_CHANNEL_2, 0);
           __HAL_TIM_SetCompare(&htim3, TIM_CHANNEL_3, 0);
          transformer(2,3,1);
        }
        else/*siqv*/
        {
          a=0;
          c=0;
          d=0;
          key1=1;
          key2=1;
          key3=1;
          key4=1;
          __HAL_TIM_SetCompare(&htim3, TIM_CHANNEL_2, 0);
          __HAL_TIM_SetCompare(&htim3, TIM_CHANNEL_3, 0);
          transformer(2,3,0);
        }
      }
      }
      else
      {
        if(y==1)
        {
          if(scan!=1)
          {
            scan=1;
            angle=90;
            scan_dir=1;
            send_angle(angle);
          }
      }
      else if(y==2)
      {
        if(scan!=2)
        {
          scan=2;
          angle=90;
          scan_dir=-1;
          send_angle(angle);
        }
      }
      else
      {
        scan=0;
      }
    }
    last_joy_x=x;
    last_joy_y=y;
    }
  }

    if (flag3==1&&(tick-servo_tick>=20))
    {
      servo_tick=tick;
      if(scan)
      {
        if (scan_dir>0)
        {
          angle+=5;
          if(angle>=180)
          {
            angle=180;
            scan_dir=-1;
          }
        }
        else
        {
          if (angle<=0)
        {
          angle=0;
          scan_dir=1;
        }
      else
      {
        angle-=5;
      }
    }
        send_angle(angle);
  }
    else if (flag2 == 1)
    {
      uint32_t target = 90;
      if(last_joy_x==1)
      {
        target = 180;
      }
      else if(last_joy_x==2)
      {
        target=0;
      }
      if(angle<target)
      {
        angle += 5;
        if (angle>target)
        {
        angle = target;
        }
      }
      else if (angle>target)
      {
        if(angle<=5)
        {
          angle=0;
        }
        else
        {
        angle -= 5;
        }
        if(angle<target)
        {
          angle=target;
        }
      }
        send_angle(angle);
      }
    }
        osDelay(1);
    }
  /* USER CODE END StartCentralcontrol */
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

