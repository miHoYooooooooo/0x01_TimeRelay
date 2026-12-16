/**
  *FileName:    Bsp_Key.h
  *Date:        2026-07-05
  *Author:      Author
  *Version:     1.0
  *Description: Key驱动文件
 */

#ifndef __BSP_KEY_H__
#define __BSP_KEY_H__

/****************************************************
                        头文件
*****************************************************/
#include "Mcu_Type.h"

/****************************************************
                        宏定义
*****************************************************/
#define     BSP_KEY_UP_PIN                      (15U)
#define     BSP_KEY_DOWN_PIN                    (16U)
#define     BSP_KEY_ENTER_PIN                   (17U)
#define     BSP_KEY_RUN_PIN                     (18U)

#define     BSP_KEY_PRESS_GPIO_LEVEL            (FALSE)         /* 按键按下时GPIO的电平 */
#define     BSP_KEY_RELEASE_GPIO_LEVEL          ( TRUE)         /* 按键松开时GPIO的电平 */

#define     BSP_KEY_SCAN_PERIOD_MS              (    5)         /* 扫描周期 */
#define     BSP_KEY_FILTER_SAMPLE_COUNT         (  10U)         /* 滤波采样次数 */

#define     BSP_KEY_CLICK_TIME_MS               (  250U)        /* 按键单击时间 */
#define     BSP_KEY_LONG_PRESS_TIME_MS          ( 2000U)        /* 按键长按时间 */
#define     BSP_KEY_LONG_PRESS_REPEAT_TIME_MS   ( 2000U)        /* 按键触发长按时间 */

/****************************************************
                      结构体定义
*****************************************************/
/* 按键ID枚举 */
typedef enum _KEY_ID_
{
    KEY_ID_UP = 0,
    KEY_ID_DOWN,
    KEY_ID_ENTER,
    KEY_ID_RUN,

    KEY_ID_MAX,
    KEY_ID_NULL = 0xFF
} KEY_ID;

/* 按键状态联合体 */
typedef union _KEY_STATE_
{
    UINT8 state;

    struct
    {
        UINT8 pressed           : 1;    /* 按下状态 */
        UINT8 released          : 1;    /* 松开状态 */
        UINT8 clicked           : 1;    /* 单击状态 */
        UINT8 longPressed       : 1;    /* 长按状态 */
        UINT8 longPressedRepeat : 1;    /* 重复长按状态 */
        UINT8 res               : 3;
    } bit;
} KEY_STATE;

/* 按键结构体 */
typedef struct _KEY_OBJECT_
{
    UINT32 pressedTick;             /* 按下时的时间戳 */
    UINT32 releasedTick;            /* 松开时的时间戳 */
    UINT32 repeatTick;              /* 重复时的时间戳 */


    INT16       filterCnt;          /* 滤波次数 */
    KEY_STATE   state;              /* 当前状态 */
    KEY_STATE   statePending;       /* 等待处理的状态 */
} KEY_OBJECT;

/****************************************************
                       全局变量
*****************************************************/

/****************************************************
                       函数声明
*****************************************************/
/**
  * @brief 按键轮询
  * @param[in]   void
  * @param[out]  void
  * @return void
*/
void Key_Loop(void);

/**
  * @brief 获取首个处于按下状态的按键ID
  * @param[in]   void
  * @param[out]  void
  * @return 按键类型
*/
KEY_ID Key_GetFirstPressedID(void);

/**
  * @brief 获取按键是否按下
  * @param[in]   void
  * @param[out]  void
  * @return 是否按下
*/
BOOL Key_IsPressed(KEY_ID id);

/**
 * @brief Key初始化
 * @param[in]   void
 * @param[out]  void
 * @return 执行结果
 */
ERROR Key_Init(void);

/****************************************************
                       函数定义
*****************************************************/

#endif
