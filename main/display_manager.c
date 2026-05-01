/**
 * @file display_manager.c
 * @brief LVGL 显示抽象层实现
 */

#include "display_manager.h"

#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "freertos/task.h"
#include "bsp/esp-bsp.h"
#include "bsp/display.h"

static const char *TAG = "DisplayMgr";

static lv_display_t *s_disp = NULL;
static QueueHandle_t s_update_queue = NULL;

typedef struct {
    display_update_cb_t callback;
    void *user_data;
} display_update_msg_t;

/**
 * @brief UI 更新任务 - 从队列取消息并在 LVGL 锁内执行回调
 */
static void ui_update_task(void *pvParameters)
{
    display_update_msg_t msg;
    const TickType_t max_delay = pdMS_TO_TICKS(100);

    while (1) {
        if (xQueueReceive(s_update_queue, &msg, max_delay) == pdPASS) {
            if (display_manager_lock(-1)) {
                if (msg.callback) {
                    msg.callback(msg.user_data);
                }
                display_manager_unlock();
            } else {
                ESP_LOGW(TAG, "Failed to acquire LVGL lock for UI update");
            }
        }
    }
}

esp_err_t display_manager_init(void)
{
    if (s_disp != NULL) {
        return ESP_OK;
    }

    ESP_LOGI(TAG, "Starting BSP display...");
    s_disp = bsp_display_start();
    if (s_disp == NULL) {
        ESP_LOGE(TAG, "Failed to start display");
        return ESP_FAIL;
    }

    ESP_LOGI(TAG, "Display initialized: %dx%d",
             lv_display_get_horizontal_resolution(s_disp),
             lv_display_get_vertical_resolution(s_disp));

    // 创建 UI 更新队列
    s_update_queue = xQueueCreate(16, sizeof(display_update_msg_t));
    if (s_update_queue == NULL) {
        ESP_LOGE(TAG, "Failed to create update queue");
        return ESP_ERR_NO_MEM;
    }

    // 创建 UI 更新任务
    BaseType_t ret = xTaskCreate(
        ui_update_task,
        "ui_update",
        4096,
        NULL,
        10,
        NULL
    );
    if (ret != pdPASS) {
        ESP_LOGE(TAG, "Failed to create UI update task");
        return ESP_FAIL;
    }

    ESP_LOGI(TAG, "Display manager initialized");
    return ESP_OK;
}

lv_display_t *display_manager_get_disp(void)
{
    return s_disp;
}

bool display_manager_lock(int timeout_ms)
{
    return bsp_display_lock(timeout_ms);
}

void display_manager_unlock(void)
{
    bsp_display_unlock();
}

esp_err_t display_manager_submit_update(display_update_cb_t callback, void *user_data)
{
    if (s_update_queue == NULL || callback == NULL) {
        return ESP_ERR_INVALID_STATE;
    }

    display_update_msg_t msg = {
        .callback = callback,
        .user_data = user_data,
    };

    if (xQueueSend(s_update_queue, &msg, pdMS_TO_TICKS(100)) != pdPASS) {
        ESP_LOGW(TAG, "Update queue full, dropping callback");
        return ESP_ERR_NO_MEM;
    }
    return ESP_OK;
}
