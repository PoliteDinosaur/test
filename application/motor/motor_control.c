#include "tim.h"
#include "pid.h"
#include "dji_motor.h"
#include "remote_control.h"
#include "motor_control.h"
#include "math.h"
#include "stdlib.h"
float angle_ref;
float angle_measure;
float angle_output;
float speed_ref;
float speed_measure;
float speed_output;
int16_t output[4]={0};
uint32_t time_cnt = 0;
typedef struct{
    float speed_ref;
    float speed_measure;
    float speed_output;
    PIDInstance speed_PID;
}MOTORDATA;
MOTORDATA motordata1;
MOTORDATA motordata2;
MOTORDATA motordata3;
MOTORDATA motordata4;
void motorstop(MOTORDATA*motordata,DJL_MOTOR_MEASURE*motor_measure){
    motordata->speed_ref=0;
    motordata->speed_measure = motor_measure->speed_aps;                             
    motordata->speed_output = PIDCalculate(&(motordata->speed_PID), motordata->speed_measure, motordata->speed_ref);
}
void motorcontrol(MOTORDATA*motordata,DJL_MOTOR_MEASURE*motor_measure,uint8_t num){
    switch (num)
    {
    case 1:
    motordata->speed_ref=-((float)(DATA.rh)/784.0f*12000.0f)+M_SQRT1_2*(((float)(DATA.lh)/784.0f*15000.0f)+((float)(DATA.lv)/784.0f * 15000.0f));
        break;
    case 2:
    motordata->speed_ref=-((float)(DATA.rh)/784.0f*12000.0f)-M_SQRT1_2*(((float)(DATA.lv)/784.0f*15000.0f)+((float)(DATA.lh)/784.0f * 15000.0f));
    break;
    case 3:
    motordata->speed_ref=-((float)(DATA.rh)/784.0f*12000.0f)+M_SQRT1_2*(((float)(DATA.lh)/784.0f*15000.0f)-((float)(DATA.lv)/784.0f * 15000.0f));
    break;
    case 4:
    motordata->speed_ref=-((float)(DATA.rh)/784.0f*12000.0f)+M_SQRT1_2*(((float)(DATA.lv)/784.0f*15000.0f)-((float)(DATA.lh)/784.0f * 15000.0f));
    break;
    default:
        break;
    }          
    motordata->speed_measure = motor_measure->speed_aps;                             
    motordata->speed_output = PIDCalculate(&(motordata->speed_PID), motordata->speed_measure, motordata->speed_ref);
}
void MotorControlInit(void)
{
    PID_Init_Config_s speed_pid_config = {
        .Kp = 2.0f,            
        .Ki = 10.0f,         
        .MaxOut = 8000.0f,
        .IntegralLimit = 3000.0f
    };
    /*PID_Init_Config_s angle_pid_config = {
        .Kp = 0.0f,           
        .Ki = 0.0f,         
        .Kd = 0.0f,       
        .MaxOut = 3000.0f,
        .IntegralLimit = 0.0f
    };*/
    PIDInit(&(motordata1.speed_PID), &speed_pid_config, 0.001f);
    PIDInit(&(motordata2.speed_PID), &speed_pid_config, 0.001f);
    PIDInit(&(motordata3.speed_PID), &speed_pid_config, 0.001f);
    PIDInit(&(motordata4.speed_PID), &speed_pid_config, 0.001f);
    HAL_TIM_Base_Start_IT(&htim6); 
}
void MotorControlTask(void)
{
    if(DATA.SWA > 0)
    {
        if (DATA.SWB > 0)          /*速度环控制*/
        {
            if(abs(DATA.rh)>100||abs(DATA.lh)>100||abs(DATA.lv)>100){
            motorcontrol(&motordata1,&motor1_measure,1);
            motorcontrol(&motordata2,&motor2_measure,2);
            motorcontrol(&motordata3,&motor3_measure,3);
            motorcontrol(&motordata4,&motor4_measure,4);
        }else{
            motordata1.speed_output=0;
            motordata2.speed_output=0;
            motordata3.speed_output=0;
            motordata4.speed_output=0;
        }
    }
            /*else if (DATA.SWC < 0)  
            {
                time_cnt++;
                if(time_cnt >= 5000)    
                {
                    if(speed_ref >= 0)    speed_ref = -3000;
                    else if(speed_ref < 0)  speed_ref = 3000;
                    time_cnt = 0;
                }
                speed_measure = motor1_measure.speed_aps;                             
                speed_output = PIDCalculate(&speed_PID, speed_measure, speed_ref);
            }               */          
            else if (DATA.SWB < 0)     /*急停*/
        {
            motorstop(&motordata1,&motor1_measure);
            motorstop(&motordata2,&motor2_measure);
            motorstop(&motordata3,&motor3_measure);
            motorstop(&motordata4,&motor4_measure);
            /*if(DATA.SWC > 0)
            {
                angle_ref += (float)(DATA.rh) / 784.0f * 360.0f * 0.001f;  
                angle_measure = motor1_measure.total_angle;                          
                angle_output = PIDCalculate(&angle_PID, angle_measure, angle_ref);
                
                speed_ref = angle_output;                                            
                speed_measure = motor1_measure.speed_aps;                            
                speed_output = PIDCalculate(&speed_PID, speed_measure, speed_ref);
            }
                        else if (DATA.SWC < 0)
            {
                time_cnt++;
                if(time_cnt >= 5000)        // 5s切换一次
                {
                    if(angle_ref >= 0)      angle_ref = -180;
                    else if(angle_ref < 0)  angle_ref = 180;
                    time_cnt = 0;
                }
                angle_measure = motor1_measure.total_angle;                          
                angle_output = PIDCalculate(&angle_PID, angle_measure, angle_ref);

                speed_ref = angle_output;                                            
                speed_measure = motor1_measure.speed_aps;                            
                speed_output = PIDCalculate(&speed_PID, speed_measure, speed_ref);
            }*/
        }else{
            motordata1.speed_output=0;
            motordata2.speed_output=0;
            motordata3.speed_output=0;
            motordata4.speed_output=0;
        }       
         // 发送电流给电机
        output[0]=(int16_t)(motordata1.speed_output);
        output[1]=(int16_t)(motordata2.speed_output);
        output[2]=(int16_t)(motordata3.speed_output);
        output[3]=(int16_t)(motordata4.speed_output);
        MotorCurrentSend(output);
    }
    else
    {
        // 失能电机
        int16_t current[4]={0,0,0,0};
        MotorCurrentSend(current);
        // 清除PID
        PIDClear(&(motordata1.speed_PID));
        PIDClear(&(motordata2.speed_PID));
        PIDClear(&(motordata3.speed_PID));
        PIDClear(&(motordata4.speed_PID));
    }
}