/*-------------------------------------*/

//PB10          X1方向
//PB11          X2方向
//PB12          y方向
//PB13          z方向
//PB14          device方向

/*------------------------------------------*/


#ifndef _DIRECTION_GPIO_H_
#define _DIRECTION_GPIO_H_


#include "stm32f4xx.h"


//      0表示正转，1表示反转

#define      X1_FORWARD             GPIO_ResetBits(GPIOB,GPIO_Pin_10)
#define      X1_REVERSE             GPIO_SetBits(GPIOB,GPIO_Pin_10)
#define      X2_FORWARD             GPIO_ResetBits(GPIOB,GPIO_Pin_11)
#define      X2_REVERSE             GPIO_SetBits(GPIOB,GPIO_Pin_11)
#define      Y_FORWARD              GPIO_ResetBits(GPIOB,GPIO_Pin_12)
#define      Y_REVERSE              GPIO_SetBits(GPIOB,GPIO_Pin_12)
#define      Z_FORWARD              GPIO_ResetBits(GPIOB,GPIO_Pin_13)
#define      Z_REVERSE              GPIO_SetBits(GPIOB,GPIO_Pin_13)
#define      DEVICE_FORWARD         GPIO_ResetBits(GPIOB,GPIO_Pin_14)
#define      DEVICE_REVERSE         GPIO_SetBits(GPIOB,GPIO_Pin_14)




void GPIO_Config(void);



#endif

