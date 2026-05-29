#include "menu.h"
#include "key.h"
#include "display.h"
#include "control.h"
#include "delay.h"

// 外部变量
static Sensor_Data *g_sensor_data;
static Control_Status *g_control_status;
static Control_Threshold *g_threshold_ptr;

static uint8_t current_page = PAGE_MAIN;
static uint8_t menu_state = MENU_MAIN;
static uint8_t adjust_item = 0;     //当前调整项

/**
  * @brief  菜单初始化
  * @param  无
  * @retval 无
  */
void Menu_Init(void)
{
    current_page = PAGE_MAIN;
    menu_state = MENU_MAIN;
}

/**
  * @brief  设置传感器数据指针
  * @param  data: 传感器数据指针
  * @retval 无
  */
void Menu_SetSensorData(Sensor_Data *data)
{
    g_sensor_data = data;
}

/**
  * @brief  设置控制状态指针
  * @param  status: 控制状态指针
  * @retval 无
  */
void Menu_SetControlStatus(Control_Status *status)
{
    g_control_status = status;
}

void Menu_SetThreshold(Control_Threshold *threshold)
{
    g_threshold_ptr = threshold;
}

/**
  * @brief  处理按键
  * @param  无
  * @retval 无
  */
static void Menu_HandleKey(void)
{
    uint8_t key = Key_Scan();

    if(key == KEY_NONE)
    {
        return;
    }

    switch(key)
    {
        case KEY1_PRESS:    //模式切换
            if(g_control_status)
            {
                g_control_status->mode = !g_control_status->mode;
            }
            break;

        case KEY2_PRESS:    //手动控制
            if(g_control_status && g_control_status->mode == MODE_MANUAL)
            {
                // 循环控制：风扇→LED→蜂鸣器
                static uint8_t ctrl_target = 0;
                switch(ctrl_target)
                {
                    case 0:
                        g_control_status->fan = !g_control_status->fan;
                        Control_SetFan(g_control_status->fan);
                        break;
                    case 1:
                        g_control_status->led = !g_control_status->led;
                        Control_SetLED(g_control_status->led);
                        break;
                    case 2:
                        g_control_status->buzzer = !g_control_status->buzzer;
                        Control_SetBuzzer(g_control_status->buzzer);
                        break;
                }
                ctrl_target++;
                if(ctrl_target > 2) ctrl_target = 0;
            }
            break;

        case KEY3_PRESS:    //页面切换
            current_page++;
            if(current_page > PAGE_CONNECT)
            {
                current_page = PAGE_MAIN;
            }
            menu_state = MENU_MAIN;
            break;

        case KEY4_PRESS:    //确认/设置
            if(current_page == PAGE_THRESHOLD)
            {
                if(menu_state == MENU_MAIN)
                {
                    menu_state = MENU_ADJUST;
                    adjust_item = 0;
                }
                else
                {
                    // 保存阈值
                    if(g_threshold_ptr) Control_SetThreshold(g_threshold_ptr);
                    menu_state = MENU_MAIN;
                }
            }
            break;
    }
}

/**
  * @brief  更新当前页面显示
  * @param  无
  * @retval 无
  */
static void Menu_UpdateDisplay(void)
{
    switch(current_page)
    {
        case PAGE_MAIN:
            if(g_sensor_data)
            {
                Display_ShowMain(g_sensor_data);
            }
            break;
        case PAGE_THRESHOLD:
            if(g_threshold_ptr) Display_ShowThreshold(g_threshold_ptr);
            break;
        case PAGE_STATUS:
            if(g_control_status)
            {
                Display_ShowStatus(g_control_status);
            }
            break;
        case PAGE_CONNECT:
            Display_ShowConnect();
            break;
    }
}

/**
  * @brief  处理按键和页面切换
  * @param  无
  * @retval 无
  */
void Menu_Process(void)
{
    // 1. 处理按键
    Menu_HandleKey();

    // 2. 无论有没有按键，都刷新当前页面
    Menu_UpdateDisplay();
}
