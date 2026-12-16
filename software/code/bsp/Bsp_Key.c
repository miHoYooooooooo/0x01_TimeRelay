/**
 *FileName:    Bsp_Key.c
 *Date:        2026-07-05
 *Author:      Author
 *Version:     1.0
 *Description: Key驱动文件
 */

/****************************************************
                        头文件
*****************************************************/
#include "Bsp_Key.h"
#include "pico/time.h"
#include "hardware/gpio.h"
#include "hardware/sync.h"
#include "Mcu_Event.h"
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
static repeating_timer_t keyScanTimer       = {0};
static KEY_OBJECT        keyObj[KEY_ID_MAX] = {0};

/****************************************************
                       函数声明
*****************************************************/
static bool Key_Scan(repeating_timer_t *rt);

/****************************************************
                       函数定义
*****************************************************/
/**
 * @brief 硬件初始化
 * @param[in]   void
 * @param[out]  void
 * @return 执行结果
 */
static BOOL hardware_init(void)
{
    /* 初始化引脚 */
    gpio_init(BSP_KEY_UP_PIN);
    gpio_init(BSP_KEY_DOWN_PIN);
    gpio_init(BSP_KEY_ENTER_PIN);
    gpio_init(BSP_KEY_RUN_PIN);

    /* 添加扫描定时器 */
    return add_repeating_timer_ms(-BSP_KEY_SCAN_PERIOD_MS, Key_Scan, NULL, &keyScanTimer);
}

/**
  * @brief 按键扫描
  * @param[in]   id     按键ID
  * @param[out]  void
  * @return 按键状态
*/
static BOOL Key_GetLevel(KEY_ID id)
{
    switch (id)
    {
        default:
            return BSP_KEY_RELEASE_GPIO_LEVEL;

        case KEY_ID_UP:
            return gpio_get(BSP_KEY_UP_PIN);

        case KEY_ID_DOWN:
            return gpio_get(BSP_KEY_DOWN_PIN);

        case KEY_ID_ENTER:
            return gpio_get(BSP_KEY_ENTER_PIN);

        case KEY_ID_RUN:
            return gpio_get(BSP_KEY_RUN_PIN);
    }
}

/**
  * @brief 按键扫描
  * @param[in]   id     按键ID
  * @param[out]  void
  * @return void
*/
static bool Key_Scan(repeating_timer_t *rt)
{
    UINT8 idx = 0;

    for (idx = 0; idx < KEY_ID_MAX; ++idx)
    {
        /* 如果不处于按下状态 */
        if (FALSE == keyObj[idx].state.bit.pressed)
        {
            /* 查看是否正在按着 */
            if (BSP_KEY_PRESS_GPIO_LEVEL == Key_GetLevel((KEY_ID)idx))
            {
                /* 滤波次数++ */
                keyObj[idx].filterCnt++;

                /* 是否达到滤波阈值 */
                if (BSP_KEY_FILTER_SAMPLE_COUNT <= keyObj[idx].filterCnt)
                {
                    /* 记录按下时的时间戳 */
                    keyObj[idx].pressedTick = GetSysTick();

                    /* 更新按下状态标志位 */
                    keyObj[idx].state.bit.pressed = TRUE;

                    /* 等待触发按下事件 */
                    keyObj[idx].statePending.bit.pressed = TRUE;
                }
            }
            else
            {
                /* 清空滤波次数 */
                keyObj[idx].filterCnt = 0;
            }
        }
        /* 处于按下状态 */
        else
        {
            /* 查看是否已经松开 */
            if (BSP_KEY_RELEASE_GPIO_LEVEL == Key_GetLevel((KEY_ID)idx))
            {
                /* 滤波次数-- */
                keyObj[idx].filterCnt--;

                /* 是否达到滤波阈值 */
                if (keyObj[idx].filterCnt <= 0)
                {
                    /* 记录松开时的时间戳 */
                    keyObj[idx].releasedTick = GetSysTick();

                    /* 如果没触发过长按，则可能满足单击条件 */
                    if (FALSE == keyObj[idx].state.bit.longPressed)
                    {
                        /* 判断是否满足单击条件 */
                        if (BSP_KEY_CLICK_TIME_MS <= DIFF(keyObj[idx].pressedTick, keyObj[idx].releasedTick))
                        {
                            /* 等待触发单击事件 */
                            keyObj[idx].statePending.bit.clicked = TRUE;
                        }
                    }

                    /* 更新松开状态标志位 */
                    keyObj[idx].state.bit.released = TRUE;

                    /* 等待触发松开事件 */
                    keyObj[idx].statePending.bit.released = TRUE;

                    /* 单次状态完毕，清空 */
                    keyObj[idx].state.state = 0;
                }
            }
            /* 还在按着 */
            else
            {
                /* 重置滤波次数 */
                keyObj[idx].filterCnt = BSP_KEY_FILTER_SAMPLE_COUNT;

                /* 如果没触发过长按 */
                if (FALSE == keyObj[idx].state.bit.longPressed)
                {
                    /* 判断长按 */
                    if (BSP_KEY_LONG_PRESS_TIME_MS <= DIFF(keyObj[idx].pressedTick, GetSysTick()))
                    {
                        /* 更新长按状态标志位 */
                        keyObj[idx].state.bit.longPressed = TRUE;

                        /* 记录长按时的时间戳，方便处理重复长按事件 */
                        keyObj[idx].repeatTick = GetSysTick();

                        /* 等待触发长按事件 */
                        keyObj[idx].statePending.bit.longPressed = TRUE;
                    }
                }
                else
                {
                    /* 判断重复长按 */
                    if (BSP_KEY_LONG_PRESS_REPEAT_TIME_MS <= DIFF(keyObj[idx].repeatTick, GetSysTick()))
                    {
                        /* 刷新时间戳 */
                        keyObj[idx].repeatTick = GetSysTick();

                        /* 等待触发重复长按事件 */
                        keyObj[idx].statePending.bit.longPressedRepeat = TRUE;
                    }
                }
            }
        }
    }

    return TRUE;
}

/**
  * @brief 按键轮询
  * @param[in]   void
  * @param[out]  void
  * @return void
*/
void Key_Loop(void)
{
    UINT8  idx      = 0;
    UINT32 irqState = 0;
    KEY_STATE    statePending   = {0};
    EVENT_OBJECT eventObj       = {EVENT_TYPE_NULL};

    for (idx = 0; idx < KEY_ID_MAX; ++idx)
    {
        /* 是否存在等待处理的状态 */
        if (0 == keyObj[idx].statePending.state)
        {
            continue;
        }

        /* 临界区保护 */
        irqState = save_and_disable_interrupts();
        statePending = keyObj[idx].statePending;
        keyObj[idx].statePending.state = 0;
        restore_interrupts(irqState);

        /* 事件类型转换 */
        switch ((KEY_ID)idx)
        {
            default:
                continue;

            case KEY_ID_UP:
                eventObj.type = EVENT_TYPE_KEY_UP;
                break;

            case KEY_ID_DOWN:
                eventObj.type = EVENT_TYPE_KEY_DOWN;
                break;

            case KEY_ID_ENTER:
                eventObj.type = EVENT_TYPE_KEY_ENTER;
                break;

            case KEY_ID_RUN:
                eventObj.type = EVENT_TYPE_KEY_RUN;
                break;
        }

        /* 事件子类型转换 */
        if (TRUE == statePending.bit.pressed)
        {
            eventObj.subType = EVENT_SUBTYPE_KEY_PRESS;
            if (FALSE == Event_Post(EVENT_TARGET_APP, &eventObj))
            {
                goto ERROR_EVENT_POST;
            }
        }
        if (TRUE == statePending.bit.clicked)
        {
            eventObj.subType = EVENT_SUBTYPE_KEY_CLICK;
            if (FALSE == Event_Post(EVENT_TARGET_APP, &eventObj))
            {
                goto ERROR_EVENT_POST;
            }
        }
        if (TRUE == statePending.bit.longPressed)
        {
            eventObj.subType = EVENT_SUBTYPE_KEY_LONG_PRESS;
            if (FALSE == Event_Post(EVENT_TARGET_APP, &eventObj))
            {
                goto ERROR_EVENT_POST;
            }
        }
        if (TRUE == statePending.bit.longPressedRepeat)
        {
            eventObj.subType = EVENT_SUBTYPE_KEY_LONG_PRESS_REPEAT;
            if (FALSE == Event_Post(EVENT_TARGET_APP, &eventObj))
            {
                goto ERROR_EVENT_POST;
            }
        }
        if (TRUE == statePending.bit.released)
        {
            eventObj.subType = EVENT_SUBTYPE_KEY_RELEASE;
            if (FALSE == Event_Post(EVENT_TARGET_APP, &eventObj))
            {
                goto ERROR_EVENT_POST;
            }
        }
    }

    return;

ERROR_EVENT_POST:
    PRT(PRT_WARN, "[WARN][Key Event Post Fail! Retry!] \r\n");
}

/**
  * @brief 获取首个处于按下状态的按键ID
  * @param[in]   void
  * @param[out]  void
  * @return 按键类型
*/
KEY_ID Key_GetFirstPressedID(void)
{
    UINT8 idx = 0;

    for (idx = 0; idx < KEY_ID_MAX; ++idx)
    {
        if (TRUE == keyObj[idx].state.bit.pressed)
        {
            return (KEY_ID)idx;
        }
    }

    return KEY_ID_NULL;
}

/**
  * @brief 获取按键是否按下
  * @param[in]   void
  * @param[out]  void
  * @return 是否按下
*/
BOOL Key_IsPressed(KEY_ID id)
{
    if (KEY_ID_MAX <= id)
    {
        return FALSE;
    }

    return keyObj[id].state.bit.pressed;
}

/**
 * @brief Key初始化
 * @param[in]   void
 * @param[out]  void
 * @return 执行结果
 */
ERROR Key_Init(void)
{
    /* 硬件初始化 */
    if (FALSE == hardware_init())
    {
        PRT(PRT_ERR, "[ERROR][Key Init Fail!][%s %d] \r\n", __FUNCTION__, __LINE__);
        return ERROR_INIT_FAIL;
    }

    PRT(PRT_INFO, "[INFO][Key Init!] \r\n");
    return ERROR_OK;
}
