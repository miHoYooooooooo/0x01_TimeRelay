/**
 *FileName:    Mcu_Param.c
 *Date:        2026-07-14
 *Author:      Author
 *Version:     1.0
 *Description: 参数
 */

/****************************************************
                        头文件
*****************************************************/
#include "Mcu_Param.h"
#include <string.h>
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
/* 参数对象 */
static PARAM_OBJECT paramObj        = {0};
static PARAM_OBJECT paramObjBackup  = {0};          /* 备份 */

/****************************************************
                       函数声明
*****************************************************/

/****************************************************
                       函数定义
*****************************************************/
/**
  * @brief 获取参数
  * @param[in]   void
  * @param[out]  void
  * @return 参数指针
*/
PARAM_OBJECT *Param_GetObj(void)
{
    return &paramObj;
}

/**
  * @brief 更新参数
  * @param[in]   void
  * @param[out]  void
  * @return 执行结果
*/
ERROR Param_Update(void)
{
    /* 防止没修改参数就写Flash */
    if (0 == memcmp(&paramObjBackup, &paramObj, sizeof(PARAM_OBJECT)))
    {
        return ERROR_OK;
    }

    /* 更新校验和 */
    paramObj.checkSum = CheckSumU32((UINT8 *)&paramObj, sizeof(PARAM_OBJECT) - 4);

    /* 擦除Flash */
    if (ERROR_OK != Flash_Erase(MCU_PARAM_ADDR, MCU_PARAM_LEN))
    {
        PRT(PRT_ERR, "[ERROR][Param Flash Erase Fail!][%s %d] \r\n", __FUNCTION__, __LINE__);
        return ERROR_FLASH;
    }
    /* 写入Flash */
    if (ERROR_OK != Flash_Write(MCU_PARAM_ADDR, (UINT8 *)&paramObj, sizeof(PARAM_OBJECT)))
    {
        PRT(PRT_ERR, "[ERROR][Param Flash Write Fail!][%s %d] \r\n", __FUNCTION__, __LINE__);
        return ERROR_FLASH;
    }

    /* 更新备份参数 */
    paramObjBackup = paramObj;

    PRT(PRT_INFO, "[INFO][Param Update!] \r\n");
    return ERROR_OK;
}

/**
  * @brief 参数恢复备份
  * @param[in]   void
  * @param[out]  void
  * @return void
*/
void Param_Recover(void)
{
    paramObj = paramObjBackup;
}

/**
  * @brief 参数初始化
  * @param[in]   void
  * @param[out]  void
  * @return 执行结果
*/
ERROR Param_Init(void)
{
    UINT32 checkSum = 0;

    /* 获取Flash中的参数 */
    if (ERROR_OK != Flash_Read(MCU_PARAM_ADDR, (UINT8 *)&paramObj, sizeof(PARAM_OBJECT)))
    {
        PRT(PRT_ERR, "[ERROR][Param Flash Read Fail!][%s %d] \r\n", __FUNCTION__, __LINE__);
        return ERROR_FLASH;
    }

    /* 重新计算Flash里的参数校验和 */
    checkSum = CheckSumU32((UINT8 *)&paramObj, sizeof(PARAM_OBJECT) - 4);

    /* 校验Flash里的参数是否合法 */
    if (checkSum != paramObj.checkSum)
    {
        PRT(PRT_WARN, "[WARN][Param Lost! Use Default Param!] \r\n");

        /* 使用默认参数 */
        paramObj.relayCloseObj.time = MCU_PARAM_RELAY_CLOSE_VALUE_DEFAULT;
        paramObj.relayCloseObj.unit = MCU_PARAM_RELAY_CLOSE_UNIT_DEFAULT;
        paramObj.relayOpenObj.time  = MCU_PARAM_RELAY_OPEN_VALUE_DEFAULT;
        paramObj.relayOpenObj.unit  = MCU_PARAM_RELAY_OPEN_UNIT_DEFAULT;

        /* 写入 */
        if (ERROR_OK != Param_Update())
        {
            PRT(PRT_ERR, "[ERROR][Param Init Fail!][%s %d] \r\n", __FUNCTION__, __LINE__);
            return ERROR_INIT_FAIL;
        }
    }

    /* 存储当前参数作为备份 */
    paramObjBackup = paramObj;

    PRT(PRT_INFO, "[INFO][Param Init!] \r\n");
    return ERROR_OK;
}
