/**
 *FileName:    Mcu_Queue.c
 *Date:        2026-11-20
 *Author:      Author
 *Version:     1.0
 *Description: 队列文件
 */

/****************************************************
                        头文件
*****************************************************/
#include "Mcu_Queue.h"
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
queue_t msgQueue = {0};

/****************************************************
                       函数声明
*****************************************************/

/****************************************************
                       函数定义
*****************************************************/
/**
  * @brief 队列发送信息
  * @param[in]   pMsg   消息指针
  * @param[out]  void
  * @return 执行结果
*/
BOOL Queue_SendMsg(void *pMsg)
{
    if (NULL == pMsg)
    {
        return FALSE;
    }

    queue_try_add(&msgQueue, pMsg);
}

/**
  * @brief 队列接收信息
  * @param[in]   pMsg   消息指针
  * @param[out]  void
  * @return 执行结果
*/
BOOL Queue_RecvMsg(void *pMsg)
{
    if (NULL == pMsg)
    {
        return FALSE;
    }

    return queue_try_remove(&msgQueue, pMsg);
}

/**
  * @brief 队列初始化
  * @param[in]   msgLen    单条消息长度
  * @param[in]   msgCnt    消息数量
  * @param[out]  void
  * @return 执行结果
*/
BOOL Queue_Init(UINT16 msgLen, UINT8 msgCnt)
{
    return queue_init(&msgQueue, (msgLen * msgCnt), msgCnt);
}
