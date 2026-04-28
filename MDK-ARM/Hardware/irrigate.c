/****************************************************************************
 *	@作者	：				孙阳阳
 *	@创建日期	：	  2024年10月17日
 *	@最后更新日期：  2024年6月28日
 *	@所属	：				常熟理工学院
 *	@功能	：	      存放移动舵机相关的函数
 ****************************************************************************/

#include "irrigate.h"
uint32_t begin_time;
uint16_t cam_y = 1350;
//void A_i_irrigate(uint32_t time)
//{
//	begin_time=0;
//	HAL_Delay(300);
//	duoji_doing[2].cur=2180;//左侧
//	begin_time=HAL_GetTick(); 
//	HAL_Delay(10);
//	while(HAL_GetTick()-begin_time<time);
//	duoji_doing[2].cur=1500;
//}

//void A_r_irrigate(uint32_t time)
//{
//	begin_time=0;
//	HAL_Delay(300);
//	duoji_doing[2].cur=765;//右侧
//	begin_time=HAL_GetTick(); 
//	HAL_Delay(10);
//	while(HAL_GetTick()-begin_time<time);
//	duoji_doing[2].cur=1500;
//}

void A_i_irrigate_1(uint32_t time)
{
    begin_time=0;
    HAL_Delay(300);
    for(int i=1900;i<2490;i+=1)
    {
        duoji_doing[2].cur=i;//左侧 越大往左
        HAL_Delay(3);
        if(HAL_GPIO_ReadPin(red3_GPIO_Port,red3_Pin)==0)
        {
					duoji_doing[2].cur=i+5;
            break;
        }
    }
    HAL_Delay(10);
    duoji_doing[0].cur=1970;//减小往下动
    begin_time=HAL_GetTick(); 
    HAL_Delay(10);
    while(HAL_GetTick()-begin_time<time);
    
    duoji_doing[2].cur=1490;
    duoji_doing[0].cur=2400;

}

void A_r_irrigate_1(uint32_t time)
{
    begin_time=0;
    HAL_Delay(300);
    for(int i=1000;i>500;i-=1)
    {
        duoji_doing[2].cur=i;//右侧 越大往左
        HAL_Delay(3);
        if(HAL_GPIO_ReadPin(red3_GPIO_Port,red3_Pin)==0)
        {
					duoji_doing[2].cur=i-20;
            break;
        }
    }
    HAL_Delay(10);
    duoji_doing[0].cur=1970;//减小往下动
    begin_time=HAL_GetTick(); 
    HAL_Delay(10);
    while(HAL_GetTick()-begin_time<time);
    
    duoji_doing[2].cur=1490;
    duoji_doing[0].cur=2400;
}





void B_i_irrigate(uint32_t time)
{
	duoji_doing[1].cur=1380;
	begin_time=0;
	HAL_Delay(300);
	duoji_doing[2].cur=2150;//左侧
	duoji_doing[0].cur=1950;//减小往下动
	begin_time=HAL_GetTick(); 
	HAL_Delay(10);
	while(HAL_GetTick()-begin_time<time);
	duoji_doing[2].cur=1480;
	duoji_doing[0].cur=2400;
}

void B_r_irrigate(uint32_t time)
{
	duoji_doing[1].cur=1380;
	begin_time=0;
	HAL_Delay(300);
	duoji_doing[2].cur=780;//右侧
	duoji_doing[0].cur=1950;//减小往下动
	begin_time=HAL_GetTick(); 
	HAL_Delay(10);
	while(HAL_GetTick()-begin_time<time);
	duoji_doing[2].cur=1480;
	duoji_doing[0].cur=2400;

}

void C_l_Op_irrigate_qian(void)
{
	duoji_doing[2].cur=2170;//喷头x
	duoji_doing[0].cur=2005;//减小往下动 喷头y
	duoji_doing[3].cur=1350;//相机y
	HAL_Delay(500);
	duoji_doing[1].cur=2080;//相机x

}
void C_r_Op_irrigate_qian(void)
{
	duoji_doing[2].cur=800;//右侧
	duoji_doing[0].cur=1985;//减小往下动
	duoji_doing[3].cur=1350;
	HAL_Delay(500);
	duoji_doing[1].cur=530;//右侧	
}

void C_l_Op_irrigate_hou(void)
{
	duoji_doing[2].cur=2190;//喷头x
	duoji_doing[0].cur=2005;//减小往下动 喷头y
	duoji_doing[3].cur=1350;//相机y
	HAL_Delay(500);
	duoji_doing[1].cur=2080;//相机x
}
void C_r_Op_irrigate_hou(void)
{
	duoji_doing[2].cur=840;//右侧
	duoji_doing[0].cur=1985;//减小往下动
	duoji_doing[3].cur=1350;
	HAL_Delay(500);
	duoji_doing[1].cur=530;//右侧	
}

void C_In_irrigate(void)
{
	duoji_doing[1].cur=1330;	
	HAL_Delay(300);
	duoji_doing[0].cur=2400;//减小往下动
	duoji_doing[2].cur=1480;
}


void ABC_region(void)
{

	if(A_flag==1)
	{
		if(task==0x1A)
		{
			A_i_irrigate_1(5500);
			task=0x00;
		}
		else if(task==0x2A)
		{
			A_r_irrigate_1(5500);
			task=0x00;
		}
	}		
	else if(B_flag==1)//待改进
	{
		if(task==0x1B)
		{
			B_i_irrigate(6000);	
			task=0x00;			
		}
		else if(task==0x2B)
		{
			B_r_irrigate(6000);	
			task=0x00;			
		}		
	}
	else if(C_flag==1)
	{
		if(task==0x1C)
		{
			C_l_Op_irrigate_qian();	
			task=0x00;	
		}
		else if(task==0x2C)
		{
			C_r_Op_irrigate_qian();	
			task=0x00;			
		}
		else if(task==0x3C)
		{
			C_l_Op_irrigate_hou();	 //针对后退车身歪
			task=0x00;	
		}
		else if(task==0x4C)
		{
			C_r_Op_irrigate_hou();	 //针对后退车身歪
			task=0x00;			
		}
		else if(task==0x5C)
		{
			C_In_irrigate();	
			task=0x00;			
		}
	}
	
}


