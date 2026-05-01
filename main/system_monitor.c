/**
 * @file system_monitor.c
 * @brief 系统监控实现
 */

#include "system_monitor.h"

#include "sdkconfig.h"
#include "esp_log.h"
#include "esp_heap_caps.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "battery_manager.h"

static const char *TAG = "SysMonitor";

static bool s_initialized = false;

/**
 * @brief 通过 FreeRTOS 运行时统计计算 CPU 占用率
 */
int system_monitor_get_cpu_usage(void)
{
#if configGENERATE_RUN_TIME_STATS
    TaskStatus_t *task_array = NULL;
    UBaseType_t task_count;
    uint32_t total_time;
    int cpu_pct = -1;

    task_count = uxTaskGetNumberOfTasks();
    if (task_count == 0) {
        return -1;
    }

    size_t array_size = task_count * sizeof(TaskStatus_t);
    task_array = pvPortMalloc(array_size);
    if (task_array == NULL) {
        ESP_LOGW(TAG, "Failed to allocate task status array");
        return -1;
    }

    task_count = uxTaskGetSystemState(task_array, task_count, &total_time);
    if (task_count == 0 || total_time == 0) {
        vPortFree(task_array);
        return -1;
    }

    uint32_t busy_time = 0;
    for (UBaseType_t i = 0; i < task_count; i++) {
        // 非 IDLE 任务的运行时间 = 系统忙碌时间
        if (strncmp(task_array[i].pcTaskName, "IDLE", 4) != 0) {
            busy_time += task_array[i].ulRunTimeCounter;
        }
    }
    cpu_pct = (busy_time * 100) / total_time;
    if (cpu_pct > 100) cpu_pct = 100;

    vPortFree(task_array);
    return cpu_pct;
#else
    // Fallback: 使用任务列表粗略估算
    TaskStatus_t *task_array = NULL;
    UBaseType_t task_count;
    int cpu_pct = -1;

    task_count = uxTaskGetNumberOfTasks();
    if (task_count == 0) {
        return -1;
    }

    size_t array_size = task_count * sizeof(TaskStatus_t);
    task_array = pvPortMalloc(array_size);
    if (task_array == NULL) {
        return -1;
    }

    task_count = uxTaskGetSystemState(task_array, task_count, NULL);
    if (task_count > 0) {
        // 统计处于 Running 状态的任务数（非精确方法）
        uint32_t ready_count = 0;
        for (UBaseType_t i = 0; i < task_count; i++) {
            if (task_array[i].eCurrentState == eReady) {
                ready_count++;
            }
        }
        // 如果有任务在 Ready 状态，说明 CPU 有压力
        cpu_pct = (ready_count > 0) ? 25 : 5;
    }

    vPortFree(task_array);
    return cpu_pct;
#endif
}

uint32_t system_monitor_get_free_heap(void)
{
    return esp_get_free_heap_size();
}

uint32_t system_monitor_get_min_free_heap(void)
{
    return esp_get_minimum_free_heap_size();
}

esp_err_t system_monitor_init(void)
{
    if (s_initialized) {
        return ESP_OK;
    }

    ESP_LOGI(TAG, "System monitor initialized");
    ESP_LOGI(TAG, "Free heap: %lu bytes", (unsigned long)system_monitor_get_free_heap());
#ifdef CONFIG_FREERTOS_GENERATE_RUN_TIME_STATS
    ESP_LOGI(TAG, "Run time stats: enabled");
#else
    ESP_LOGI(TAG, "Run time stats: disabled");
#endif

    s_initialized = true;
    return ESP_OK;
}

esp_err_t system_monitor_snapshot(system_snapshot_t *out)
{
    if (!out) {
        return ESP_ERR_INVALID_ARG;
    }

    memset(out, 0, sizeof(system_snapshot_t));

    out->free_heap = system_monitor_get_free_heap();
    out->min_free_heap = system_monitor_get_min_free_heap();
    out->total_heap = heap_caps_get_total_size(MALLOC_CAP_DEFAULT);
    out->cpu_usage_percent = system_monitor_get_cpu_usage();

    // 从电池管理器获取温度
    battery_info_t bat_info;
    if (battery_get_info(&bat_info) == ESP_OK) {
        out->temperature_c = bat_info.temperature / 100.0f;
    } else {
        out->temperature_c = 0.0f;
    }

    return ESP_OK;
}
