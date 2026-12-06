/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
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
#include "main.h"
#include "cmsis_os.h"
#include "dma.h"
#include "i2c.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "OLED.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
uint8_t Rx_Data[3]={0};
volatile uint32_t key1=0;
volatile uint32_t key2=1;
volatile uint32_t key3=1;
volatile uint32_t key4=1;
volatile uint16_t adc[2]={0};
uint8_t Tx_Data[3]={0};
volatile uint32_t flag1=0;
volatile uint32_t flag2=0;
volatile uint32_t flag3=0;
volatile uint32_t b=0;
volatile uint32_t a=0;
volatile uint32_t c=0;
volatile uint32_t d=0;
volatile uint32_t degree=0;
volatile uint16_t pwm=1500;
volatile uint32_t Servo=0;
volatile uint32_t servo_trigger=0;
volatile uint32_t dg=90;
volatile uint32_t cnt=0;
volatile uint32_t last_rx=0;
volatile uint8_t  comm_ok=0;
volatile int oled_update=0;
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
void cntdegree(volatile uint16_t*);
void ERRORprotect(void);
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
void MX_FREERTOS_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
void reset(void)
{
    a=0;
    b=0;
    c=0;
    d=0;
    flag1=0;
    flag2=0;
    flag3=0;
    key1=0;
    key2=1;
    key3=1;
    key4=1;
    cnt=0;
    pwm=1500;
    dg=90;
    Servo=0;
    servo_trigger=0;
    degree=0;
    __HAL_TIM_SetCompare(&htim3, TIM_CHANNEL_2, 0);
    __HAL_TIM_SetCompare(&htim3, TIM_CHANNEL_3, 0);
    __HAL_TIM_SetCompare(&htim2, TIM_CHANNEL_1, 1500);
    OLED_show_value(0, "0");
    OLED_show_value(1, "90");
    OLED_show_value(2, "K1");
    OLED_show_value(3, "LED");
    OLED_show_value(4, "0");
}
void transformer(uint8_t a,uint8_t b,uint8_t c){
  Tx_Data[0]=a;
  Tx_Data[1]=b;
  Tx_Data[2]=c;
  HAL_UART_Transmit(&huart1,Tx_Data,3,10);
}
void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart){
  if(huart==&huart1){
    HAL_UARTEx_ReceiveToIdle_DMA(&huart1,Rx_Data,3);
  __HAL_DMA_DISABLE_IT(huart1.hdmarx,DMA_IT_HT);
  }
}
void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size){
  if (huart==&huart1){
    last_rx=HAL_GetTick();
    if (Rx_Data[0]==0x5A)
    {
      comm_ok=0;
    }
    else if(Rx_Data[0]!=0x55)
    {
      switch (Rx_Data[0])
      {
      case 0: /*k1led*/
        if(Rx_Data[2]==2)
        {
          b=Rx_Data[1];
        }
        else if(Rx_Data[1]==1&&Rx_Data[2]==0)
        {
          key3=0;
        }
        else if(Rx_Data[1]==0&&Rx_Data[2]==1)
        {
          key4=0;
        }
        else if(Rx_Data[1]==0&&Rx_Data[2]==0)
        {
          key2=0;
        }
        break;
      case 1: /*k1ledduoji*/
        if(Rx_Data[2]==0)
        {
          a=Rx_Data[1];
          if(a>3) a=3;
          if(a==0)
          {
            key3=1;
            key4=1;
            __HAL_TIM_SetCompare(&htim3, TIM_CHANNEL_2, 0);
            __HAL_TIM_SetCompare(&htim3, TIM_CHANNEL_3, 0);
          }
          OLED_show_value_u32(0,a);
          oled_update=1;
        }
        else if(Rx_Data[2]==1)
        {
          dg=Rx_Data[1];
          if(dg>180) dg=180;
          OLED_show_value_u32(1,dg);
          oled_update=1;
        }
        else if(Rx_Data[2]==2)
        {
          cnt=Rx_Data[1];
          if(cnt>9) cnt=0;
          OLED_show_value_u32(4,cnt);
          oled_update=1;
        }
        break;
      case 2: /*k2led*/
        if(Rx_Data[1]==0&&Rx_Data[2]==0)
        {
          flag2=1-flag2;
          a=0;
          c=0;
          d=0;
          key3=1;
          key4=1;
          __HAL_TIM_SetCompare(&htim3, TIM_CHANNEL_2, 0);
          __HAL_TIM_SetCompare(&htim3, TIM_CHANNEL_3, 0);
          OLED_show_value(2, flag2 ? "joystick" : "K1");
          oled_update=1;
        }
        else if(flag3==0)
        {
          if(Rx_Data[1]==3&&Rx_Data[2]==2)
          {
            a=2;
            c=0;
            d=1;
            key3=1;
            key4=1;
            OLED_show_value_u32(0,a);
            oled_update=1;
          }
          else if(Rx_Data[1]==3&&Rx_Data[2]==3)
          {
            a=2;
            c=0;
            d=2;
            key3=1;
            key4=0;
            OLED_show_value_u32(0,a);
            oled_update=1;
          }
          else if(Rx_Data[1]==3&&Rx_Data[2]==1)
          {
            a=0;
            c=1;
            d=0;
            key3=1;
            key4=1;
            __HAL_TIM_SetCompare(&htim3, TIM_CHANNEL_2, 0);
            __HAL_TIM_SetCompare(&htim3, TIM_CHANNEL_3, 0);
            OLED_show_value_u32(0,a);
            oled_update=1;
          }
          else if(Rx_Data[1]==3&&Rx_Data[2]==0)
          {
            a=0;
            c=0;
            d=0;
            key3=1;
            key4=1;
            __HAL_TIM_SetCompare(&htim3, TIM_CHANNEL_2, 0);
            __HAL_TIM_SetCompare(&htim3, TIM_CHANNEL_3, 0);
            OLED_show_value_u32(0,a);
            oled_update=1;
          }
        }
        break;
      case 3: /*k3*/
        if(Rx_Data[1]==0&&Rx_Data[2]==0)
        {
          flag3=1-flag3;
          if(flag3)
          {
            a=0;
            c=0;
            d=0;
            key3=1;
            key4=1;
            __HAL_TIM_SetCompare(&htim3, TIM_CHANNEL_2, 0);
            __HAL_TIM_SetCompare(&htim3, TIM_CHANNEL_3, 0);
            OLED_show_value_u32(0,a);
          }
          OLED_show_value(3, flag3 ? "Servo" : "LED");
          oled_update=1;
        }
        break;
      case 4:
        break;
      }
    }
  }
  HAL_UARTEx_ReceiveToIdle_DMA(&huart1,Rx_Data,3);
  __HAL_DMA_DISABLE_IT(huart1.hdmarx,DMA_IT_HT);
}
void cntdegree(volatile uint16_t* pwm){
  static uint16_t direction=1;
  *pwm=1500;
      if(direction){
        if(*pwm!=2500){
        *pwm+=111;
        dg+=10;
        OLED_show_value_u32(1,dg);
        oled_update=1;
        if(*pwm>=2500){
          *pwm=2500;
          direction=1-direction;
        }
      }
      }else{
        if(*pwm!=500){
        *pwm-=111;
        dg-=10;
        OLED_show_value_u32(1,dg);
        oled_update=1;
        if(*pwm<=500){
          *pwm=500;
          direction=1-direction;
        }
      }
    }
  __HAL_TIM_SetCompare(&htim2, TIM_CHANNEL_1, *pwm);
}
void ERRORprotect(void){

}
/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */
  HAL_Delay(500);
  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_DMA_Init();
  MX_I2C1_Init();
  MX_TIM3_Init();
  MX_USART1_UART_Init();
  MX_TIM2_Init();
  /* USER CODE BEGIN 2 */
  HAL_TIM_Base_Start(&htim3);
  HAL_TIM_PWM_Start(&htim3,TIM_CHANNEL_2);
  HAL_TIM_PWM_Start(&htim3,TIM_CHANNEL_3);
  HAL_TIM_PWM_Start(&htim2,TIM_CHANNEL_1);
  __HAL_TIM_SetCompare(&htim2, TIM_CHANNEL_1, 1500);
  HAL_Delay(200); 
  OLED_init();
  OLED_display_on();
  OLED_LOGO();
  HAL_Delay(1000);
  OLED_operate_gram(PEN_CLEAR);
  OLED_show_labels();
  OLED_show_value(0, "0");       
  OLED_show_value(1, "90");
  OLED_show_value(2, "K1");      
  OLED_show_value(3, "LED");  
  OLED_show_value(4, "0");      
  OLED_show_value(5, "N");      
  OLED_refresh_gram(); 
  HAL_UARTEx_ReceiveToIdle_DMA(&huart1, Rx_Data, 3);
  __HAL_DMA_DISABLE_IT(huart1.hdmarx, DMA_IT_HT);
  transformer(0x5A, 0x00, 0x00);
  HAL_Delay(5);
  transformer(0x5A, 0x00, 0x00);
  /* USER CODE END 2 */

  /* Init scheduler */
  osKernelInitialize();  /* Call init function for freertos objects (in cmsis_os2.c) */
  MX_FREERTOS_Init();

  /* Start scheduler */
  osKernelStart();

  /* We should never get here as control is now taken by the scheduler */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
}
  
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
