#ifndef __PWM_H
#define __PWM_H

#include "stm32f10x.h"

// 电机引脚（TIM3_CH2）
#define PWM_MOTOR_PORT      GPIOA
#define PWM_MOTOR_PIN       GPIO_Pin_7
#define PWM_MOTOR_CHANNEL   2

// 函数声明
void PWM_Init(void);
void PWM_SetMotorSpeed(uint16_t speed);
void PWM_Start(void);
void PWM_Stop(void);

#endif
