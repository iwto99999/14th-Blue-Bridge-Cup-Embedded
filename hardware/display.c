


/* Includejinn------------------------------------------------------------------*/
#include "stm32f10x.h"
#include "PWM.h"
#include "ADC.h"
#include "OLED.h"
#include "display.h"
#include "variables.h"
#include "key.h"
#include "systime.h"

/* 
    函数： OLED数据显示界面
    NOTE: 
            界面名称（DATA）、 PWM输出模式（M）、
             实时占空比（P）、实时速度（V）        
*/
void Data_Interface(void)
{    
    OLED_Clear();

    OLED_Printf_F(50,0,OLED_8X16,"DATA");                   // 界面名称（DATA）
    OLED_Printf_F(20,20,OLED_6X8,"M = %c",MODE_DISPLAY);            // PWM输出模式（M）
    OLED_Printf_F(20,30,OLED_6X8,"P = %.1f%%",(float)duty_realtime/10.0);            // 实时占空比（P）
    OLED_Printf_F(20, 40, OLED_6X8, "V = %.1f", speed_s);     // 实时速度（V）
	
    OLED_Update();
}

/* 
    函数： OLED参数显示界面
    NOTE: 
            界面名称（PARA）、 参数R和K的当前值，
            R值和K值有效范围1-10，整数        
*/
void Parameter_Interface(void)
{
    OLED_Clear();

    OLED_Printf_F(50,0,OLED_8X16,"PARA");                   
    OLED_Printf_F(20,20,OLED_6X8,"R = %d",para_R); 	 
    OLED_Printf_F(20,35,OLED_6X8,"K = %d",para_K);
	 if(RK_index == R_index)
    OLED_Printf_F(20,28,OLED_6X8,"-"); 
	 else
    OLED_Printf_F(20,43,OLED_6X8,"-"); 
	 

	OLED_Update();

}

/* 
    函数： OLED统计显示界面
    NOTE: 
            界面名称（RECD）、 PWM输出模式切换次数（N）、
            高频和低频模式下的速度最大值      
*/
void Record_Interface(void)
{
    OLED_Clear();

    OLED_Printf_F(50,0,OLED_8X16,"RECD");                   
    OLED_Printf_F(20,20,OLED_6X8,"N = %d",switch_num);            
    OLED_Printf_F(20,30,OLED_6X8,"MH = %.1f",max_speed_high);            
    OLED_Printf_F(20,40,OLED_6X8,"ML = %.1f", max_speed_low);     
	
    OLED_Update();
}

uint8_t Interface_switch(uint8_t Index)
{
    uint8_t Index_InF = Index;

    switch (Index_InF)
    {
    case data_index:
        Data_Interface();
        break;
    case para_index:
        Parameter_Interface();
        break;
    case recd_index:
        Record_Interface();
        break;  
    default:
        break;
    }
	 
	 return Index_InF;
}

static uint32_t last_refresh = 0;
void Refresh_Page(void)
{
    if(get_systime_ms() - last_refresh >= 20)
    {
        Interface_switch(index);
        last_refresh = get_systime_ms();
    }
    
}


