#include "main.h"
#include "can.h"
typedef struct
{
  uint16_t ecd;
  int16_t  speed_rpm;
  int16_t  real_current;
  uint8_t  temperature;
  int16_t  real_current_handle;
  float    speed_aps;
  uint16_t last_ecd;
  float    angle_single_round;
  float    total_angle;
  int32_t  total_round;
}DJL_MOTOR_MEASURE;
typedef struct
{
  CAN_HandleTypeDef* can_handle;
  CAN_TxHeaderTypeDef txconf;
  uint32_t tx_id;
  uint32_t tx_mailbox;
  uint8_t  rx_buff[8];
  uint32_t rx_id;
  uint8_t  rx_len;
}CANInstance;
extern CANInstance motor1;
extern CANInstance motor2;
extern CANInstance motor3;
extern CANInstance motor4;
extern DJL_MOTOR_MEASURE motor1_measure;
extern DJL_MOTOR_MEASURE motor2_measure;
extern DJL_MOTOR_MEASURE motor3_measure;
extern DJL_MOTOR_MEASURE motor4_measure;
extern void MotorInit(CANInstance*motor,uint8_t i);
extern void MotorCurrentSend(const int16_t*current);
extern void CANinit(void);
extern uint8_t tx_buff[8];
void CANFIFOxCallback(CAN_HandleTypeDef *_hcan, uint32_t fifox);
void MotorDataRead(CANInstance*motor,DJL_MOTOR_MEASURE*motor_measure);