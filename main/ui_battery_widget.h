/**
 * @file ui_battery_widget.h
 * @brief 电池状态 UI 组件 - 可复用
 */

#ifndef UI_BATTERY_WIDGET_H
#define UI_BATTERY_WIDGET_H

#include "esp_err.h"
#include "lvgl.h"
#include "battery_manager.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct battery_widget battery_widget_t;

/**
 * @brief 创建电池状态组件
 * @param parent LVGL 父对象
 * @param x X 坐标
 * @param y Y 坐标
 * @return 组件句柄，失败返回 NULL
 */
battery_widget_t *battery_widget_create(lv_obj_t *parent, int x, int y);

/**
 * @brief 删除电池组件
 * @param widget 组件句柄
 */
void battery_widget_delete(battery_widget_t *widget);

/**
 * @brief 更新组件显示（必须在 LVGL 锁内调用）
 * @param widget 组件句柄
 * @return ESP_OK 成功
 */
esp_err_t battery_widget_update(battery_widget_t *widget);

/**
 * @brief 获取组件根对象
 * @param widget 组件句柄
 * @return lv_obj_t* 根对象
 */
lv_obj_t *battery_widget_get_root(battery_widget_t *widget);

#ifdef __cplusplus
}
#endif

#endif // UI_BATTERY_WIDGET_H
