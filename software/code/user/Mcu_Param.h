/**
  *FileName:    Mcu_Param.h
  *Date:        2026-07-14
  *Author:      Author
  *Version:     1.0
  *Description: 参数
 */

#ifndef __MCU_PARAM_H__
#define __MCU_PARAM_H__

/****************************************************
                        头文件
*****************************************************/
#include "Mcu_Type.h"
#include "Bsp_Flash.h"
#include "Bsp_Key.h"
#include "Bsp_Relay.h"

/****************************************************
                        宏定义
*****************************************************/
#define     MCU_PARAM_ADDR                          (0x001F6000U)
#define     MCU_PARAM_LEN                           (BSP_FLASH_SECTOR_SIZE)     /* 0x1000 = 4096-Byte */

/* 继电器 */
#define     MCU_PARAM_RELAY_CLOSE_VALUE_DEFAULT     (  0U)                      /* 默认时间和单位 */
#define     MCU_PARAM_RELAY_CLOSE_UNIT_DEFAULT      (RELAY_UNIT_S)
#define     MCU_PARAM_RELAY_OPEN_VALUE_DEFAULT      (  0U)
#define     MCU_PARAM_RELAY_OPEN_UNIT_DEFAULT       (RELAY_UNIT_S)

/* UI  - 闪烁周期 */
#define     MCU_PARAM_UI_FOCUSED_BLINK_PERIOD_MS    (  500U)                        /* UI聚焦时的闪烁周期 */
/* 按键 - 编辑状态 */
#define     MCU_PARAM_KEY_EDIT_ENTER_TIME           (BSP_KEY_LONG_PRESS_TIME_MS)    /* 编辑状态进入时间 */
#define     MCU_PARAM_KEY_EDIT_AUTO_EXIT_TIME       (10000U)                        /* 自动退出时间 */

/****************************************************
                      结构体定义
*****************************************************/
/* 参数结构体（256字节） */
typedef struct __attribute__((aligned(1))) _PARAM_OBJECT_
{
    RELAY_PARAM relayCloseObj;          /* 合闸参数 */
    RELAY_PARAM relayOpenObj;           /* 分闸参数 */

    UINT8       res[244];
    UINT32      checkSum;               /* 校验和 */
} PARAM_OBJECT;

/****************************************************
                       全局变量
*****************************************************/

/****************************************************
                       函数声明
*****************************************************/
/**
  * @brief 获取参数
  * @param[in]   void
  * @param[out]  void
  * @return 参数指针
*/
PARAM_OBJECT *Param_GetObj(void);

/**
  * @brief 更新参数
  * @param[in]   void
  * @param[out]  void
  * @return 执行结果
*/
ERROR Param_Update(void);

/**
  * @brief 参数恢复备份
  * @param[in]   void
  * @param[out]  void
  * @return void
*/
void Param_Recover(void);
/**
  * @brief 参数初始化
  * @param[in]   void
  * @param[out]  void
  * @return 执行结果
*/
ERROR Param_Init(void);

/****************************************************
                       函数定义
*****************************************************/

#endif
