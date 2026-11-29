/*
* Copyright 2026 NXP
* NXP Proprietary. This software is owned or controlled by NXP and may only be used strictly in
* accordance with the applicable license terms. By expressly accepting such terms or by downloading, installing,
* activating and/or otherwise using the software, you are agreeing that you have read, and that you agree to
* comply with and are bound by, such license terms.  If you do not agree to be bound by the applicable license
* terms, then you may not retain, install, activate or otherwise use the software.
*/


/*********************
 *      INCLUDES
 *********************/
#include <stdio.h>
#include "lvgl.h"
#include "custom.h"
#include "Bsp_Key.h"
#include "Mcu_Event.h"
#include "Mcu_Param.h"
#include "Mcu_Public.h"
#include "Mcu_State.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/
/* 动画类型枚举 */
typedef enum _ANIM_TYPE_
{
    ANIM_TYPE_NULL = 0,

    ANIM_TYPE_BAR_FAST_REWIND,      /* Bar快速回退动画（快速从当前值到0）*/
    ANIM_TYPE_BAR_ENTER,            /* Bar进入动画（慢速从0到100）*/
    ANIM_TYPE_BAR_AUTO_EXIT,        /* Bar超时自动退出动画（慢速从100到0）*/
    ANIM_TYPE_BAR_MANUAL_EXIT,      /* Bar手动退出动画（快速从当前值到0）*/
} ANIM_TYPE;

/* 动画信息结构体 */
typedef struct _ANIM_INFO_
{
    void * var;                     /* 动画对象 */
    int32_t  start;                 /* 起始值   */
    int32_t  end;                   /* 结束值   */
    uint32_t delay;                 /* 播放延时 */
    uint32_t duration;              /* 动画时长 */
    uint32_t repeat_cnt;            /* 重复次数 */
    uint32_t repeat_delay;          /* 重复延时 */
} ANIM_INFO;

/* 动画对象结构体 */
typedef struct _ANIM_OBJECT_
{
    lv_anim_t anim_t;               /* 重复句柄 */
    ANIM_TYPE type;                 /* 当前类型 */
} ANIM_OBJECT;

/**********************
 *  STATIC PROTOTYPES
 **********************/


/**********************
 *  STATIC VARIABLES
 **********************/
/* 键盘 */
extern lv_indev_t *indev_keypad;
/* 组 */
static lv_group_t *group_main                   = NULL;
/* 定时器 */
static lv_timer_t *timer_spinbox_blink          = NULL;             /* Spinbox文字闪烁 */
static lv_timer_t *timer_roller_blink           = NULL;             /* Roller 文字闪烁 */
/* 动画 */
static ANIM_OBJECT anim_bar_edit_progress_obj   = {0};              /* 编辑状态进度条动画 */

/**********************
 *      FUNCTION
 **********************/
static void anim_start(ANIM_OBJECT *anim_obj, ANIM_TYPE type);

/**
  * @brief 进入编辑状态
  * @param[in]   void
  * @param[out]  void
  * @return void
*/
static void edit_mode_enter(void)
{
    /* 同步编辑状态 */
    State_SetEditing(true);

    /* 手动触发首个对象的焦点事件 */
    lv_group_focus_obj(lv_group_get_obj_by_index(group_main, 0));

    /* 开启超时自动退出动画 */
    anim_start(&anim_bar_edit_progress_obj, ANIM_TYPE_BAR_AUTO_EXIT);
}

/**
  * @brief 退出编辑状态
  * @param[in]   void
  * @param[out]  void
  * @return void
*/
static void edit_mode_exit(void)
{
    PARAM_OBJECT *pParamObj = Param_GetObj();

    /* 同步编辑状态 */
    State_SetEditing(false);

    /* 手动触发当前对象的失去焦点事件 */
    lv_obj_send_event(lv_group_get_focused(group_main), LV_EVENT_DEFOCUSED, lv_group_get_focused(group_main));

    /* 获取参数 */
    pParamObj->relayCloseObj.time   = lv_spinbox_get_value(guider_ui.screen_main.spinbox_time_on);
    pParamObj->relayOpenObj.time    = lv_spinbox_get_value(guider_ui.screen_main.spinbox_time_off);
    pParamObj->relayCloseObj.unit   = (RELAY_UNIT)lv_roller_get_selected(guider_ui.screen_main.roller_time_on_unit);
    pParamObj->relayOpenObj.unit    = (RELAY_UNIT)lv_roller_get_selected(guider_ui.screen_main.roller_time_off_unit);

    /* 更新参数 */
    Param_Update();
}

/**
  * @brief 动画执行回调
  * @param[in]   obj    对象
  * @param[in]   v      值
  * @param[out]  void
  * @return void
*/
static void anim_exec_cb(void * obj, int32_t v)
{
    /* 编辑状态进度条 */
    if (obj == guider_ui.screen_main.bar_edit_progress)
    {
        /* 设置数值 */
        lv_bar_set_value(obj, v, LV_ANIM_OFF);
    }
}

/**
  * @brief 动画完成回调
  * @param[in]   a      动画对象
  * @param[out]  void
  * @return void
*/
static void anim_completed_cb(lv_anim_t * a)
{
    ANIM_TYPE type = ANIM_TYPE_NULL;

    /* 编辑状态进度条 */
    if (a->var == guider_ui.screen_main.bar_edit_progress)
    {
        /* 保存并清空对应控件当前动画类型 */
        type = anim_bar_edit_progress_obj.type;
        anim_bar_edit_progress_obj.type = ANIM_TYPE_NULL;

        /* 区分当前动画类型 */
        switch (type)
        {
            default:
                break;

            /* Bar进入动画 */
            case ANIM_TYPE_BAR_ENTER:
                /* 进入编辑状态 */
                edit_mode_enter();
                break;

            /* Bar手动自动动画 */
            case ANIM_TYPE_BAR_AUTO_EXIT:
            /* Bar手动退出动画 */
            case ANIM_TYPE_BAR_MANUAL_EXIT:
                /* 退出编辑状态 */
                edit_mode_exit();
                break;
        }
    }
}

/**
  * @brief 开始动画
  * @param[in]   anim_obj       动画对象
  * @param[in]   type           动画类型
  * @param[out]  void
  * @return void
*/
static void anim_start(ANIM_OBJECT *anim_obj, ANIM_TYPE type)
{
    ANIM_INFO anim_info = {0};

    /* 编辑状态进度条 */
    if (anim_obj == &anim_bar_edit_progress_obj)
    {
        /* 根据动画类型区分 */
        switch (type)
        {
            default:
                return;

            /* Bar快速回退动画：快速从当前值到0 */
            case ANIM_TYPE_BAR_FAST_REWIND:
            /* Bar手动退出动画： 快速从当前值到0 */
            case ANIM_TYPE_BAR_MANUAL_EXIT:
                anim_info.var           = guider_ui.screen_main.bar_edit_progress;
                anim_info.start         = lv_bar_get_value(guider_ui.screen_main.bar_edit_progress);
                anim_info.end           = 0;
                anim_info.delay         = 10;
                anim_info.duration      = 150;
                anim_info.repeat_cnt    = 0;
                anim_info.repeat_delay  = 0;
                break;

            /* Bar进入动画：慢速从0到100 */
            case ANIM_TYPE_BAR_ENTER:
                anim_info.var           = guider_ui.screen_main.bar_edit_progress;
                anim_info.start         = 0;
                anim_info.end           = lv_bar_get_max_value(guider_ui.screen_main.bar_edit_progress);
                anim_info.delay         = 10;
                anim_info.duration      = MCU_PARAM_KEY_EDIT_ENTER_TIME - anim_info.delay;
                anim_info.repeat_cnt    = 0;
                anim_info.repeat_delay  = 0;
                break;

            /* Bar超时自动退出动画：慢速从100到0 */
            case ANIM_TYPE_BAR_AUTO_EXIT:
                anim_info.var           = guider_ui.screen_main.bar_edit_progress;
                anim_info.start         = lv_bar_get_max_value(guider_ui.screen_main.bar_edit_progress);
                anim_info.end           = 0;
                anim_info.delay         = 500;        /* 这里的延时是为了长按调节时间时，进度条的连贯性 */
                anim_info.duration      = MCU_PARAM_KEY_EDIT_AUTO_EXIT_TIME - anim_info.delay;
                anim_info.repeat_cnt    = 0;
                anim_info.repeat_delay  = 0;
                break;
        }

        /* 更新当前动画类型 */
        anim_bar_edit_progress_obj.type = type;
    }

    /* 配置 */
    lv_anim_init            (&anim_obj->anim_t);
    lv_anim_set_var         (&anim_obj->anim_t, anim_info.var);
    lv_anim_set_exec_cb     (&anim_obj->anim_t, anim_exec_cb);
    lv_anim_set_completed_cb(&anim_obj->anim_t, anim_completed_cb);
    lv_anim_set_values      (&anim_obj->anim_t, anim_info.start, anim_info.end);
    lv_anim_set_delay       (&anim_obj->anim_t, anim_info.delay);
    lv_anim_set_duration    (&anim_obj->anim_t, anim_info.duration);
    lv_anim_set_repeat_count(&anim_obj->anim_t, anim_info.repeat_cnt);
    lv_anim_set_repeat_delay(&anim_obj->anim_t, anim_info.repeat_delay);
    lv_anim_start(&anim_obj->anim_t);
}

/**
  * @brief 停止动画
  * @param[in]   anim_obj       动画对象
  * @param[out]  void
  * @return void
*/
static void anim_stop(ANIM_OBJECT *anim_obj)
{
    /* 编辑状态进度条 */
    if (anim_obj == &anim_bar_edit_progress_obj)
    {
        /* 删除所有动画 */
        lv_anim_delete(anim_obj->anim_t.var, NULL);
        /* 清空当前动画类型 */
        anim_bar_edit_progress_obj.type = ANIM_TYPE_NULL;

        /* 如果进度条有值 */
        if (0 != lv_bar_get_value(guider_ui.screen_main.bar_edit_progress))
        {
            /* 清空进度条 */
            lv_bar_set_value(guider_ui.screen_main.bar_edit_progress, 0, LV_ANIM_ON);
        }
    }
}

/**
  * @brief UI事件处理回调
  * @param[in]   void
  * @param[out]  void
  * @return void
*/
void ui_event_loop(void)
{
    lv_obj_t *pFocusedObj = lv_group_get_focused(group_main);       /* 当前聚焦对象 */
    EVENT_OBJECT eventObj = {EVENT_TYPE_NULL};

    if (true == Event_Get(EVENT_TARGET_UI, &eventObj))
    {
        switch (eventObj.subType)
        {
            default:
                break;

            /* UI请求进入编辑状态事件 */
            case EVENT_SUBTYPE_UI_EDIT_ENTER_REQUEST:
                /* 不允许运行时编辑 */
                if (false == State_IsRunning())
                {
                    /* 不处于编辑状态 */
                    if (false == State_IsEditing())
                    {
                        /* 开启进度条进入动画 */
                        anim_start(&anim_bar_edit_progress_obj, ANIM_TYPE_BAR_ENTER);
                    }
                }
                break;

            /* UI取消进入编辑状态事件 */
            case EVENT_SUBTYPE_UI_EDIT_ENTER_CANCEL:
                /* 不允许运行时编辑 */
                if (false == State_IsRunning())
                {
                    /* 非编辑状态 */
                    if (false == State_IsEditing())
                    {
                        /* 开启进度条快速回退动画 */
                        anim_start(&anim_bar_edit_progress_obj, ANIM_TYPE_BAR_FAST_REWIND);
                    }
                }
                break;

            /* UI时间步长增加事件 */
            case EVENT_SUBTYPE_UI_TIME_STEP_INCREASE:
                /* 编辑状态 */
                if (true == State_IsEditing())
                {
                    /* 当前聚焦对象为Spinbox */
                    if (true == lv_obj_check_type(pFocusedObj, &lv_spinbox_class))
                    {
                        /* 进位 */
                        lv_spinbox_step_prev(pFocusedObj);

                        /* 根据进位调整长按间隔时间 */
                        /* 十位快，百位慢 */
                        if (10 == lv_spinbox_get_step(pFocusedObj))
                        {
                            lv_indev_set_long_press_repeat_time(indev_keypad, 300);
                        }
                        else
                        {
                            lv_indev_set_long_press_repeat_time(indev_keypad, 450);
                        }
                    }
                }
                break;

            /* UI时间步长复位事件 */
            case EVENT_SUBTYPE_UI_TIME_STEP_RESET:
                /* 当前聚焦对象为Spinbox */
                if (true == lv_obj_check_type(pFocusedObj, &lv_spinbox_class))
                {
                    /* 复原光标位置 */
                    lv_spinbox_set_cursor_pos(pFocusedObj, 0);
                    /* 复原长按间隔 */
                    lv_indev_set_long_press_repeat_time(indev_keypad, 100);
                }
                break;

            /* UI更新运行状态事件 */
            case EVENT_SUBTYPE_UI_UPDATE_RUNNING:
                /* 非编辑状态才允许操作 */
                if (false == State_IsEditing())
                {
                    /* 防止出现先接收到运行事件，再触发ANIM_TYPE_BAR_ENTER完成回调中的进入编辑状态 */
                    if (ANIM_TYPE_NULL != anim_bar_edit_progress_obj.type)
                    {
                        /* 停止当前动画 */
                        anim_stop(&anim_bar_edit_progress_obj);
                    }

                    /* 同步运行状态 */
                    State_SetRunning(!State_IsRunning());

                    /* 更改样式 */
                    if (true == State_IsRunning())
                    {
                        /* 设置文本 */
                        lv_label_set_text(guider_ui.screen_main.label_state, "RUN");
                        /* 设置背景颜色 */
                        lv_obj_set_style_bg_color(guider_ui.screen_main.label_state, lv_color_hex(0x00FF00), LV_PART_MAIN);
                    }
                    else
                    {
                        /* 设置文本 */
                        lv_label_set_text(guider_ui.screen_main.label_state, "STOP");
                        /* 设置背景颜色 */
                        lv_obj_set_style_bg_color(guider_ui.screen_main.label_state, lv_color_hex(0xFF0000), LV_PART_MAIN);
                    }
                }
                break;
        }
    }
}

/**
  * @brief Spinbox定时器回调
  * @param[in]   t      定时器指针
  * @param[out]  void
  * @return void
*/
static void spinbox_timer_cb(lv_timer_t * t)
{
    lv_obj_t *obj = NULL;
    lv_opa_t  opa = LV_OPA_COVER;

    if (NULL == t)
    {
        return;
    }

    /* 获取自定义数据 */
    obj = (lv_obj_t *)lv_timer_get_user_data(t);

    if (NULL == obj)
    {
        return;
    }

    /* 获取当前不透明度 */
    opa = lv_obj_get_style_text_opa(obj, LV_PART_MAIN);

    /* 判断透明度 */
    if (LV_OPA_TRANSP == opa)
    {
        opa = LV_OPA_COVER;
    }
    else
    {
        opa = LV_OPA_TRANSP;
    }

    /* 调整文字透明度 */
    lv_obj_set_style_text_opa(obj, opa, LV_PART_MAIN);
}

/**
  * @brief Spinbox事件回调
  * @param[in]   e      事件指针
  * @param[out]  void
  * @return void
*/
static void spinbox_event_cb(lv_event_t * e)
{
    lv_event_code_t     event       = LV_EVENT_LAST;
    lv_obj_t           *obj         = NULL;
    uint32_t            key         = 0;

    /* 获取变量 */
    event = lv_event_get_code(e);
    obj   = (lv_obj_t *)lv_event_get_user_data(e);
    if (NULL == obj)
    {
        return;
    }

    /* 处理事件 */
    switch (event)
    {
        default:
            break;

        /* 按键事件 */
        case LV_EVENT_KEY:
            /* 非编辑状态不处理 */
            if (true == State_IsEditing())
            {
                /* 获取按键 */
                key = lv_indev_get_key(indev_keypad);

                /* 按键处理 */
                switch (key)
                {
                    default:
                        break;

                    /* UP & DOWN */
                    case LV_KEY_UP:
                    case LV_KEY_DOWN:
                        /* 数字长显 */
                        lv_obj_set_style_text_opa(obj, LV_OPA_COVER, LV_PART_MAIN);
                        /* 一直复位着定时器（闪烁） */
                        lv_timer_reset(timer_spinbox_blink);

                        /* 重置超时自动退出动画 */
                        anim_start(&anim_bar_edit_progress_obj, ANIM_TYPE_BAR_AUTO_EXIT);
                        break;

                    /* ENTER */
                    case LV_KEY_ENTER:
                        /* 复原光标位置 */
                        lv_spinbox_set_cursor_pos(obj, 0);
                        /* 复原长按间隔 */
                        lv_indev_set_long_press_repeat_time(indev_keypad, 100);

                        /* 重置超时自动退出动画 */
                        anim_start(&anim_bar_edit_progress_obj, ANIM_TYPE_BAR_AUTO_EXIT);

                        /* 切换到下一个对象 */
                        lv_group_focus_next(group_main);
                        break;
                }
            }
            break;

        /* 获得焦点事件 */
        case LV_EVENT_FOCUSED:
            /* 非编辑状态不处理 */
            if (true == State_IsEditing())
            {
                /* 更新定时器（闪烁）的用户数据 */
                lv_timer_set_user_data(timer_spinbox_blink, obj);
                /* 恢复定时器（闪烁） */
                lv_timer_reset (timer_spinbox_blink);
                lv_timer_resume(timer_spinbox_blink);
                /* 强制隐藏文字 */
                lv_obj_set_style_text_opa(obj, LV_OPA_TRANSP, LV_PART_MAIN);
            }
            break;

        /* 失去焦点事件 */
        case LV_EVENT_DEFOCUSED:
            /* 暂停定时器（闪烁） */
            lv_timer_pause(timer_spinbox_blink);
            /* 强制显示文字 */
            lv_obj_set_style_text_opa(obj, LV_OPA_COVER, LV_PART_MAIN);
            break;
    }
}

/**
  * @brief Roller定时器回调
  * @param[in]   t      定时器指针
  * @param[out]  void
  * @return void
*/
static void roller_timer_cb(lv_timer_t * t)
{
    lv_obj_t *obj = NULL;
    lv_opa_t  opa = LV_OPA_COVER;

    /* 获取自定义数据 */
    obj = (lv_obj_t *)lv_timer_get_user_data(t);
    if (NULL == obj)
    {
        return;
    }

    /* 获取当前不透明度 */
    opa = lv_obj_get_style_text_opa(obj, LV_PART_SELECTED);

    /* 判断透明度 */
    if (LV_OPA_TRANSP == opa)
    {
        opa = LV_OPA_COVER;
    }
    else
    {
        opa = LV_OPA_TRANSP;
    }

    /* 调整文字透明度 */
    lv_obj_set_style_text_opa(obj, opa, LV_PART_SELECTED);
}

/**
  * @brief Roller事件回调
  * @param[in]   e      事件指针
  * @param[out]  void
  * @return void
*/
static void roller_event_cb(lv_event_t * e)
{
    lv_event_code_t     event       = LV_EVENT_LAST;
    lv_obj_t           *obj         = NULL;
    uint32_t            key         = 0;

    /* 获取变量 */
    event = lv_event_get_code(e);
    obj   = (lv_obj_t *)lv_event_get_user_data(e);
    if (NULL == obj)
    {
        return;
    }

    /* 处理事件 */
    switch (event)
    {
        default:
            break;

        /* 按键事件 */
        case LV_EVENT_KEY:
            /* 非编辑状态不处理 */
            if (true == State_IsEditing())
            {
                /* 获取按键 */
                key = lv_indev_get_key(indev_keypad);

                /* 按键处理 */
                switch (key)
                {
                    default:
                        break;

                    /* UP & DOWN */
                    case LV_KEY_UP:
                    case LV_KEY_DOWN:
                        /* 数字长显 */
                        lv_obj_set_style_text_opa(obj, LV_OPA_COVER, LV_PART_SELECTED);
                        /* 一直复位着定时器（闪烁） */
                        lv_timer_reset(timer_roller_blink);

                        /* 重置超时自动退出动画 */
                        anim_start(&anim_bar_edit_progress_obj, ANIM_TYPE_BAR_AUTO_EXIT);
                        break;

                        /* ENTER */
                    case LV_KEY_ENTER:
                        /* 当前是最后一个对象 */
                        if ((lv_group_get_obj_by_index(group_main, (lv_group_get_obj_count(group_main) - 1))) == obj)
                        {
                            /* 这里不重置的原因是已经全部编辑完毕，需要进度条快速回退 */
                            anim_start(&anim_bar_edit_progress_obj, ANIM_TYPE_BAR_MANUAL_EXIT);
                        }
                        else
                        {
                            /* 重置超时自动退出动画 */
                            anim_start(&anim_bar_edit_progress_obj, ANIM_TYPE_BAR_AUTO_EXIT);

                            /* 切换到下一个对象 */
                            lv_group_focus_next(group_main);
                        }
                        break;
                }
            }
            break;

        /* 获得焦点事件 */
        case LV_EVENT_FOCUSED:
            /* 非编辑状态不处理 */
            if (true == State_IsEditing())
            {
                /* 更新定时器（闪烁）的用户数据 */
                lv_timer_set_user_data(timer_roller_blink, obj);
                /* 恢复定时器（闪烁） */
                lv_timer_reset (timer_roller_blink);
                lv_timer_resume(timer_roller_blink);
                /* 强制隐藏文字 */
                lv_obj_set_style_text_opa(obj, LV_OPA_TRANSP, LV_PART_SELECTED);
            }
            break;

        /* 失去焦点事件 */
        case LV_EVENT_DEFOCUSED:
            /* 暂停定时器（闪烁） */
            lv_timer_pause(timer_roller_blink);
            /* 强制显示文字 */
            lv_obj_set_style_text_opa(obj, LV_OPA_COVER, LV_PART_SELECTED);
            break;
    }
}

/**
 * Create a demo application
 */

void custom_init(gg_ui_t *ui)
{
    PARAM_OBJECT *pParamObj = Param_GetObj();

    /* 创建变量 */
    group_main          = lv_group_create();
    timer_spinbox_blink = lv_timer_create(spinbox_timer_cb, MCU_PARAM_UI_SPINBOX_BLINK_PERIOD_MS, NULL);
    timer_roller_blink  = lv_timer_create(roller_timer_cb,  MCU_PARAM_UI_ROLLER_BLINK_PERIOD_MS,  NULL);

    if ((NULL == ui                 )
     || (NULL == group_main         )
     || (NULL == timer_spinbox_blink)
     || (NULL == timer_roller_blink ))
    {
        PRT(PRT_ERR, "[ERROR][UI Init Fail!][%s %d]", __FUNCTION__, __LINE__);
        while(1);
    }

    /* 暂停定时器 */
    lv_timer_pause(timer_spinbox_blink);
    lv_timer_pause(timer_roller_blink);

    /* 将组绑定到输入设备 */
    lv_indev_set_group(indev_keypad, group_main);

    /* 将对象绑定到组 */
    lv_group_add_obj(group_main, guider_ui.screen_main.spinbox_time_on);
    lv_group_add_obj(group_main, guider_ui.screen_main.roller_time_on_unit);
    lv_group_add_obj(group_main, guider_ui.screen_main.spinbox_time_off);
    lv_group_add_obj(group_main, guider_ui.screen_main.roller_time_off_unit);

    /* Spinbox */
    lv_obj_add_event_cb(guider_ui.screen_main.spinbox_time_on,      spinbox_event_cb,   LV_EVENT_KEY,           guider_ui.screen_main.spinbox_time_on);
    lv_obj_add_event_cb(guider_ui.screen_main.spinbox_time_on,      spinbox_event_cb,   LV_EVENT_FOCUSED,       guider_ui.screen_main.spinbox_time_on);
    lv_obj_add_event_cb(guider_ui.screen_main.spinbox_time_on,      spinbox_event_cb,   LV_EVENT_DEFOCUSED,     guider_ui.screen_main.spinbox_time_on);
    lv_obj_add_event_cb(guider_ui.screen_main.spinbox_time_off,     spinbox_event_cb,   LV_EVENT_KEY,           guider_ui.screen_main.spinbox_time_off);
    lv_obj_add_event_cb(guider_ui.screen_main.spinbox_time_off,     spinbox_event_cb,   LV_EVENT_FOCUSED,       guider_ui.screen_main.spinbox_time_off);
    lv_obj_add_event_cb(guider_ui.screen_main.spinbox_time_off,     spinbox_event_cb,   LV_EVENT_DEFOCUSED,     guider_ui.screen_main.spinbox_time_off);
    /* Roller */
    lv_obj_add_event_cb(guider_ui.screen_main.roller_time_on_unit,  roller_event_cb,    LV_EVENT_KEY,           guider_ui.screen_main.roller_time_on_unit);
    lv_obj_add_event_cb(guider_ui.screen_main.roller_time_on_unit,  roller_event_cb,    LV_EVENT_FOCUSED,       guider_ui.screen_main.roller_time_on_unit);
    lv_obj_add_event_cb(guider_ui.screen_main.roller_time_on_unit,  roller_event_cb,    LV_EVENT_DEFOCUSED,     guider_ui.screen_main.roller_time_on_unit);
    lv_obj_add_event_cb(guider_ui.screen_main.roller_time_off_unit, roller_event_cb,    LV_EVENT_KEY,           guider_ui.screen_main.roller_time_off_unit);
    lv_obj_add_event_cb(guider_ui.screen_main.roller_time_off_unit, roller_event_cb,    LV_EVENT_FOCUSED,       guider_ui.screen_main.roller_time_off_unit);
    lv_obj_add_event_cb(guider_ui.screen_main.roller_time_off_unit, roller_event_cb,    LV_EVENT_DEFOCUSED,     guider_ui.screen_main.roller_time_off_unit);

    /* 更新参数 */
    lv_spinbox_set_value  (guider_ui.screen_main.spinbox_time_on,       pParamObj->relayCloseObj.time);
    lv_spinbox_set_value  (guider_ui.screen_main.spinbox_time_off,      pParamObj->relayOpenObj.time);
    lv_roller_set_selected(guider_ui.screen_main.roller_time_on_unit,   pParamObj->relayCloseObj.unit,  LV_ANIM_OFF);
    lv_roller_set_selected(guider_ui.screen_main.roller_time_off_unit,  pParamObj->relayOpenObj.unit,   LV_ANIM_OFF);
}
