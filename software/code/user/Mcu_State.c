/**
 *FileName:    Mcu_State.c
 *Date:        2026-07-09
 *Author:      Author
 *Version:     1.0
 *Description: 状态处理
 */

/****************************************************
                        头文件
*****************************************************/
#include "Mcu_State.h"

/****************************************************
                        宏定义
*****************************************************/

/****************************************************
                      结构体定义
*****************************************************/

/****************************************************
                       全局变量
*****************************************************/
static STATE_OBJECT stateObj = {0};

/****************************************************
                       函数声明
*****************************************************/

/****************************************************
                       函数定义
*****************************************************/
/**
  * @brief 是否处于编辑状态
  * @param[in]   void
  * @param[out]  void
  * @return 状态
*/
BOOL State_IsEditing(void)
{
    return stateObj.bEditing;
}

/**
  * @brief 设置编辑状态
  * @param[in]   bEditing   编辑状态
  * @param[out]  void
  * @return void
*/
void State_SetEditing(BOOL bEditing)
{
    stateObj.bEditing = bEditing;
}

/**
  * @brief 是否处于运行状态
  * @param[in]   void
  * @param[out]  void
  * @return 状态
*/
BOOL State_IsRunning(void)
{
    return stateObj.bRunning;
}

/**
  * @brief 设置运行状态
  * @param[in]   bRunning   运行状态
  * @param[out]  void
  * @return void
*/
void State_SetRunning(BOOL bRunning)
{
    stateObj.bRunning = bRunning;
}

/**
  * @brief 状态轮询函数
  * @param[in]   void
  * @param[out]  void
  * @return void
*/
void State_Loop(void)
{
    ;
}
