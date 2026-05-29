#include "pwm.h"
#include "stm32f10x_rcc.h"
#include "stm32f10x_gpio.h"
#include "stm32f10x_tim.h"

/**
  * @brief  PWM初始化（TIM3 CH2-电机）
  * @param  无
  * @retval 无
  */
void PWM_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;
    TIM_OCInitTypeDef TIM_OCInitStructure;

    // 使能GPIOA和TIM3时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE);

    // 配置PA7为复用推挽输出
    GPIO_InitStructure.GPIO_Pin = PWM_MOTOR_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;        //复用推挽输出
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(PWM_MOTOR_PORT, &GPIO_InitStructure);

    // TIM3时基配置
    // 定时器频率 = 72MHz / 72 = 1MHz
    // 周期 = 20ms（50Hz）→ 重装值 = 20000 - 1
    TIM_TimeBaseStructure.TIM_Period = 20000 - 1;           //周期（ARR）
    TIM_TimeBaseStructure.TIM_Prescaler = 72 - 1;           //预分频（PSC）
    TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1;
    TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;
    TIM_TimeBaseInit(TIM3, &TIM_TimeBaseStructure);

    // TIM3 CH2-电机PWM配置
    TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;
    TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
    TIM_OCInitStructure.TIM_Pulse = 0;                      //初始速度0
    TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;
    TIM_OC2Init(TIM3, &TIM_OCInitStructure);

    // 使能预装载
    TIM_OC2PreloadConfig(TIM3, TIM_OCPreload_Enable);
    TIM_ARRPreloadConfig(TIM3, ENABLE);

    // 启动TIM3
    TIM_Cmd(TIM3, ENABLE);
}

/**
  * @brief  设置电机速度
  * @param  speed: 速度值（0~20000）
  * @retval 无
  */
void PWM_SetMotorSpeed(uint16_t speed)
{
    // 限制速度范围
    if(speed > 20000) speed = 20000;

    // 更新比较值
    TIM_SetCompare2(TIM3, speed);
}

/**
  * @brief  启动PWM输出
  * @param  无
  * @retval 无
  */
void PWM_Start(void)
{
    TIM_Cmd(TIM3, ENABLE);
}

/**
  * @brief  停止PWM输出
  * @param  无
  * @retval 无
  */
void PWM_Stop(void)
{
    TIM_Cmd(TIM3, DISABLE);
}
