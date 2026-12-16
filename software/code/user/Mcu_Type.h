/**
  *FileName:    Mcu_Type.h
  *Date:        2026-07-01
  *Author:      Author
  *Version:     1.0
  *Description: 类型定义
 */

#ifndef __MCU_TYPE_H__
#define __MCU_TYPE_H__

/****************************************************
                        头文件
*****************************************************/

/****************************************************
                        宏定义
*****************************************************/
#ifndef     UINT8
    #define UINT8       unsigned char
#endif

#ifndef     UINT16
    #define UINT16      unsigned short
#endif

#ifndef     UINT32
    #define UINT32      unsigned int
#endif

#ifndef     INT8
    #define INT8        char
#endif

#ifndef     INT16
    #define INT16       short
#endif

#ifndef     INT32
    #define INT32       int
#endif

#ifndef     FP32
    #define FP32        float
#endif

#ifndef     FP64
    #define FP64        double
#endif

#ifndef     NULL
    #define NULL        ((void *)0)
#endif

#ifndef     BOOL
    #define BOOL        unsigned char
#endif

#ifndef     TRUE
    #define TRUE        1
#endif

#ifndef     FALSE
    #define FALSE       0
#endif

/****************************************************
                      结构体定义
*****************************************************/
#ifndef     ERROR
    typedef enum ERROR
    {
        ERROR_OK                =  0,
        ERROR_GENERIC           = -1,       /* 未指定的错误 */
        ERROR_INVALID_ARG       = -2,       /* 参数错误 */
        ERROR_INIT_FAIL         = -3,       /* 初始化失败 */
        ERROR_TIMEOUT           = -4,       /* 超时 */
        ERROR_BUSY              = -5,       /* 当前忙 */
        ERROR_FLASH             = -6,       /* Flash擦写异常 */
    } ERROR;
#endif

/****************************************************
                       全局变量
*****************************************************/

/****************************************************
                       函数声明
*****************************************************/

/****************************************************
                       函数定义
*****************************************************/

#endif
