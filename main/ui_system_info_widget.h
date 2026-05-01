/**
 * @file ui_system_info_widget.h
 * @brief 系统信息 UI 组件 - 可复用
 */

#ifndef UI_SYSTEM_INFO_WIDGET_H
#define UI_SYSTEM_INFO_WIDGET_H

#include "esp_err.h"
#include "lvgl.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct system_info_widget system_info_widget_t;

/**
 * @brief 创建系统信息组件
 * @param parent LVGL 父对象
 * @param x X 坐标
 * @param y Y 坐标
 * @return 组件句柄，失败返回 NULL
 */
system_info_widget_t *system_info_widget_create(lv_obj_t *parent, int x, int y);

/**
 * @brief 删除系统信息组件
 * @param widget 组件句柄
 */
void system_info_widget_delete(system_info_widget_t *widget);

/**
 * @brief 更新组件显示（必须在 LVGL 锁内调用）
 * @param widget 组件句柄
 * @return ESP_OK 成功
 */
esp_err_t system_info_widget_update(system_info_widget_t *widget);

/**
 * @brief 获取组件根对象
 * @param widget 组件句柄
 * @return lv_obj_t* 根对象
 */
lv_obj_t *system_info_widget_get_root(system_info_widget_t *widget);

#ifdef __cplusplus
}
#endif

#endif // UI_SYSTEM_INFO_WIDGET_H
