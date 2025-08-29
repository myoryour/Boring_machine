/*--------------------------------------*/

//压敏电阻的电压接入口          PA1

/*----------------------------------------*/


#ifndef _DAC_DMA_H_
#define _ADC_DMA_H_



#include "stm32f4xx.h"

// 定义ADC DMA相关变量
#define ADC_DMA_BUFFER_SIZE 100


extern uint16_t adc_dma_buffer[ADC_DMA_BUFFER_SIZE];



void ADC_DMA_Config(void);
void ADC_DMA_StartSingleConversion(void);



#endif

