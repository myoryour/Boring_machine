#include "system.h"



void SysTick_Handler(void)    //时间控制
{
}  

void SysTick_Init(u32 clock)
{
    
    SysTick_CLKSourceConfig(SysTick_CLKSource_HCLK_Div8);
		SysTick_Config(clock);
}



void delay_ms(volatile u16 time)
{
	uint32_t start = SysTick->VAL;
		while(time--) {
			while((start - SysTick->VAL) < (SystemCoreClock/1000));
			start = SysTick->VAL;
		}
}





