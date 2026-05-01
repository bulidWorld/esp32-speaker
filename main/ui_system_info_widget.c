/**
 * @file ui_system_info_widget.c
 * @brief 系统信息 UI 组件实现
 */

#include "ui_system_info_widget.h"

#include "esp_log.h"
#include "system_monitor.h"
#include <stdio.h>
#include <string.h>

static const char *TAG = "SysInfoWidget";

#define WIDGET_WIDTH  280
#define WIDGET_HEIGHT 90

struct system_info_widget {
    lv_obj_t *root;
    lv_obj_t *label_free_heap;
    lv_obj_t *label_min_heap;
    lv_obj_t *label_cpu;
    lv_obj_t *label_temp;
};

system_info_widget_t *system_info_widget_create(lv_obj_t *parent, int x, int y)
{
    system_info_widget_t *widget = calloc(1, sizeof(system_info_widget_t));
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

    lv_obj_t *label;
    char buf[64];

    // Free Heap
    label = lv_label_create(widget->root);
    snprintf(buf, sizeof(buf), "Free Heap:  -- KB");
    lv_label_set_text(label, buf);
    lv_obj_set_pos(label, 10, 8);
    lv_obj_set_style_text_color(label, lv_color_hex(0xaaaaaa), LV_PART_MAIN);
    lv_obj_set_style_text_font(label, &lv_font_montserrat_14, LV_PART_MAIN);
    widget->label_free_heap = label;

    // Min Heap
    label = lv_label_create(widget->root);
    snprintf(buf, sizeof(buf), "Min Heap:   -- KB");
    lv_label_set_text(label, buf);
    lv_obj_set_pos(label, 10, 28);
    lv_obj_set_style_text_color(label, lv_color_hex(0xaaaaaa), LV_PART_MAIN);
    lv_obj_set_style_text_font(label, &lv_font_montserrat_14, LV_PART_MAIN);
    widget->label_min_heap = label;

    // CPU Usage
    label = lv_label_create(widget->root);
    snprintf(buf, sizeof(buf), "CPU:        --%%");
    lv_label_set_text(label, buf);
    lv_obj_set_pos(label, 10, 48);
    lv_obj_set_style_text_color(label, lv_color_hex(0xaaaaaa), LV_PART_MAIN);
    lv_obj_set_style_text_font(label, &lv_font_montserrat_14, LV_PART_MAIN);
    widget->label_cpu = label;

    // Temperature
    label = lv_label_create(widget->root);
    snprintf(buf, sizeof(buf), "Temperature: --.- C");
    lv_label_set_text(label, buf);
    lv_obj_set_pos(label, 10, 68);
    lv_obj_set_style_text_color(label, lv_color_hex(0xaaaaaa), LV_PART_MAIN);
    lv_obj_set_style_text_font(label, &lv_font_montserrat_14, LV_PART_MAIN);
    widget->label_temp = label;

    ESP_LOGI(TAG, "System info widget created at (%d, %d)", x, y);
    return widget;
}

void system_info_widget_delete(system_info_widget_t *widget)
{
    if (!widget) return;
    if (widget->root) {
        lv_obj_del(widget->root);
    }
    free(widget);
}

esp_err_t system_info_widget_update(system_info_widget_t *widget)
{
    if (!widget) {
        return ESP_ERR_INVALID_ARG;
    }

    system_snapshot_t snap;
    esp_err_t ret = system_monitor_snapshot(&snap);
    if (ret != ESP_OK) {
        ESP_LOGW(TAG, "Failed to get system snapshot");
        return ret;
    }

    char buf[64];

    // Free Heap
    uint32_t free_kb = snap.free_heap / 1024;
    snprintf(buf, sizeof(buf), "Free Heap:  %lu KB", (unsigned long)free_kb);
    lv_label_set_text(widget->label_free_heap, buf);

    // Color: red if < 50KB, orange if < 100KB, green otherwise
    lv_color_t heap_color;
    if (snap.free_heap < 50 * 1024) {
        heap_color = lv_color_hex(0xff3333);
    } else if (snap.free_heap < 100 * 1024) {
        heap_color = lv_color_hex(0xffaa00);
    } else {
        heap_color = lv_color_hex(0x00cc44);
    }
    lv_obj_set_style_text_color(widget->label_free_heap, heap_color, LV_PART_MAIN);

    // Min Heap
    uint32_t min_kb = snap.min_free_heap / 1024;
    snprintf(buf, sizeof(buf), "Min Heap:   %lu KB", (unsigned long)min_kb);
    lv_label_set_text(widget->label_min_heap, buf);

    // CPU Usage
    if (snap.cpu_usage_percent >= 0) {
        snprintf(buf, sizeof(buf), "CPU:        %d%%", snap.cpu_usage_percent);
    } else {
        snprintf(buf, sizeof(buf), "CPU:        N/A");
    }
    lv_label_set_text(widget->label_cpu, buf);

    // Color CPU usage
    lv_color_t cpu_color;
    if (snap.cpu_usage_percent >= 80) {
        cpu_color = lv_color_hex(0xff3333);
    } else if (snap.cpu_usage_percent >= 50) {
        cpu_color = lv_color_hex(0xffaa00);
    } else {
        cpu_color = lv_color_hex(0x00aaff);
    }
    lv_obj_set_style_text_color(widget->label_cpu, cpu_color, LV_PART_MAIN);

    // Temperature
    snprintf(buf, sizeof(buf), "Temperature: %.1f C", (double)snap.temperature_c);
    lv_label_set_text(widget->label_temp, buf);

    return ESP_OK;
}

lv_obj_t *system_info_widget_get_root(system_info_widget_t *widget)
{
    if (!widget) return NULL;
    return widget->root;
}
