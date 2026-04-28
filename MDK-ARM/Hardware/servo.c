/****************************************************************************
 *	@作者	：				笙歌凌缘
 *	@创建日期	：	  2023年7月24日
 *	@最后更新日期：  2024年6月28日
 *	@所属	：				常熟理工学院
 *	@功能	：	      存放舵机相关的函数
 *  @其他           duoji_doing[0]  >1500为向左
										duoji_doing[1]  <1500为向前
	                  duoji_doing[2]  >1500为向前
										duoji_doing[3]  >1500为向前
										duoji_doing[i].cur = 1500;为舵机垂直位置
										duoji_doing[i].cur取值范围为900-2100，每差100舵机偏移15°。
 ****************************************************************************/
#include "usart.h"
#include "servo.h"
#include <stdbool.h>  // 添加对布尔类型的支持
servo_t duoji_doing[DJ_NUM];
Servo_Receive Servo_receive_data;
int RST_flag=1;
float servo_num_3_angle=0; 
float servo_x,servo_z;
int last_distance;
int err;
uint8_t task;
int C_flag=0;
int B_flag=0,A_flag=0,D_flag=0;
int Timer_flag=20000;
int TimerOut;
int a=25;
int SB;
uint8_t A_area[8];
 uint8_t data = 0xAA;
/************************************
  @复位
  *************************************/
  void RST(void)
  {
	HAL_GPIO_WritePin(GPIOA,GPIO_PIN_6,GPIO_PIN_RESET);
	HAL_Delay(500);
	HAL_GPIO_WritePin(GPIOA,GPIO_PIN_6,GPIO_PIN_SET);
  }
 /************************************
  @测距
  *************************************/

float abs_float(float value)
{
    if (value > 0)
    {
        return value;
    }
    return (-value);
}

/***********************************************
    @功能介绍：	设置舵机每次增加的偏移量
    @函数参数：	 舵机编号
    @返回值：		无
 ***********************************************/
void servo_inc_offset(uint8_t index)
{
    int aim_temp;

    if (duoji_doing[index].inc != 0)
    {

        aim_temp = duoji_doing[index].aim;

        if (aim_temp > 2490)
        {
            aim_temp = 2490;
        }
        else if (aim_temp < 500)
        {
            aim_temp = 500;
        }

        if (abs_float(aim_temp - duoji_doing[index].cur) <= abs_float(duoji_doing[index].inc + duoji_doing[index].inc))
        {
            duoji_doing[index].cur = aim_temp;
            duoji_doing[index].inc = 0;
        }
        else
        {
            duoji_doing[index].cur += duoji_doing[index].inc;
        }
    }
}


/***********************************************
    @功能介绍：	设置舵机引脚电平
    @函数参数1：	index 要设置的舵机引脚索引
    @函数参数2：	level 要设置的舵机引脚电平，1为高，0为低
    @返回值：无
 ***********************************************/
void GPIO_Write(int num,int level)
{
		if(num==0)
		{
				if(level==0){HAL_GPIO_WritePin(Servo_Port0,Servo_Pin0,GPIO_PIN_RESET);}
				if(level==1){HAL_GPIO_WritePin(Servo_Port0,Servo_Pin0,GPIO_PIN_SET);}
		}
		if(num==1)
		{
				if(level==0){HAL_GPIO_WritePin(Servo_Port1,Servo_Pin1,GPIO_PIN_RESET);}
				if(level==1){HAL_GPIO_WritePin(Servo_Port1,Servo_Pin1,GPIO_PIN_SET);}
		}
		if(num==2)
		{
				if(level==0){HAL_GPIO_WritePin(Servo_Port2,Servo_Pin2,GPIO_PIN_RESET);}
				if(level==1){HAL_GPIO_WritePin(Servo_Port2,Servo_Pin2,GPIO_PIN_SET);}
		}
		if(num==3)
		{
				if(level==0) HAL_GPIO_WritePin(Servo_Port3, Servo_Pin3, GPIO_PIN_RESET);
				if(level==1) HAL_GPIO_WritePin(Servo_Port3, Servo_Pin3, GPIO_PIN_SET);
		}

}

/***********************************************
    @功能介绍： 	机械臂初始化
    @函数参数：   无
    @返回值     ：			无
 ***********************************************/
void servo_doing_init(void)//不变
{
		duoji_doing[0].aim=2400;duoji_doing[0].cur=2400;duoji_doing[0].inc=0;duoji_doing[0].time=5000;//越小越低 越大越上  喷头Y
		duoji_doing[1].aim=1385;duoji_doing[1].cur=1385;duoji_doing[1].inc=0;duoji_doing[1].time=5000;//越小越右 越大越左  相机X
		duoji_doing[2].aim=1480;duoji_doing[2].cur=1480;duoji_doing[2].inc=0;duoji_doing[2].time=5000;//云台          //1480 喷头X
		duoji_doing[3].aim=1410;duoji_doing[3].cur=1410;duoji_doing[3].inc=0;duoji_doing[3].time=5000;//越大越上台  //正常1350相机y
		HAL_TIM_Base_Start_IT(&htim2);
}


/***********************************************
@功能介绍：	通过串口三发送数据
@函数参数：	需要发送的数据（请见数据协议）
@返回值：		无
 ***********************************************/
void Servo_Tx(uint8_t data[]) //只有a区用到
{
		 HAL_UART_Transmit(&huart3,data,8,HAL_MAX_DELAY);
}

	/***********************************************
    @功能介绍： 	机械臂通信初始化
    @函数参数：   无
    @返回值：			无
 ***********************************************/
void servo_Rx_Init(void)
{
		HAL_UART_Receive_IT(&huart3,&Servo_receive_data.data,1);
}


/***********************************************
@功能介绍：串口3接收回调函数
@函数参数：无
@返回值：无
***********************************************/
void HAL_UART_ServoRxCallback(void)
{
	 // 检查接收到的数据是否为0x56，如果是，则设置接收标志
    if (Servo_receive_data.data == 0x56)
    {
        Servo_receive_data.Receive_Flag = 1;
    }
    // 如果设置了接收标志，继续处理数据
    if (Servo_receive_data.Receive_Flag == 1)
    {
        // 存储接收到的数据
        Servo_receive_data.Data[Servo_receive_data.num] = Servo_receive_data.data;//Servo_receive_data.num默认是0
        // 累计接收到的数据数量
        Servo_receive_data.num++;
        // 如果接收到两个字节的数据
        if (Servo_receive_data.num == 2)
        {
            // 根据第二个字节的数据内容，执行相应的操作
            if (Servo_receive_data.Data[1] == 0x30)
            {
//							for(int i=0;i<50;i++)
//							{
//								Servo_Tx(0x12);  // 发送某种命令
//							}
							MPU_unlock = 1;  // 解锁MPU
							A_flag=1;
            }
						else if(Servo_receive_data.Data[1] == 0x32)
						{
								B_flag = 1;
								A_flag = 0;
						}
            else if (Servo_receive_data.Data[1] == 0x31)
            {
								A_flag = 0;
                C_flag = 1;  // 设置某个条件标志
								B_flag = 0;
            }
            else
            {
                task = Servo_receive_data.Data[1];  // 设置任务标志
            }
            // 重置接收标志和计数器
            Servo_receive_data.Receive_Flag = 0;
            Servo_receive_data.num = 0;
        }
				if (task==0xAA)  //ZET6开机发送的0xAA 使其开始接收数据
				{
					HAL_UART_Transmit(&huart2,&data,1,HAL_MAX_DELAY);
					HAL_UART_Receive_IT(&huart2,A_area,8);
					task = 0x00;
				}	
				 // 重新启动UART接收中断
			__HAL_UART_CLEAR_FLAG(&huart3,UART_FLAG_RXNE);//软件手动清零
				HAL_UART_Receive_IT(&huart3, &Servo_receive_data.data, 1);
				
	}  
}

///***********************************************
//@功能介绍：定时器中断回调函数计算pwm波
//@函数参数：无
//@返回值：无
//***********************************************/
void HAL_TIM_ServoCallback(void)
{
	static uint8_t flag = 0;       // 用于切换PWM波的高低状态
	static uint8_t duoji_index1 = 0; // 舵机索引
	int temp;

	// 如果舵机索引达到4，则重置为0
	if (duoji_index1 == 4)
	{
			duoji_index1 = 0;
	}

	// 根据flag的状态，设置PWM波的高或低
	if (flag == 0)
	{
			// 设置定时器的自动重装载寄存器（ARR）为当前舵机位置
			TIM2->ARR = (unsigned int)(duoji_doing[duoji_index1].cur);
			// 设置GPIO，驱动舵机
			GPIO_Write(duoji_index1, 1);
			// 调整舵机位置
			servo_inc_offset(duoji_index1);
	}
	else
	{
			// 计算低状态的时间
			temp = 2500 - (unsigned int)(duoji_doing[duoji_index1].cur);
			TIM2->ARR = temp;
			// 设置GPIO，关闭舵机驱动
			GPIO_Write(duoji_index1, 0);
			// 切换到下一个舵机
			duoji_index1++;
	}
	// 切换flag的状态
	flag = !flag;
}
   

	 
//	 void HAL_TIM_ServoCallback(void)
//{
//    static uint8_t slot_cnt = 0;      // 当前槽号 0~7
//    const  uint8_t SLOT_MAX = 8;      // 20 ms / 2.5 ms = 8
//    const  uint8_t DJ_SLOT  = 4;      // 实际舵机槽数

//    /*---------------- 空闲槽 ----------------*/
//    if (slot_cnt >= DJ_SLOT)          // 4~7 号槽：空闲低电平
//    {
//        /* 把 3 路信号全部拉低，防止浮空 */
//        GPIO_Write(0, 0);
//        GPIO_Write(1, 0);
//        GPIO_Write(2, 0);
//				GPIO_Write(3, 0);
//        TIM2->ARR = 2500 - 1;         // 每个空闲槽 2.5 ms
//        slot_cnt++;
//        if (slot_cnt == SLOT_MAX)     // 跑完 8 槽 → 下一轮
//            slot_cnt = 0;
//        return;
//    }

//    /*---------------- 发脉冲槽 ----------------*/
//    static uint8_t flag = 0;          // 本槽内：0=高 1=低
//    uint8_t idx = slot_cnt;           // 槽号直接对应舵机号

//    if (flag == 0)                    // 高电平阶段
//    {
//        uint16_t high = duoji_doing[idx].cur;
//        if (high < 500)  high = 500;
//        if (high > 2500) high = 2500;

//        TIM2->ARR = high - 1;
//        GPIO_Write(idx, 1);
//        servo_inc_offset(idx);
//    }
//    else                              // 低电平阶段（同槽内余量）
//    {
//        uint16_t low = 2500 - duoji_doing[idx].cur;
//        TIM2->ARR = low - 1;
//        GPIO_Write(idx, 0);
//        /* 本舵机槽结束，切到下一槽 */
//        slot_cnt++;
//        if (slot_cnt == SLOT_MAX)
//            slot_cnt = 0;
//    }
//    flag = !flag;
//}

	 
	 
void HAL_UART_LoraRxCallback(void)
{
				if(A_area[0]==0xAF&&A_area[7]==0xFA){Servo_Tx(A_area);}
				else HAL_UART_Receive_IT(&huart2, A_area, 8);
}

