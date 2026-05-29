#include "control.h"
#include "pwm.h"
#include "stm32f10x_gpio.h"
#include "stm32f10x_rcc.h"

// 蜂鸣器引脚
#define BUZZER_PORT     GPIOB
#define BUZZER_PIN      GPIO_Pin_0

// LED引脚
#define LED_PORT        GPIOB
#define LED_PIN         GPIO_Pin_1

// 默认阈值
static Control_Threshold threshold = {
    .temp_high = 30.0f,
    .humidity_high = 80.0f,
    .light_low = 200.0f
};

/**
  * @brief  控制模块初始化
  * @param  无
  * @retval 无
  */
void Control_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    // 使能GPIOB时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);

    // 配置PB0（蜂鸣器）为推挽输出
    GPIO_InitStructure.GPIO_Pin = BUZZER_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(BUZZER_PORT, &GPIO_InitStructure);

    // 配置PB1（LED）为推挽输出
    GPIO_InitStructure.GPIO_Pin = LED_PIN;
    GPIO_Init(LED_PORT, &GPIO_InitStructure);

    // 初始化PWM（电机）
    PWM_Init();

    // 关闭所有执行器
    Control_SetFan(ACTUATOR_OFF);
    Control_SetLED(ACTUATOR_OFF);
    Control_SetBuzzer(ACTUATOR_OFF);
}

/**
  * @brief  设置控制阈值
  * @param  thresh: 阈值结构体指针
  * @retval 无
  */
void Control_SetThreshold(Control_Threshold *thresh)
{
    threshold = *thresh;
}

/**
  * @brief  自动模式执行
  * @param  sensor: 传感器数据
  * @param  status: 控制状态
  * @retval 无
  */
void Control_AutoExecute(Sensor_Data *sensor, Control_Status *status)
{
    // 温度控制风扇
    if(sensor->temperature > threshold.temp_high)
    {
        Control_SetFan(ACTUATOR_ON);
        status->fan = ACTUATOR_ON;
    }
    else
    {
        Control_SetFan(ACTUATOR_OFF);
        status->fan = ACTUATOR_OFF;
    }

    // 光照控制LED补光
    if(sensor->light < threshold.light_low)
    {
        Control_SetLED(ACTUATOR_ON);
        status->led = ACTUATOR_ON;
    }
    else
    {
        Control_SetLED(ACTUATOR_OFF);
        status->led = ACTUATOR_OFF;
    }

    // 湿度控制蜂鸣器报警
    if(sensor->humidity > threshold.humidity_high)
    {
        Control_SetBuzzer(ACTUATOR_ON);
        status->buzzer = ACTUATOR_ON;
    }
    else
    {
        Control_SetBuzzer(ACTUATOR_OFF);
        status->buzzer = ACTUATOR_OFF;
    }
}

/**
  * @brief  设置风扇状态
  * @param  state: ACTUATOR_OFF或ACTUATOR_ON
  * @retval 无
  */
void Control_SetFan(uint8_t state)
{
    if(state)
    {
        PWM_SetMotorSpeed(10000);   //50%占空比
    }
    else
    {
        PWM_SetMotorSpeed(0);
    }
}

/**
  * @brief  设置LED状态
  * @param  state: ACTUATOR_OFF或ACTUATOR_ON
  * @retval 无
  */
void Control_SetLED(uint8_t state)
{
    if(state)
    {
        GPIO_SetBits(LED_PORT, LED_PIN);
    }
    else
    {
        GPIO_ResetBits(LED_PORT, LED_PIN);
    }
}

/**
  * @brief  设置蜂鸣器状态
  * @param  state: ACTUATOR_OFF或ACTUATOR_ON
  * @retval 无
  */
void Control_SetBuzzer(uint8_t state)
{
    if(state)
    {
        GPIO_SetBits(BUZZER_PORT, BUZZER_PIN);
    }
    else
    {
        GPIO_ResetBits(BUZZER_PORT, BUZZER_PIN);
    }
}
