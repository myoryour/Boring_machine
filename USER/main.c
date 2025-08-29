#include "stm32f4xx_conf.h"
#include "stm32f4xx_it.h"
#include "stm32f4xx.h"
#include <stdio.h>       //C语言头文件


#include "printf.h"
#include "system.h"
#include "tim.h"
#include "direction_gpio.h"
#include "adc_dma.h"






int main(void)
{                       
	SysTick_Init(210000);	//系统时钟初始化
	USART1_Init();			//串口打印

	//	1s-----1000个方波----占空比50%

	TIM1_Config();     //x1转动初始化
	TIM8_Config();     //x2转动初始化
	TIM3_Config();     //y转动初始化
	TIM4_Config();     //z转动初始化
	TIM5_Config();     //device转动初始化
	
	GPIO_Config();	   //控制方向配置初始化		初始全为0，设为正转，1为反转

	ADC_DMA_Config();	//获取压敏电阻数据配置初始化
	

     

	while(1)
		{
			printf("6666666\r\n");
			delay_ms(500);
		
		
		}			 


}








