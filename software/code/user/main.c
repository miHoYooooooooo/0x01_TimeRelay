/**
 *FileName:    main.c
 *Date:        2025-06-15
 *Author:      Author
 *Version:     1.0
 *Description: main函数
 */

/****************************************************
                        头文件
*****************************************************/
#include "pico/stdlib.h"
#include "pico/flash.h"
#include "pico/multicore.h"
#include "lvgl.h"
#include "lv_port_disp.h"
#include "lv_port_indev.h"
#include "gg_utils.h"
#include "custom.h"
#include "Bsp_Clock.h"
#include "Bsp_Key.h"
#include "Bsp_Led.h"
#include "Bsp_SysTick.h"
#include "Mcu_App.h"
#include "Mcu_Event.h"
#include "Mcu_Param.h"
#include "Mcu_Public.h"

/****************************************************
                        宏定义
*****************************************************/

/****************************************************
                      结构体定义
*****************************************************/

/****************************************************
                       全局变量
*****************************************************/
gg_ui_t guider_ui;

/****************************************************
                       函数声明
*****************************************************/

/****************************************************
                       函数定义
*****************************************************/
/**
  * @brief 核1入口函数
  * @param[in]   void
  * @param[out]  void
  * @return 参数指针
*/
void core1_entry(void)
{
    /* Flash多核操作安全初始化 */
    flash_safe_execute_core_init();

    while (TRUE)
    {
        ui_event_loop();

        lv_timer_handler();
    }
}

/**
  * @brief 主函数
  * @param[in]   void
  * @param[out]  void
  * @return 参数指针
*/
int main(void)
{
    ERROR err = ERROR_OK;

    /* 时钟初始化 */
    Clock_Init();
    /* SysTick初始化 */
    SysTick_Init();

    stdio_init_all();

    /* Flash多核操作安全初始化 */
    flash_safe_execute_core_init();

    /* LED初始化 */
    Led_Init();
    /* Key初始化 */
    err = Key_Init();
    if (ERROR_OK != err)
    {
        PRT(PRT_ERR, "[ERROR][System Init Fail!][%s %d] \r\n", __FUNCTION__, __LINE__);
        return -1;
    }

    /* 参数初始化 */
    err = Param_Init();
    if (ERROR_OK != err)
    {
        PRT(PRT_ERR, "[ERROR][System Init Fail!][%s %d] \r\n", __FUNCTION__, __LINE__);
        return -1;
    }

    /* 事件初始化 */
    err = Event_Init();
    if (ERROR_OK != err)
    {
        PRT(PRT_ERR, "[ERROR][System Init Fail!][%s %d] \r\n", __FUNCTION__, __LINE__);
        return -1;
    }

    /* 打印时钟信息 */
    // Clock_PrintFreq();

    /* lvgl初始化 */
    lv_init();
    lv_port_disp_init();
    lv_port_indev_init();

    /* UI初始化 */
    setup_ui(&guider_ui);
    custom_init(&guider_ui);

    /* 启动多核 */
    multicore_launch_core1(core1_entry);

    PRT(PRT_INFO, "[INFO][System Init Success!] \r\n");

    while (TRUE)
    {
        /* App轮询函数 */
        App_Loop();
    }
}
