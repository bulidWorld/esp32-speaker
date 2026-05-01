/**
 * @file ui_battery_widget.c
 * @brief 电池状态 UI 组件实现
 */

#include "ui_battery_widget.h"

#include "esp_log.h"
#include <stdio.h>
#include <string.h>

static const char *TAG = "BatWidget";

#define WIDGET_WIDTH  280
#define WIDGET_HEIGHT 60

struct battery_widget {
    lv_obj_t *root;
    lv_obj_t *label_percent;    // "78%"
    lv_obj_t *bar;              // 电量进度条
    lv_obj_t *label_charging;   // 充电图标
    lv_obj_t *label_voltage;    // "4.12V"
    int32_t last_percentage;
};

battery_widget_t *battery_widget_create(lv_obj_t *parent, int x, int y)
{
    battery_widget_t *widget = calloc(1, sizeof(battery_widget_t));
    if (!widget) {
        ESP_LOGE(TAG, "Failed to allocate widget");
        return NULL;
    }

    // 创建容器
    widget->root = lv_obj_create(parent);
    lv_obj_set_pos(widget->root, x, y);
    lv_obj_set_size(widget->root, WIDGET_WIDTH, WIDGET_HEIGHT);
    lv_obj_set_style_bg_color(widget->root, lv_color_hex(0x1a1a2e), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(widget->root, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_border_width(widget->root, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(widget->root, 8, LV_PART_MAIN);

    // 充电图标（左上角）
    widget->label_charging = lv_label_create(widget->root);
    lv_label_set_text(widget->label_charging, "");
    lv_obj_set_pos(widget->label_charging, 8, 8);
    lv_obj_set_style_text_color(widget->label_charging, lv_color_hex(0x00ff88), LV_PART_MAIN);
    lv_obj_set_style_text_font(widget->label_charging, &lv_font_montserrat_16, LV_PART_MAIN);

    // 百分比标签
    widget->label_percent = lv_label_create(widget->root);
    lv_label_set_text(widget->label_percent, "--%");
    lv_obj_set_pos(widget->label_percent, 40, 4);
    lv_obj_set_style_text_color(widget->label_percent, lv_color_hex(0xffffff), LV_PART_MAIN);
    lv_obj_set_style_text_font(widget->label_percent, &lv_font_montserrat_24, LV_PART_MAIN);

    // 电量进度条
    widget->bar = lv_bar_create(widget->root);
    lv_obj_set_size(widget->bar, WIDGET_WIDTH - 16, 12);
    lv_obj_set_pos(widget->bar, 8, 32);
    lv_bar_set_range(widget->bar, 0, 100);
    lv_bar_set_value(widget->bar, 0, LV_ANIM_OFF);
    lv_obj_set_style_bg_color(widget->bar, lv_color_hex(0x333333), LV_PART_INDICATOR);
    lv_obj_set_style_bg_color(widget->bar, lv_color_hex(0x006600), LV_PART_MAIN);
    lv_obj_set_style_radius(widget->bar, 6, LV_PART_MAIN);
    lv_obj_set_style_radius(widget->bar, 6, LV_PART_INDICATOR);

    // 电压标签
    widget->label_voltage = lv_label_create(widget->root);
    lv_label_set_text(widget->label_voltage, "---mV");
    lv_obj_set_pos(widget->label_voltage, 8, 48);
    lv_obj_set_style_text_color(widget->label_voltage, lv_color_hex(0x888888), LV_PART_MAIN);
    lv_obj_set_style_text_font(widget->label_voltage, &lv_font_montserrat_12, LV_PART_MAIN);

    widget->last_percentage = -1;

    ESP_LOGI(TAG, "Battery widget created at (%d, %d)", x, y);
    return widget;
}

void battery_widget_delete(battery_widget_t *widget)
{
    if (!widget) return;
    if (widget->root) {
        lv_obj_del(widget->root);
    }
    free(widget);
}

esp_err_t battery_widget_update(battery_widget_t *widget)
{
    if (!widget) {
        return ESP_ERR_INVALID_ARG;
    }

    battery_info_t info;
    esp_err_t ret = battery_get_info(&info);
    if (ret != ESP_OK) {
        ESP_LOGW(TAG, "Failed to get battery info");
        return ret;
    }

    // 更新百分比
    char buf[16];
    snprintf(buf, sizeof(buf), "%d%%", (int)info.battery_percentage);
    lv_label_set_text(widget->label_percent, buf);

    // 更新进度条
    lv_bar_set_value(widget->bar, (int32_t)info.battery_percentage, LV_ANIM_ON);

    // 根据电量设置颜色
    lv_color_t bar_color;
    if (info.battery_percentage <= 15) {
        bar_color = lv_color_hex(0xff3333); // 红色 - 低电量
    } else if (info.battery_percentage <= 30) {
        bar_color = lv_color_hex(0xffaa00); // 橙色 - 警告
    } else {
        bar_color = lv_color_hex(0x00cc44); // 绿色 - 正常
    }

    // 充电时闪烁效果
    if (info.is_charging) {
        lv_label_set_text(widget->label_charging, "\xEF\x83\x87"); // 充电图标 (如果字体支持)
        lv_obj_set_style_text_color(widget->label_charging, lv_color_hex(0x00ff88), LV_PART_MAIN);
        // 充电时颜色偏绿
        bar_color = lv_color_hex(0x00ff88);
    } else {
        lv_label_set_text(widget->label_charging, "");
    }

    lv_obj_set_style_bg_color(widget->bar, bar_color, LV_PART_INDICATOR);

    // 更新电压
    snprintf(buf, sizeof(buf), "%ld mV", (long)info.battery_voltage);
    lv_label_set_text(widget->label_voltage, buf);

    widget->last_percentage = info.battery_percentage;

    return ESP_OK;
}

lv_obj_t *battery_widget_get_root(battery_widget_t *widget)
{
    if (!widget) return NULL;
    return widget->root;
}
