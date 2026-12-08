
#include "main.h"
extern void RemoteControlInit(void);
typedef struct{
  int16_t lh;
  int16_t lv;
  int16_t rh;
  int16_t rv;
  int16_t SWA;
  int16_t SWB;
  int16_t SWC;
  int16_t SWD;
  int16_t VRA;
  int16_t VRB;
  uint8_t protect;
  uint8_t lose;
}data;
extern data DATA;
extern void RemoteControlInit(void);
void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart);
void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size);
void bufTOchannel(void);