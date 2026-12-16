/**
 *FileName:    Mcu_App.c
 *Date:        2026-11-20
 *Author:      Author
 *Version:     1.0
 *Description: App函数
 */

/****************************************************
                        头文件
*****************************************************/
#include "Mcu_App.h"
#include "Bsp_Key.h"
#include "Mcu_Event.h"
#include "Mcu_State.h"
#include "Mcu_Public.h"

/****************************************************
                        宏定义
*****************************************************/

/****************************************************
                      结构体定义+
*****************************************************/

/****************************************************
                       全局变量
*****************************************************/

/****************************************************
                       函数声明
*****************************************************/

/****************************************************
                       函数定义
*****************************************************/
/**
  * @brief App事件轮询函数
  * @param[in]   void
  * @param[out]  void
  * @return void
*/
void App_EventLoop(void)
{
    EVENT_OBJECT eventObj = {EVENT_TYPE_NULL};

    if (TRUE == Event_Get(EVENT_TARGET_APP, &eventObj))
    {
        /* 这里加入编辑状态、运行状态判断是想减少无效事件的发送频率 */

        switch (eventObj.type)
        {
            default:
                break;

            /* 按键UP事件 */
            case EVENT_TYPE_KEY_UP:
            /* 按键DOWN事件 */
            case EVENT_TYPE_KEY_DOWN:
                /* 编辑状态才允许操作 */
                if (TRUE == State_IsEditing())
                {
                    /* 长按+重复长按 */
                    eventObj.type = EVENT_TYPE_UI;
                    if ((EVENT_SUBTYPE_KEY_LONG_PRESS        == eventObj.subType)
                     || (EVENT_SUBTYPE_KEY_LONG_PRESS_REPEAT == eventObj.subType))
                    {
                        eventObj.subType = EVENT_SUBTYPE_UI_TIME_STEP_INCREASE;
                        if (FALSE == Event_Post(EVENT_TARGET_UI, &eventObj))
                        {
                            goto ERROR_EVENT_POST;
                        }
                    }
                    /* 松开 */
                    else if (EVENT_SUBTYPE_KEY_RELEASE == eventObj.subType)
                    {
                        eventObj.subType = EVENT_SUBTYPE_UI_TIME_STEP_RESET;
                        if (FALSE == Event_Post(EVENT_TARGET_UI, &eventObj))
                        {
                            goto ERROR_EVENT_POST;
                        }
                    }
                    else
                    {
                        ;
                    }
                }
                break;

            /* 按键ENTER事件 */
            case EVENT_TYPE_KEY_ENTER:
                /* 非运行状态才允许操作 */
                if (FALSE == State_IsRunning())
                {
                    eventObj.type = EVENT_TYPE_UI;
                    /* 按下 */
                    if (EVENT_SUBTYPE_KEY_PRESS == eventObj.subType)
                    {
                        eventObj.subType = EVENT_SUBTYPE_UI_EDIT_ENTER_REQUEST;
                        if (FALSE == Event_Post(EVENT_TARGET_UI, &eventObj))
                        {
                            goto ERROR_EVENT_POST;
                        }
                    }
                    /* 松开 */
                    else if (EVENT_SUBTYPE_KEY_RELEASE == eventObj.subType)
                    {
                        eventObj.subType = EVENT_SUBTYPE_UI_EDIT_ENTER_CANCEL;
                        if (FALSE == Event_Post(EVENT_TARGET_UI, &eventObj))
                        {
                            goto ERROR_EVENT_POST;
                        }
                    }
                    else
                    {
                        ;
                    }
                }
                break;

            /* 按键RUN事件 */
            case EVENT_TYPE_KEY_RUN:
                /* 非编辑状态才允许操作 */
                if ((FALSE == State_IsEditing())
                 && (FALSE == Key_IsPressed(KEY_ID_ENTER)))         /* 这里是防止长按进入编辑状态的过程中更改运行状态 */
                {
                    if (EVENT_SUBTYPE_KEY_PRESS == eventObj.subType)
                    {
                        /* 设置继电器 */

                        /* 开启倒计时 */

                        /* UI更新运行状态事件 */
                        eventObj.type    = EVENT_TYPE_UI;
                        eventObj.subType = EVENT_SUBTYPE_UI_UPDATE_RUNNING;
                        if (FALSE == Event_Post(EVENT_TARGET_UI, &eventObj))
                        {
                            goto ERROR_EVENT_POST;
                        }
                    }
                    else
                    {
                        ;
                    }
                }
                break;
        }
    }

    return;

ERROR_EVENT_POST:
    PRT(PRT_WARN, "[WARN][App Event Post Fail! Retry!] \r\n");
}

/**
  * @brief App轮询函数
  * @param[in]   void
  * @param[out]  void
  * @return void
*/
void App_Loop(void)
{
    /* 按键轮询 */
    Key_Loop();

    /* 状态轮询函数 */
    // State_Loop();

    /* App事件轮询 */
    App_EventLoop();

}

/**
  * @brief App轮询函数
  * @param[in]   void
  * @param[out]  void
  * @return void
*/
void App_Init(void)
{
    ;
}
