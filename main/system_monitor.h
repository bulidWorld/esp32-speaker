/**
 * @file system_monitor.h
 * @brief 系统监控 - CPU 占用率、内存状态
 */

#ifndef SYSTEM_MONITOR_H
#define SYSTEM_MONITOR_H

#include <stdint.h>
#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief 系统快照数据
 */
typedef struct {
    uint32_t free_heap;         ///< 当前空闲堆 (bytes)
    uint32_t min_free_heap;     ///< 启动以来最小空闲堆 (bytes)
    uint32_t total_heap;        ///< 总堆大小 (bytes)
    int cpu_usage_percent;      ///< CPU 占用率 0-100 (-1 表示不可用)
    float temperature_c;        ///< 温度 (Celsius)
} system_snapshot_t;

/**
 * @brief 初始化系统监控
 * @return ESP_OK 成功
 */
esp_err_t system_monitor_init(void);

/**
 * @brief 获取系统快照
 * @param out 输出快照结构体
 * @return ESP_OK 成功
 */
esp_err_t system_monitor_snapshot(system_snapshot_t *out);

/**
 * @brief 获取 CPU 占用率
 * @return CPU 占用率 0-100，-1 表示不可用
 */
int system_monitor_get_cpu_usage(void);

/**
 * @brief 获取空闲堆大小
 * @return 空闲堆字节数
 */
uint32_t system_monitor_get_free_heap(void);

/**
 * @brief 获取最小空闲堆
 * @return 最小空闲堆字节数
 */
uint32_t system_monitor_get_min_free_heap(void);

#ifdef __cplusplus
}
#endif

#endif // SYSTEM_MONITOR_H
