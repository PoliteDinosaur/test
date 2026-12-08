#include "dma.h"
#include "usart.h"
#include "gpio.h"
#include "remote_control.h"
data DATA;
uint8_t buf[512];
int channel[16];
uint8_t strat;
uint8_t flag;
uint8_t stop;
extern void RemoteControlInit(void){
  HAL_UARTEx_ReceiveToIdle_DMA(&huart3,buf,25);
  __HAL_DMA_DISABLE_IT(huart3.hdmarx,DMA_IT_HT);
}
void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart){
  if(huart==&huart3){
    HAL_UARTEx_ReceiveToIdle_DMA(&huart3,buf,25);
  __HAL_DMA_DISABLE_IT(huart3.hdmarx,DMA_IT_HT);
  }
}
void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size){
  if(huart==&huart3){
    strat=buf[0];
    bufTOchannel();
    flag=buf[23];
    stop=buf[24];
    DATA.rh  = channel[0];
    DATA.rv  = channel[1];
    DATA.lv  = channel[2];
    DATA.lh  = channel[3];
    DATA.VRA = channel[4];
    DATA.VRB = channel[5];
    DATA.SWA = channel[6];
    DATA.SWB = channel[7];
    DATA.SWC = channel[8];
    DATA.SWD = channel[9];
    DATA.protect = (flag>>3)&0x01;
    DATA.lose = (stop>>2)&0x01;
    HAL_UARTEx_ReceiveToIdle_DMA(&huart3,buf,25);
  __HAL_DMA_DISABLE_IT(huart3.hdmarx,DMA_IT_HT);
  }
}
void bufTOchannel(void){
  channel[0] =(((int16_t)buf[1]>>0|(int16_t)buf[2]<<8)&0x07FF)-1024;
  channel[1] =(((int16_t)buf[2]>>3|(int16_t)buf[3]<<5)&0x07FF)-1024;
  channel[2] =(((int16_t)buf[3]>>6|(int16_t)buf[4]<<2|(int16_t)buf[5]<<10)&0x07FF)-1024;
  channel[3] =(((int16_t)buf[5]>>1|(int16_t)buf[6]<<7)&0x07FF)-1024;
  channel[4] =(((int16_t)buf[6]>>4|(int16_t)buf[7]<<4)&0x07FF)-1024;
  channel[5] =(((int16_t)buf[7]>>7|(int16_t)buf[8]<<1|(int16_t)buf[9]<<9)&0x07FF)-1024;
  channel[6] =(((int16_t)buf[9]>>2|(int16_t)buf[10]<<6)&0x07FF)-1024;
  channel[7] =(((int16_t)buf[10]>>5|(int16_t)buf[11]<<3)&0x07FF)-1024;
  channel[8] =(((int16_t)buf[12]>>0|(int16_t)buf[13]<<8)&0x07FF)-1024;
  channel[9] =(((int16_t)buf[13]>>3|(int16_t)buf[14]<<5)&0x07FF)-1024;
}