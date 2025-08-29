#include "adc_dma.h"



uint16_t adc_dma_buffer[ADC_DMA_BUFFER_SIZE];

void ADC_DMA_Config(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    ADC_CommonInitTypeDef ADC_CommonInitStructure;
    ADC_InitTypeDef ADC_InitStructure;
    DMA_InitTypeDef DMA_InitStructure;
    TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;
    
    // 1. 使能时钟
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA, ENABLE);  // 使能GPIOA时钟
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_DMA2, ENABLE);   // 使能DMA2时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC1, ENABLE);   // 使能ADC1时钟
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);   // 使能TIM2时钟
    
    // 2. 配置GPIO - 使用PA1 (ADC1通道1)
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AN;
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;
    GPIO_Init(GPIOA, &GPIO_InitStructure);
    
    // 3. 配置DMA2 Stream0 (ADC1使用DMA2 Stream0/Channel0)
    DMA_DeInit(DMA2_Stream0);
    DMA_InitStructure.DMA_Channel = DMA_Channel_0;
    DMA_InitStructure.DMA_PeripheralBaseAddr = (uint32_t)&ADC1->DR;
    DMA_InitStructure.DMA_Memory0BaseAddr = (uint32_t)adc_dma_buffer;
    DMA_InitStructure.DMA_DIR = DMA_DIR_PeripheralToMemory;
    DMA_InitStructure.DMA_BufferSize = ADC_DMA_BUFFER_SIZE;
    DMA_InitStructure.DMA_PeripheralInc = DMA_PeripheralInc_Disable;
    DMA_InitStructure.DMA_MemoryInc = DMA_MemoryInc_Enable;
    DMA_InitStructure.DMA_PeripheralDataSize = DMA_PeripheralDataSize_HalfWord;
    DMA_InitStructure.DMA_MemoryDataSize = DMA_MemoryDataSize_HalfWord;
    DMA_InitStructure.DMA_Mode = DMA_Mode_Normal;  // 正常模式
    DMA_InitStructure.DMA_Priority = DMA_Priority_High;
    DMA_InitStructure.DMA_FIFOMode = DMA_FIFOMode_Disable;
    DMA_InitStructure.DMA_FIFOThreshold = DMA_FIFOThreshold_HalfFull;
    DMA_InitStructure.DMA_MemoryBurst = DMA_MemoryBurst_Single;
    DMA_InitStructure.DMA_PeripheralBurst = DMA_PeripheralBurst_Single;
    DMA_Init(DMA2_Stream0, &DMA_InitStructure);
    
    // 4. 配置ADC通用设置
    ADC_CommonInitStructure.ADC_Mode = ADC_Mode_Independent;
    ADC_CommonInitStructure.ADC_Prescaler = ADC_Prescaler_Div4;
    ADC_CommonInitStructure.ADC_DMAAccessMode = ADC_DMAAccessMode_Disabled;
    ADC_CommonInitStructure.ADC_TwoSamplingDelay = ADC_TwoSamplingDelay_5Cycles;
    ADC_CommonInit(&ADC_CommonInitStructure);
    
    // 5. 配置ADC1
    ADC_InitStructure.ADC_Resolution = ADC_Resolution_12b;
    ADC_InitStructure.ADC_ScanConvMode = ENABLE;  // 扫描模式
    ADC_InitStructure.ADC_ContinuousConvMode = DISABLE;  // 非连续转换
    ADC_InitStructure.ADC_ExternalTrigConvEdge = ADC_ExternalTrigConvEdge_Rising;
    ADC_InitStructure.ADC_ExternalTrigConv = ADC_ExternalTrigConv_T2_TRGO;  // 改为TIM2触发
    ADC_InitStructure.ADC_DataAlign = ADC_DataAlign_Right;
    ADC_InitStructure.ADC_NbrOfConversion = 1;  // 1个转换通道
    ADC_Init(ADC1, &ADC_InitStructure);
    
    // 6. 配置ADC通道 - 使用通道1 (PA1)
    ADC_RegularChannelConfig(ADC1, ADC_Channel_1, 1, ADC_SampleTime_84Cycles);
    
    // 7. 配置TIM2作为ADC触发源 (1kHz)
    TIM_TimeBaseStructure.TIM_Period = 8400 - 1;  // 84MHz/8400 = 10kHz
    TIM_TimeBaseStructure.TIM_Prescaler = 10 - 1; // 10kHz/10 = 1kHz
    TIM_TimeBaseStructure.TIM_ClockDivision = 0;
    TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;
    TIM_TimeBaseInit(TIM2, &TIM_TimeBaseStructure);
    
    // 配置TIM2的TRGO为更新事件
    TIM_SelectOutputTrigger(TIM2, TIM_TRGOSource_Update);
    
    // 8. 使能DMA请求
    ADC_DMARequestAfterLastTransferCmd(ADC1, ENABLE);
    ADC_DMACmd(ADC1, ENABLE);
    
    // 9. 使能ADC和DMA
    ADC_Cmd(ADC1, ENABLE);
    DMA_Cmd(DMA2_Stream0, ENABLE);
    
}

// 单次触发DMA传输函数
void ADC_DMA_StartSingleConversion(void)
{
    // 清空DMA缓冲区
    for(int i = 0; i < ADC_DMA_BUFFER_SIZE; i++) {
        adc_dma_buffer[i] = 0;
    }
    
    // 确保DMA和ADC已停止
    DMA_Cmd(DMA2_Stream0, DISABLE);
    ADC_Cmd(ADC1, DISABLE);
    
    // 重新配置DMA
    DMA_SetCurrDataCounter(DMA2_Stream0, ADC_DMA_BUFFER_SIZE);
    
    // 清除DMA和ADC标志
    DMA_ClearFlag(DMA2_Stream0, DMA_FLAG_TCIF0 | DMA_FLAG_HTIF0 | DMA_FLAG_TEIF0 | DMA_FLAG_DMEIF0 | DMA_FLAG_FEIF0);
    ADC_ClearFlag(ADC1, ADC_FLAG_EOC | ADC_FLAG_OVR | ADC_FLAG_AWD);
    
    // 使能DMA和ADC
    DMA_Cmd(DMA2_Stream0, ENABLE);
    ADC_Cmd(ADC1, ENABLE);
    
    // 启动TIM2以触发ADC转换
    TIM_Cmd(TIM2, ENABLE);
    
    // 等待DMA传输完成
    while(DMA_GetFlagStatus(DMA2_Stream0, DMA_FLAG_TCIF0) == RESET);
    
    // 传输完成后停止TIM2
    TIM_Cmd(TIM2, DISABLE);
}

