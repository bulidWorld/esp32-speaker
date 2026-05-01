/**
 * @file main.c
 * @brief LVGL 电池状态显示 + 系统监控
 */

#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "esp_err.h"
#include "esp_timer.h"
#include "lvgl.h"
#include "bsp/esp-bsp.h"
#include "bsp/display.h"
#include "driver/i2c_master.h"

#include "battery_manager.h"
#include "display_manager.h"
#include "ui_battery_widget.h"
#include "ui_system_info_widget.h"
#include "system_monitor.h"

static const char *TAG = "main";

#define UI_UPDATE_INTERVAL_MS  2000
#define BATTERY_UPDATE_MS      10000

static battery_widget_t *s_battery_widget = NULL;
static system_info_widget_t *s_system_widget = NULL;

/**
 * @brief UI 更新回调 - 在 LVGL 锁内执行
 */
static void ui_update_callback(void *user_data)
{
    if (s_battery_widget) {
        battery_widget_update(s_battery_widget);
    }
    if (s_system_widget) {
        system_info_widget_update(s_system_widget);
    }
}

/**
 * @brief UI 刷新任务
 */
static void ui_refresh_task(void *pvParameters)
{
    ESP_LOGI(TAG, "UI refresh task started (interval: %d ms)", UI_UPDATE_INTERVAL_MS);

    while (1) {
        display_manager_submit_update(ui_update_callback, NULL);
        vTaskDelay(pdMS_TO_TICKS(UI_UPDATE_INTERVAL_MS));
    }
}

/**
 * @brief 电池监控任务 - 串口打印 + NVS 保存
 */
static void battery_monitor_task(void *pvParameters)
{
    ESP_LOGI(TAG, "Battery monitor task started");
    vTaskDelay(pdMS_TO_TICKS(1000));

    uint32_t print_count = 0;

    while (1) {
        print_count++;
        ESP_LOGI(TAG, "=== Battery Status Update #%d ===", print_count);
        battery_print_info();
        vTaskDelay(pdMS_TO_TICKS(BATTERY_UPDATE_MS));
    }
}

void app_main(void)
{
    ESP_LOGI(TAG, "============================================");
    ESP_LOGI(TAG, "  ESP-Brookesia: LVGL Battery Monitor v1");
    ESP_LOGI(TAG, "  ESP32-S3-Touch-AMOLED-2.16");
    ESP_LOGI(TAG, "============================================");

    // 1. 初始化显示子系统（包含 BSP、LVGL、I2C、SPI、LCD）
    esp_err_t ret = display_manager_init();
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Failed to initialize display: %s", esp_err_to_name(ret));
    }

    // 2. 共享 I2C 总线给电池管理器
    i2c_master_bus_handle_t i2c_bus = bsp_i2c_get_handle();
    if (i2c_bus != NULL) {
        battery_manager_set_i2c_bus_handle(i2c_bus);
        ESP_LOGI(TAG, "I2C bus handle shared with battery manager");
    }

    // 3. 初始化电池管理器
    ret = battery_manager_init();
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Failed to initialize battery manager: %s", esp_err_to_name(ret));
    }

    // 4. 初始化系统监控
    system_monitor_init();

    // 5. 创建 UI 组件
    if (display_manager_lock(-1)) {
        lv_obj_t *screen = lv_screen_active();
        lv_obj_set_style_bg_color(screen, lv_color_hex(0x0d0d1a), 0);
        lv_obj_set_style_bg_grad_dir(screen, LV_GRAD_DIR_VER, 0);
        lv_obj_set_style_bg_grad_color(screen, lv_color_hex(0x1a1a2e), 1);

        // 电池组件
        s_battery_widget = battery_widget_create(screen, 10, 10);

        // 系统信息组件
        s_system_widget = system_info_widget_create(screen, 10, 80);

        display_manager_unlock();
    } else {
        ESP_LOGE(TAG, "Failed to acquire LVGL lock for widget creation");
    }

    // 6. 创建后台任务
    xTaskCreate(battery_monitor_task, "battery_monitor", 4096, NULL, 5, NULL);
    xTaskCreate(ui_refresh_task, "ui_refresh", 4096, NULL, 10, NULL);

    ESP_LOGI(TAG, "System initialized, entering main loop");

    // 主任务空闲循环
    while (1) {
        vTaskDelay(pdMS_TO_TICKS(5000));
    }
}
