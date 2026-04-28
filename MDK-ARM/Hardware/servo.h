#ifndef __SERVO_H__
#define __SERVO_H__
#define DJ_NUM 4 
#include "main.h"
#include "tim.h"

#define Servo_Port0 GPIOA
#define Servo_Pin0  GPIO_PIN_11
#define Servo_Port1 GPIOA
#define Servo_Pin1  GPIO_PIN_12
#define Servo_Port2 GPIOB
#define Servo_Pin2  GPIO_PIN_12
#define Servo_Port3 GPIOB
#define Servo_Pin3  GPIO_PIN_13
#define PI 3.1415926535
#define Left_On 1
#define Left_Down 2
#define Right_On 3
#define Right_Down 4
#define C_Left 5
#define C_Right 6


typedef struct
{
    uint16_t aim;  // 目标值，可能是角度或其他指标
    uint16_t time; // 达到目标值所需的时间
    float cur;     // 当前值
    float inc;     // 每次更新时的增量
} servo_t;  // 舵机状态结构体

typedef struct
{
    uint8_t data;         // 接收到的数据
    int Receive_Flag;     // 数据接收标志
    uint8_t Data[2];      // 存储接收到的数据
    int num;              // 接收到的数据数量
} Servo_Receive;  // 舵机数据接收结构体
extern servo_t duoji_doing[DJ_NUM];  // 动态数组，存储每个舵机的状态
extern int C_flag;                   // 通用标志位，具体用途需根据上下文确定
extern int B_flag;
extern int A_flag,D_flag;
extern int RST_flag;
extern int Timer_flag;
extern int TimerOut;
extern int SB;
extern uint8_t task;
/* 舵机相关函数 */
void servo_Rx_Init(void);  // 通信接收初始化
void servo_doing_init(void);  // 舵机动作初始化
float abs_float(float value);  // 计算浮点数的绝对值

//void duoji_doing_set(uint8_t index, int aim, int time);  // 设置指定舵机的目标与时间
void Servo_Tx(uint8_t data[]);  // 通过通信发送数据
void HAL_TIM_ServoCallback(void);  // 定时器舵机回调函数
void HAL_UART_ServoRxCallback(void);  // UART接收中断回调函数处理pwm信号
void RST(void);
void HAL_UART_LoraRxCallback(void);

#endif
