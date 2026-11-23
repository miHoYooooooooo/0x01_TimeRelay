/*
* Copyright 2026 NXP
* NXP Proprietary. This software is owned or controlled by NXP and may only be used strictly in
* accordance with the applicable license terms. By expressly accepting such terms or by downloading, installing,
* activating and/or otherwise using the software, you are agreeing that you have read, and that you agree to
* comply with and are bound by, such license terms.  If you do not agree to be bound by the applicable license
* terms, then you may not retain, install, activate or otherwise use the software.
*/

#ifndef CUSTOM_H
#define CUSTOM_H
#ifdef __cplusplus
extern "C" {
#endif

#include "../generated/gui_guider.h"

/**
  * @brief 运行状态UI更新
  * @param[in]   void
  * @param[out]  void
  * @return void
*/
void run_state_ui_update(void);

/**
  * @brief 剩余时间UI更新
  * @param[in]   time_on_left       ON数值
  * @param[in]   time_off_left      OFF数值
  * @param[out]  void
  * @return void
*/
void time_left_ui_update(uint32_t time_on_left, uint32_t time_off_left);

void custom_init(gg_ui_t *ui);

#ifdef __cplusplus
}
#endif
#endif /* CUSTOM_H */
