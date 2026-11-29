/**
  *FileName:    Mcu_State.h
  *Date:        2026-07-09
  *Author:      Author
  *Version:     1.0
  *Description: 状态处理
 */

#ifndef __MCU_STATE_H__
#define __MCU_STATE_H__

/****************************************************
                        头文件
*****************************************************/
#include "Mcu_Type.h"

/****************************************************
                        宏定义
*****************************************************/

/****************************************************
                      结构体定义
*****************************************************/
typedef struct _STATE_OBJECT_
{
    BOOL bEditing;          /* 编辑状态 */
    BOOL bRunning;          /* 运行状态 */
} STATE_OBJECT;

/****************************************************
                       全局变量
*****************************************************/

/****************************************************
                       函数声明
*****************************************************/
/**
  * @brief 是否处于编辑状态
  * @param[in]   void
  * @param[out]  void
  * @return 状态
*/
BOOL State_IsEditing(void);

/**
  * @brief 设置编辑状态
  * @param[in]   bEditing   编辑状态
  * @param[out]  void
  * @return void
*/
void State_SetEditing(BOOL bEditing);

/**
  * @brief 是否处于运行状态
  * @param[in]   void
  * @param[out]  void
  * @return 状态
*/
BOOL State_IsRunning(void);

/**
  * @brief 设置运行状态
  * @param[in]   bRunning   运行状态
  * @param[out]  void
  * @return void
*/
void State_SetRunning(BOOL bRunning);

/**
  * @brief 状态轮询函数
  * @param[in]   void
  * @param[out]  void
  * @return void
*/
void State_Loop(void);

/****************************************************
                       函数定义
*****************************************************/

#endif
