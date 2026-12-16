/**
 *FileName:    Mcu_Event.c
 *Date:        2026-11-26
 *Author:      Author
 *Version:     1.0
 *Description: 事件
 */

/****************************************************
                        头文件
*****************************************************/
#include "Mcu_Event.h"
#include "Mcu_Public.h"
#include "pico/util/queue.h"

/****************************************************
                        宏定义
*****************************************************/

/****************************************************
                      结构体定义
*****************************************************/

/****************************************************
                       全局变量
*****************************************************/
static queue_t eventAppQueue = {0};
static queue_t eventUIQueue  = {0};

/****************************************************
                       函数声明
*****************************************************/

/****************************************************
                       函数定义
*****************************************************/
/**
  * @brief 事件发送
  * @param[in]   target         发送目标
  * @param[in]   pEventObj      事件指针
  * @param[out]  void
  * @return 执行结果
*/
BOOL Event_Post(EVENT_TARGET target, EVENT_OBJECT *pEventObj)
{
    BOOL bRet = FALSE;

    if (NULL == pEventObj)
    {
        return FALSE;
    }

    switch (target)
    {
        default:
            return FALSE;

        case EVENT_TARGET_APP:
            bRet = queue_try_add(&eventAppQueue, pEventObj);
            break;

        case EVENT_TARGET_UI:
            bRet = queue_try_add(&eventUIQueue,  pEventObj);
            break;
    }

    if (FALSE == bRet)
    {
        PRT(PRT_WARN, "[WARN][Event Post Fail! Queue Full!] \r\n");
        return FALSE;
    }

    PRT(PRT_INFO, "[INFO][Event Post! <Type=%d SubType=%d>] \r\n", pEventObj->type, pEventObj->subType);
    return TRUE;
}

/**
  * @brief App事件获取
  * @param[in]   target         发送目标
  * @param[in]   pEventObj      事件指针
  * @param[out]  void
  * @return 执行结果
*/
BOOL Event_Get(EVENT_TARGET target, EVENT_OBJECT *pEventObj)
{
    if (NULL == pEventObj)
    {
        return FALSE;
    }

    switch (target)
    {
        default:
            return FALSE;

        case EVENT_TARGET_APP:
            return queue_try_remove(&eventAppQueue, pEventObj);

        case EVENT_TARGET_UI:
            return queue_try_remove(&eventUIQueue,  pEventObj);
    }
}

/**
  * @brief 事件初始化
  * @param[in]   void
  * @param[out]  void
  * @return 执行结果
*/
ERROR Event_Init(void)
{
    if (FALSE == queue_init(&eventAppQueue, sizeof(EVENT_OBJECT), EVENT_APP_QUEUE_CAPACITY_MAX))
    {
        PRT(PRT_ERR, "[ERROR][Queue <App Event> Init Fail!][%s %d] \r\n", __FUNCTION__, __LINE__);
        return ERROR_INIT_FAIL;
    }

    if (FALSE == queue_init(&eventUIQueue,  sizeof(EVENT_OBJECT), EVENT_UI_QUEUE_CAPACITY_MAX))
    {
        PRT(PRT_ERR, "[ERROR][Queue <UI Event> Init Fail!][%s %d] \r\n", __FUNCTION__, __LINE__);
        return ERROR_INIT_FAIL;
    }

    PRT(PRT_INFO, "[INFO][Queue Init!] \r\n");
    return ERROR_OK;
}
