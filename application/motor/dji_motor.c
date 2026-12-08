#include "main.h"
#include "can.h"
#include "math.h"
#include <memory.h>
#include <stdlib.h>
#include "dji_motor.h"
#include "dma.h"
#include "usart.h"
#include "gpio.h"
#include "pid.h"
CANInstance motor1;/*0x201*/
CANInstance motor2;/*0x202*/
CANInstance motor3;/*0x203*/
CANInstance motor4;/*0x204*/
DJL_MOTOR_MEASURE motor1_measure;
DJL_MOTOR_MEASURE motor2_measure;
DJL_MOTOR_MEASURE motor3_measure;
DJL_MOTOR_MEASURE motor4_measure;
uint8_t tx_buff[8]={0};
float current_fitter = 0.1f;
void MotorDataProcess(CANInstance*motor,DJL_MOTOR_MEASURE*motor_measure,uint8_t*can_rx_buff,CAN_HandleTypeDef *_hcan,CAN_RxHeaderTypeDef*rxconf){
    if (_hcan == motor->can_handle)
        {
            motor->rx_len = rxconf->DLC;                      
            memcpy(motor->rx_buff, can_rx_buff, rxconf->DLC); 
            motor_measure->last_ecd = motor_measure->ecd;
            MotorDataRead(motor,motor_measure);
            motor_measure->angle_single_round = (360.0f/8192) * (float)motor_measure->ecd;
            motor_measure->speed_aps = (1.0f - 0.85f) * motor_measure->speed_aps + 0.85f * (360.0f / 60.0f) * (float)motor_measure->speed_rpm;
            motor_measure->real_current_handle = (1.0f - current_fitter) * motor_measure->real_current_handle + current_fitter * (float)motor_measure->real_current;
            if (motor_measure->ecd - motor_measure->last_ecd > 4096)
                motor_measure->total_round--;
            else if (motor_measure->ecd - motor_measure->last_ecd < -4096)
                motor_measure->total_round++;
            motor_measure->total_angle = motor_measure->total_round * 360 + motor_measure->angle_single_round;
        }
}
void MotorInit(CANInstance*motor,uint8_t i){
motor->txconf.StdId = 0x200;
motor->txconf.IDE = CAN_ID_STD;
motor->txconf.RTR = CAN_RTR_DATA;
motor->txconf.DLC = 8;
motor->can_handle = &hcan1;
motor->tx_id = 0x200;
motor->rx_id = 0x201+i;
CAN_FilterTypeDef can_filter_conf;
static uint8_t can1_filter_idx = 0,can2_filter_idx=14;
can_filter_conf.FilterMode = CAN_FILTERMODE_IDLIST;
can_filter_conf.FilterScale = CAN_FILTERSCALE_16BIT;
can_filter_conf.FilterFIFOAssignment = (motor->rx_id & 1) ? CAN_RX_FIFO0 : CAN_RX_FIFO1;//fifo0
can_filter_conf.SlaveStartFilterBank = 14;
can_filter_conf.FilterIdHigh = motor->rx_id << 5;
can_filter_conf.FilterIdLow = motor->rx_id << 5;
can_filter_conf.FilterMaskIdHigh = motor->rx_id << 5;
can_filter_conf.FilterMaskIdLow  = motor->rx_id << 5;
can_filter_conf.FilterBank = motor->can_handle == &hcan1 ? (can1_filter_idx++) : (can2_filter_idx++);
can_filter_conf.FilterActivation = CAN_FILTER_ENABLE;
HAL_CAN_ConfigFilter(motor->can_handle, &can_filter_conf);
}
void CANinit(void){
HAL_CAN_Start(&hcan1);
HAL_CAN_ActivateNotification(&hcan1,CAN_IT_RX_FIFO0_MSG_PENDING);
HAL_CAN_ActivateNotification(&hcan1,CAN_IT_RX_FIFO1_MSG_PENDING);
}
void MotorDataRead(CANInstance*motor,DJL_MOTOR_MEASURE*motor_measure){
motor_measure->ecd          = (uint16_t)((motor->rx_buff[0] << 8) | motor->rx_buff[1]);
motor_measure->speed_rpm    = (int16_t) ((motor->rx_buff[2] << 8) | motor->rx_buff[3]);
motor_measure->real_current = (int16_t) ((motor->rx_buff[4] << 8) | motor->rx_buff[5]);
motor_measure->temperature  =  motor->rx_buff[6];
}
void CANFIFOxCallback(CAN_HandleTypeDef *_hcan, uint32_t fifox)
{
    static CAN_RxHeaderTypeDef rxconf; 
    uint8_t can_rx_buff[8];
    while (HAL_CAN_GetRxFifoFillLevel(_hcan, fifox)) 
    {
        HAL_CAN_GetRxMessage(_hcan, fifox, &rxconf, can_rx_buff);
        uint8_t idx=rxconf.StdId-0x201; 
        switch (idx)
        {
        case 0:
        MotorDataProcess(&motor1,&motor1_measure,can_rx_buff,_hcan,&rxconf);
        break;
        case 1:
        MotorDataProcess(&motor2,&motor2_measure,can_rx_buff,_hcan,&rxconf);
        break;
        case 2:
        MotorDataProcess(&motor3,&motor3_measure,can_rx_buff,_hcan,&rxconf);
        break;
        case 3:
        MotorDataProcess(&motor4,&motor4_measure,can_rx_buff,_hcan,&rxconf);
        break;
        default:
            break;
        }        
    }
}
extern void MotorCurrentSend(const int16_t* current){
    CAN_HandleTypeDef *hcan=motor1.can_handle;
    if(HAL_CAN_GetTxMailboxesFreeLevel(hcan)==0)
    {
        return; 
    }
    if(HAL_CAN_GetTxMailboxesFreeLevel(motor1.can_handle) != 0){
    for(int i=0;i<4;i++){
        tx_buff[2*i]=(uint8_t)(current[i] >> 8);
        tx_buff[2*i+1]=(uint8_t)(current[i] & 0x00ff);
    }
    HAL_CAN_AddTxMessage(motor1.can_handle, &motor1.txconf,tx_buff, &motor1.tx_mailbox);
    }
}
void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan){
  CANFIFOxCallback(hcan, CAN_RX_FIFO0);
}
void HAL_CAN_RxFifo1MsgPendingCallback(CAN_HandleTypeDef *hcan){
  CANFIFOxCallback(hcan, CAN_RX_FIFO1);
}
