/**
  *FileName:    Mcu_Event.h
  *Date:        2026-11-26
  *Author:      Author
  *Version:     1.0
  *Description: 事件
 */

#ifndef __MCU_EVENT_H__
#define __MCU_EVENT_H__

/****************************************************
                        头文件
*****************************************************/
#include "Mcu_Type.h"

/****************************************************
                        宏定义
*****************************************************/
#define     EVENT_APP_QUEUE_CAPACITY_MAX        (32U)           /* App事件最大存储数量 */
#define     EVENT_UI_QUEUE_CAPACITY_MAX         ( 8U)           /* UI事件最大存储数量 */

/****************************************************
                      结构体定义
*****************************************************/
/* 事件目标枚举 */
typedef enum _EVENT_TARGET_
{
    EVENT_TARGET_NULL = 0,

    EVENT_TARGET_APP,                       /* APP事件 */
    EVENT_TARGET_UI,                        /* UI事件  */

    EVENT_TARGET_MAX = 0xFF
} EVENT_TARGET;

/* 事件类型枚举 */
typedef enum _EVENT_TYPE_
{
    EVENT_TYPE_NULL = 0,

    EVENT_TYPE_KEY_UP,                      /* 按键UP事件    */
    EVENT_TYPE_KEY_DOWN,                    /* 按键DOWN事件  */
    EVENT_TYPE_KEY_ENTER,                   /* 按键ENTER事件 */
    EVENT_TYPE_KEY_RUN,                     /* 按键RUN事件   */

    EVENT_TYPE_RELAY,                       /* 继电器事件 */

    EVENT_TYPE_UI,                          /* UI事件 */

    EVENT_TYPE_MAX = 0xFF
} EVENT_TYPE;

/* 事件子类型枚举 */
typedef enum _EVENT_SUBTYPE_
{
    EVENT_SUBTYPE_NULL = 0,

    EVENT_SUBTYPE_KEY_PRESS,                /* 按键按下事件 */
    EVENT_SUBTYPE_KEY_RELEASE,              /* 按键松开事件 */
    EVENT_SUBTYPE_KEY_CLICK,                /* 按键单击事件 */
    EVENT_SUBTYPE_KEY_LONG_PRESS,           /* 按键长按事件 */
    EVENT_SUBTYPE_KEY_LONG_PRESS_REPEAT,    /* 按键重复长按事件 */

    EVENT_SUBTYPE_RELAY_CLOSE,              /* 继电器合闸事件 */
    EVENT_SUBTYPE_RELAY_OPEN,               /* 继电器分闸事件 */

    EVENT_SUBTYPE_UI_EDIT_ENTER_REQUEST,    /* UI请求进入编辑状态事件 */
    EVENT_SUBTYPE_UI_EDIT_ENTER_CANCEL,     /* UI取消进入编辑状态事件 */
    EVENT_SUBTYPE_UI_TIME_STEP_INCREASE,    /* UI时间步长增加事件 */
    EVENT_SUBTYPE_UI_TIME_STEP_RESET,       /* UI时间步长复位事件 */
    EVENT_SUBTYPE_UI_UPDATE_RUNNING,        /* UI更新运行状态事件 */

    EVENT_SUBTYPE_MAX = 0xFF
} EVENT_SUBTYPE;

/* 事件结构体 */
typedef struct _EVENT_OBJECT_
{
    EVENT_TYPE      type;                   /* 事件类型 */
    EVENT_SUBTYPE   subType;                /* 事件子类型 */
    UINT8 res[2];

    union
    {
        UINT32 u32Data;
        UINT16 u16Data[2];
        UINT8  u8Data [4];
    } userData;                             /* 数据 */
} EVENT_OBJECT;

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
  * @brief 事件发送
  * @param[in]   target         发送目标
  * @param[in]   pEventObj      事件指针
  * @param[out]  void
  * @return 执行结果
*/
BOOL Event_Post(EVENT_TARGET target, EVENT_OBJECT *pEventObj);

/**
  * @brief App事件获取
  * @param[in]   target         发送目标
  * @param[in]   pEventObj      事件指针
  * @param[out]  void
  * @return 执行结果
*/
BOOL Event_Get(EVENT_TARGET target, EVENT_OBJECT *pEventObj);

/**
  * @brief 事件初始化
  * @param[in]   void
  * @param[out]  void
  * @return 执行结果
*/
ERROR Event_Init(void);

#endif
