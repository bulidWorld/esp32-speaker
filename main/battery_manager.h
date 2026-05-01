#ifndef BATTERY_MANAGER_H
#define BATTERY_MANAGER_H

#include "esp_err.h"
#include "driver/i2c_master.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief 电池充电状态枚举
 */
typedef enum {
    BATTERY_CHG_TRI_STATE = 0,      ///< 预充电检测
    BATTERY_CHG_PRE_STATE = 1,      ///< 预充电
    BATTERY_CHG_CC_STATE = 2,       ///< 恒流充电
    BATTERY_CHG_CV_STATE = 3,       ///< 恒压充电
    BATTERY_CHG_DONE_STATE = 4,     ///< 充电完成
    BATTERY_CHG_STOP_STATE = 5,     ///< 停止充电
} battery_charge_status_t;

/**
 * @brief 电池信息结构体
 */
typedef struct {
    int32_t battery_voltage;        ///< 电池电压 (mV)
    int32_t battery_percentage;     ///< 电池百分比 (0-100)
    int32_t vbus_voltage;           ///< VBUS 电压 (mV)
    int32_t system_voltage;         ///< 系统电压 (mV)
    int32_t temperature;            ///< 温度 (摄氏度 * 100)
    bool is_charging;               ///< 是否正在充电
    bool is_discharging;            ///< 是否正在放电
    bool is_standby;                ///< 是否待机
    bool is_vbus_in;                ///< VBUS 是否插入
    bool is_battery_connected;      ///< 电池是否连接
    battery_charge_status_t charge_status;  ///< 充电状态
    int64_t last_update_time;       ///< 最后更新时间 (ms)
} battery_info_t;

/**
 * @brief 初始化电池管理器
 * @return ESP_OK 成功，其他失败
 */
esp_err_t battery_manager_init(void);

/**
 * @brief 获取电池信息
 * @param info 电池信息结构体指针
 * @return ESP_OK 成功，其他失败
 */
esp_err_t battery_get_info(battery_info_t *info);

/**
 * @brief 打印电池信息到串口
 */
void battery_print_info(void);

/**
 * @brief 从 NVS 加载保存的电池信息
 * @param info 电池信息结构体指针
 * @return ESP_OK 成功，其他失败
 */
esp_err_t battery_load_from_nvs(battery_info_t *info);

/**
 * @brief 保存电池信息到 NVS
 * @param info 电池信息结构体指针
 * @return ESP_OK 成功，其他失败
 */
esp_err_t battery_save_to_nvs(const battery_info_t *info);

/**
 * @brief 设置共享 I2C 总线句柄（由 BSP 提供）
 * 在调用 battery_manager_init() 之前调用
 * @param bus_handle I2C master bus handle
 * @return ESP_OK 成功，其他失败
 */
esp_err_t battery_manager_set_i2c_bus_handle(i2c_master_bus_handle_t bus_handle);

#ifdef __cplusplus
}
#endif

#endif // BATTERY_MANAGER_H
