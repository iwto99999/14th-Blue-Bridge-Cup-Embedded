#include "stm32f10x.h"                 
#include "PWM.h"
#include "IC.h"
#include "ADC.h"
#include "my_usart.h"
#include "key.h"
#include "systime.h"
#include "OLED.h"
#include "display.h"
#include "led.h"

/* USER CODE BEGIN Init */

uint8_t switch_flag = 0;   			// 模式切换标志位
uint32_t Current_TIME = 0; 			// 当前时间
uint32_t Last_TIME = 0;	   			// 记录模式切換的
uint32_t Last_time_duty = 0; 		// 占空比的
uint32_t Last_time_speed = 0; 		// 测量最大速度的
uint8_t  Current_MODE = low_mode;
uint8_t  Target_MODE  = low_mode;
uint8_t  mode_lock = 0;
uint8_t  duty_lock = 0;
char MODE_DISPLAY = 'L';
uint16_t switch_num = 0;			// 切换次数
uint8_t para_R = 1;					// 参数R
uint8_t para_K = 1;					// 参数K
float speed_s = 0;
uint16_t duty_realtime = 100;
uint32_t led_LastTime = 0;
float max_speed_low = 0.0;
float max_speed_high = 0.0;
float Last_SPEED = 0.0;
uint8_t speed_record = 0;
uint8_t now_mode = low_mode;
/* USER CODE END Init */



int main(void)
{
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	APP_USART_Init();
	led_init();
	driv_ADC_Init();
	TIM1_INIT();
	driv_TIM2_Init();
	driv_TIM4_Init();
	TIM3_INIT();
	key_init();

	OLED_Init();
	OLED_Clear();
	Data_Interface();
	
	while(1)
	{
		key_event_scan();
		key_event_process();


		// 1.模式切换
		if(switch_flag == 1)
		{
			if(PWM_Freq(Target_MODE) == Switching_completed)
			{
				Current_MODE = Target_MODE;
				switch_flag  = 0;
				if(MODE_DISPLAY == 'H')
				{
					MODE_DISPLAY = 'L';
				} 
				else
				MODE_DISPLAY = 'H';
			}
		}
		if(mode_lock == 1)
		{
			if(get_systime_ms() - Last_TIME >= 5000)
			{
				mode_lock = 0;
				switch_num++;
			}
		}

		/* #2. 占空比调节  */
		if((switch_flag != 1) && (mode_lock != 1) && (duty_lock == 0))
		{
			duty_realtime = duty_change(Current_MODE);
		}
		
		/* #3. 速度测量  */

		speed_s = Speed_Measure();

		// 判断是否在记录速度
		if(speed_record == 0)
		{
			Last_SPEED = speed_s;
			Last_time_speed = get_systime_ms();
			now_mode = Current_MODE;
			speed_record = 1;
		}
		else
		{
			// 大于0.1视为速度变化
			if( (speed_s - Last_SPEED > 0.1)||(now_mode != Current_MODE) )
			{
				speed_record = 0;
			}
			// 速度足够2s 纳入统计
			else if(get_systime_ms() - Last_time_speed >= 2000)
			{
				if(Current_MODE == low_mode)
				{
					max_speed_low = Last_SPEED;
				}
				else if(Current_MODE == high_mode)
				{
					max_speed_high = Last_SPEED;
				}
			}
		}

		/* #3. LED  */
		// LED1
		if(index == data_index)
		{
			led1_Toggle(Bit_SET);
		}
		else
		{
			led1_Toggle(Bit_RESET);
		}

		// LED3
		if(duty_lock == 1)
		{
			led3_Toggle(Bit_SET);
		}
		else
		{
			led3_Toggle(Bit_RESET);
		}

		// LED2
		if(switch_flag == 1)
		{
			led2_Blink(1);
		}
		else if(PWM_Freq(Target_MODE) == Switching_completed)
		{
			led2_Blink(0);
		}
		
		/* #5. 界面刷新 */
		Refresh_Page();
	}

}



