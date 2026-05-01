/**
 * @file display_manager.h
 * @brief LVGL 显示抽象层 - 封装 BSP/LVGL 底层细节
 */

#ifndef DISPLAY_MANAGER_H
#define DISPLAY_MANAGER_H

#include "esp_err.h"
#include "lvgl.h"
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief UI 更新回调函数类型
 * 在 LVGL 锁内执行，可安全调用 LVGL API
 */
typedef void (*display_update_cb_t)(void *user_data);

/**
 * @brief 初始化显示子系统
 * 调用 bsp_display_start()，设置 LVGL 相关资源
 * @return ESP_OK 成功，其他失败
 */
esp_err_t display_manager_init(void);

/**
 * @brief 获取 LVGL 显示句柄
 * @return lv_display_t 指针
 */
lv_display_t *display_manager_get_disp(void);

/**
 * @brief 锁定 LVGL 互斥锁
 * @param timeout_ms 超时时间 (ms)，-1 表示无限等待
 * @return true 成功获取锁
 */
bool display_manager_lock(int timeout_ms);

/**
 * @brief 释放 LVGL 互斥锁
 */
void display_manager_unlock(void);

/**
 * @brief 提交 UI 更新（在 LVGL 锁内执行回调）
 * 从非 LVGL 任务更新 UI 时调用此函数
 * @param callback 回调函数
 * @param user_data 用户数据
 * @return ESP_OK 成功，其他失败
 */
esp_err_t display_manager_submit_update(display_update_cb_t callback, void *user_data);

#ifdef __cplusplus
}
#endif

#endif // DISPLAY_MANAGER_H
