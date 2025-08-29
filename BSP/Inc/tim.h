/*-------------------------------------*/

//TIM1-------PA8--------X1
//TIM8-------PC6--------X2
//TIM3-------PA6--------Y
//TIM4-------PD12--------Z
//TIM5-------PA0--------DEVICE

/*-----------------------------------------*/

#ifndef _TIM_H_
#define _TIM_H_

#include "stm32f4xx.h"

#define APB1_CLOCK 84000000  // APB1时钟频率84MHz
#define APB2_CLOCK 168000000 // APB2时钟频率168MHz



void TIM1_Config(void);     //x1
void TIM8_Config(void);     //x2

void TIM3_Config(void);     //y

void TIM4_Config(void);     //z

void TIM5_Config(void);     //device







#endif

