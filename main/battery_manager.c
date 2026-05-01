/**
 * @file battery_manager.c
 * @brief 电池管理模块 - 读取 AXP2101 电池状态并保存到 NVS
 */

#include <stdio.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "esp_err.h"
#include "esp_timer.h"
#include "nvs_flash.h"
#include "nvs.h"
#include "driver/i2c_master.h"
#include "sdkconfig.h"

#include "battery_manager.h"

#include "driver/i2c_master.h"

static const char *TAG = "BatteryMgr";

// PMU I2C 配置
#define PMU_I2C_PORT (I2C_NUM_0)
#define PMU_I2C_SCL_GPIO CONFIG_PMU_I2C_SCL
#define PMU_I2C_SDA_GPIO CONFIG_PMU_I2C_SDA
#define PMU_I2C_FREQ_HZ CONFIG_I2C_MASTER_FREQUENCY
#define PMU_I2C_TIMEOUT_MS 1000
#define AXP2101_ADDR 0x34

// NVS 命名空间和键名
#define NVS_NAMESPACE "ChargeInfo"
#define NVS_KEY_BATTERY_VOLTAGE "bat_vol"
#define NVS_KEY_BATTERY_PERCENT "bat_pct"
#define NVS_KEY_VBUS_VOLTAGE "vbus_vol"
#define NVS_KEY_SYSTEM_VOLTAGE "sys_vol"
#define NVS_KEY_TEMPERATURE "temp"
#define NVS_KEY_CHARGE_STATUS "chg_sta"
#define NVS_KEY_FLAGS "flags"
#define NVS_KEY_LAST_UPDATE "last_upd"

// 标志位定义
#define FLAG_IS_CHARGING         (1 << 0)
#define FLAG_IS_DISCHARGING      (1 << 1)
#define FLAG_IS_STANDBY          (1 << 2)
#define FLAG_IS_VBUS_IN          (1 << 3)
#define FLAG_IS_BATTERY_CONNECTED (1 << 4)

static i2c_master_bus_handle_t i2c_bus_handle = NULL;
static i2c_master_dev_handle_t pmu_dev_handle = NULL;
static bool s_pmu_initialized = false;
static battery_info_t s_last_info = {0};
static i2c_master_bus_handle_t s_shared_i2c_bus = NULL;

esp_err_t battery_manager_set_i2c_bus_handle(i2c_master_bus_handle_t bus_handle)
{
    s_shared_i2c_bus = bus_handle;
    return ESP_OK;
}

/**
 * @brief I2C 初始化
 */
static esp_err_t i2c_init(void)
{
    if (i2c_bus_handle != NULL) {
        return ESP_OK;
    }

    // If a shared handle was provided (from BSP), use it directly
    if (s_shared_i2c_bus != NULL) {
        i2c_bus_handle = s_shared_i2c_bus;
        ESP_LOGI(TAG, "Using shared I2C bus handle from BSP");

        // Still need to add PMU device to the bus
        i2c_device_config_t dev_config = {
            .dev_addr_length = I2C_ADDR_BIT_LEN_7,
            .device_address = AXP2101_ADDR,
            .scl_speed_hz = PMU_I2C_FREQ_HZ,
            .scl_wait_us = 0,
        };

        esp_err_t ret = i2c_master_bus_add_device(i2c_bus_handle, &dev_config, &pmu_dev_handle);
        if (ret != ESP_OK) {
            ESP_LOGE(TAG, "Failed to add PMU device to shared bus: %s", esp_err_to_name(ret));
            return ret;
        }
        return ESP_OK;
    }

    // Fall back to self-initialization (standalone mode)

    i2c_master_bus_config_t bus_config = {
        .i2c_port = PMU_I2C_PORT,
        .sda_io_num = PMU_I2C_SDA_GPIO,
        .scl_io_num = PMU_I2C_SCL_GPIO,
        .clk_source = I2C_CLK_SRC_DEFAULT,
        .glitch_ignore_cnt = 7,
        .flags.enable_internal_pullup = 1,
    };

    esp_err_t ret = i2c_new_master_bus(&bus_config, &i2c_bus_handle);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Failed to create I2C bus: %s", esp_err_to_name(ret));
        return ret;
    }

    i2c_device_config_t dev_config = {
        .dev_addr_length = I2C_ADDR_BIT_LEN_7,
        .device_address = AXP2101_ADDR,
        .scl_speed_hz = PMU_I2C_FREQ_HZ,
        .scl_wait_us = 0,
    };

    ret = i2c_master_bus_add_device(i2c_bus_handle, &dev_config, &pmu_dev_handle);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Failed to add PMU device: %s", esp_err_to_name(ret));
        i2c_del_master_bus(i2c_bus_handle);
        i2c_bus_handle = NULL;
        return ret;
    }

    ESP_LOGI(TAG, "I2C initialized successfully");
    return ESP_OK;
}

/**
 * @brief PMU 寄存器读取
 */
static esp_err_t pmu_read_reg(uint8_t reg, uint8_t *data, size_t len)
{
    if (!s_pmu_initialized || pmu_dev_handle == NULL) {
        return ESP_ERR_INVALID_STATE;
    }
    return i2c_master_transmit_receive(pmu_dev_handle, &reg, 1, data, len, PMU_I2C_TIMEOUT_MS);
}

/**
 * @brief PMU 寄存器写入
 */
static esp_err_t pmu_write_reg(uint8_t reg, const uint8_t *data, size_t len)
{
    if (!s_pmu_initialized || pmu_dev_handle == NULL) {
        return ESP_ERR_INVALID_STATE;
    }

    uint8_t *buffer = (uint8_t *)malloc(len + 1);
    if (!buffer) {
        return ESP_ERR_NO_MEM;
    }

    buffer[0] = reg;
    memcpy(&buffer[1], data, len);

    esp_err_t ret = i2c_master_transmit(pmu_dev_handle, buffer, len + 1, PMU_I2C_TIMEOUT_MS);
    free(buffer);
    return ret;
}

/**
 * @brief 读取芯片 ID
 */
static bool pmu_check_id(void)
{
    uint8_t id = 0;
    esp_err_t ret = pmu_read_reg(0x03, &id, 1);
    if (ret != ESP_OK) {
        return false;
    }
    // AXP2101 芯片 ID 为 0x4A
    ESP_LOGI(TAG, "PMU Chip ID: 0x%02X (expected 0x4A for AXP2101)", id);
    return (id == 0x4A);
}

/**
 * @brief 初始化 PMU
 */
static esp_err_t pmu_init(void)
{
    if (s_pmu_initialized) {
        return ESP_OK;
    }

    ESP_LOGI(TAG, "Initializing PMU...");

    // 使能电池电压测量
    uint8_t val = 0x03;  // 使能电池电压和系统电压测量
    esp_err_t ret = pmu_write_reg(0x30, &val, 1);
    if (ret != ESP_OK) {
        ESP_LOGW(TAG, "Failed to enable battery measurement");
    }

    // 配置 ADC
    val = 0x03;  // 使能电池电压和温度的 ADC
    ret = pmu_write_reg(0x31, &val, 1);
    if (ret != ESP_OK) {
        ESP_LOGW(TAG, "Failed to configure ADC");
    }

    // 设置充电电流为 100mA
    val = 0x02;
    ret = pmu_write_reg(0x61, &val, 1);
    if (ret != ESP_OK) {
        ESP_LOGW(TAG, "Failed to set charge current");
    }

    // 设置充电目标电压为 4.2V
    val = 0x08;
    ret = pmu_write_reg(0x60, &val, 1);
    if (ret != ESP_OK) {
        ESP_LOGW(TAG, "Failed to set charge voltage");
    }

    // 清除所有中断
    val = 0xFF;
    pmu_write_reg(0x01, &val, 1);
    pmu_write_reg(0x02, &val, 1);

    s_pmu_initialized = true;
    ESP_LOGI(TAG, "PMU initialized successfully");
    return ESP_OK;
}

/**
 * @brief 读取电池电压 (mV)
 */
static int32_t read_battery_voltage(void)
{
    uint8_t data[2] = {0};
    if (pmu_read_reg(0x40, data, 2) != ESP_OK) {
        return -1;
    }
    // 1.1mV per LSB
    uint16_t voltage = ((data[0] & 0xF0) << 4) | data[1];
    return (int32_t)(voltage * 1.1f);
}

/**
 * @brief 读取 VBUS 电压 (mV)
 */
static int32_t read_vbus_voltage(void)
{
    uint8_t data[2] = {0};
    if (pmu_read_reg(0x50, data, 2) != ESP_OK) {
        return -1;
    }
    // 1.1mV per LSB
    uint16_t voltage = ((data[0] & 0xF0) << 4) | data[1];
    return (int32_t)(voltage * 1.1f);
}

/**
 * @brief 读取系统电压 (mV)
 */
static int32_t read_system_voltage(void)
{
    uint8_t data[2] = {0};
    if (pmu_read_reg(0x52, data, 2) != ESP_OK) {
        return -1;
    }
    // 1.1mV per LSB
    uint16_t voltage = ((data[0] & 0xF0) << 4) | data[1];
    return (int32_t)(voltage * 1.1f);
}

/**
 * @brief 读取电池百分比
 */
static int32_t read_battery_percent(void)
{
    uint8_t data = 0;
    if (pmu_read_reg(0xA4, &data, 1) != ESP_OK) {
        return -1;
    }
    // 确保在 0-100 范围内
    if (data > 100) {
        data = 100;
    }
    return (int32_t)data;
}

/**
 * @brief 读取充电状态
 */
static battery_charge_status_t read_charge_status(void)
{
    uint8_t data = 0;
    if (pmu_read_reg(0x01, &data, 1) != ESP_OK) {
        return BATTERY_CHG_STOP_STATE;
    }

    // 检查电池充电状态位 (bit 0-2)
    uint8_t status = data & 0x07;
    switch (status) {
        case 0: return BATTERY_CHG_TRI_STATE;
        case 1: return BATTERY_CHG_PRE_STATE;
        case 2: return BATTERY_CHG_CC_STATE;
        case 3: return BATTERY_CHG_CV_STATE;
        case 4: return BATTERY_CHG_DONE_STATE;
        default: return BATTERY_CHG_STOP_STATE;
    }
}

/**
 * @brief 读取 PMU 状态寄存器
 */
static esp_err_t read_status_regs(uint8_t *status0, uint8_t *status1)
{
    uint8_t data[2] = {0};
    esp_err_t ret = pmu_read_reg(0x00, data, 2);
    if (ret == ESP_OK) {
        *status0 = data[0];
        *status1 = data[1];
    }
    return ret;
}

/**
 * @brief 初始化 NVS
 */
static esp_err_t nvs_init(void)
{
    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_LOGW(TAG, "NVS partition was truncated, erasing...");
        ESP_ERROR_CHECK(nvs_flash_erase());
        ret = nvs_flash_init();
    }
    return ret;
}

esp_err_t battery_manager_init(void)
{
    ESP_LOGI(TAG, "Starting Battery Manager initialization...");

    // 初始化 NVS
    esp_err_t ret = nvs_init();
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Failed to initialize NVS: %s", esp_err_to_name(ret));
        return ret;
    }
    ESP_LOGI(TAG, "NVS initialized successfully");

    // 初始化 I2C
    ret = i2c_init();
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Failed to initialize I2C");
        return ret;
    }

    // 检查 PMU ID
    if (!pmu_check_id()) {
        ESP_LOGW(TAG, "PMU ID check failed, continuing anyway...");
    }

    // 初始化 PMU
    ret = pmu_init();
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Failed to initialize PMU");
        return ret;
    }

    ESP_LOGI(TAG, "Battery Manager initialized successfully");
    return ESP_OK;
}

esp_err_t battery_get_info(battery_info_t *info)
{
    if (!info) {
        return ESP_ERR_INVALID_ARG;
    }

    if (!s_pmu_initialized) {
        return ESP_ERR_INVALID_STATE;
    }

    memset(info, 0, sizeof(battery_info_t));

    // 读取状态寄存器
    uint8_t status0 = 0, status1 = 0;
    read_status_regs(&status0, &status1);

    // 解析状态位
    info->is_charging = (status0 & 0x07) != 0 && (status0 & 0x07) != 5;
    info->is_discharging = !(info->is_charging);
    info->is_vbus_in = (status0 & 0x20) != 0;  // bit 5: VBUS presence
    info->is_battery_connected = (status1 & 0x02) != 0;  // bit 1: battery insert

    // 待机状态：既不充电也不放电
    info->is_standby = !info->is_charging && !info->is_discharging;

    // 读取各项数据
    info->battery_voltage = read_battery_voltage();
    info->battery_percentage = read_battery_percent();
    info->vbus_voltage = read_vbus_voltage();
    info->system_voltage = read_system_voltage();
    info->charge_status = read_charge_status();

    // 温度读取 (简化处理，返回 2500 表示 25.00°C)
    info->temperature = 2500;

    info->last_update_time = (int64_t)esp_timer_get_time() / 1000;  // ms

    // 保存到全局变量
    memcpy(&s_last_info, info, sizeof(battery_info_t));

    return ESP_OK;
}

esp_err_t battery_load_from_nvs(battery_info_t *info)
{
    if (!info) {
        return ESP_ERR_INVALID_ARG;
    }

    nvs_handle_t nvs_handle;
    esp_err_t ret = nvs_open(NVS_NAMESPACE, NVS_READONLY, &nvs_handle);
    if (ret != ESP_OK) {
        ESP_LOGD(TAG, "No saved data in NVS");
        return ret;
    }

    info->battery_voltage = 0;
    nvs_get_i32(nvs_handle, NVS_KEY_BATTERY_VOLTAGE, &info->battery_voltage);

    info->battery_percentage = 0;
    nvs_get_i32(nvs_handle, NVS_KEY_BATTERY_PERCENT, &info->battery_percentage);

    info->vbus_voltage = 0;
    nvs_get_i32(nvs_handle, NVS_KEY_VBUS_VOLTAGE, &info->vbus_voltage);

    info->system_voltage = 0;
    nvs_get_i32(nvs_handle, NVS_KEY_SYSTEM_VOLTAGE, &info->system_voltage);

    info->temperature = 0;
    nvs_get_i32(nvs_handle, NVS_KEY_TEMPERATURE, &info->temperature);

    uint32_t charge_status = 0;
    nvs_get_i32(nvs_handle, NVS_KEY_CHARGE_STATUS, (int32_t*)&charge_status);
    info->charge_status = (battery_charge_status_t)charge_status;

    uint32_t flags = 0;
    nvs_get_u32(nvs_handle, NVS_KEY_FLAGS, &flags);
    info->is_charging = (flags & FLAG_IS_CHARGING) != 0;
    info->is_discharging = (flags & FLAG_IS_DISCHARGING) != 0;
    info->is_standby = (flags & FLAG_IS_STANDBY) != 0;
    info->is_vbus_in = (flags & FLAG_IS_VBUS_IN) != 0;
    info->is_battery_connected = (flags & FLAG_IS_BATTERY_CONNECTED) != 0;

    info->last_update_time = 0;
    nvs_get_i64(nvs_handle, NVS_KEY_LAST_UPDATE, &info->last_update_time);

    nvs_close(nvs_handle);

    ESP_LOGD(TAG, "Loaded battery info from NVS: %dmV, %d%%",
             info->battery_voltage, info->battery_percentage);

    return ESP_OK;
}

esp_err_t battery_save_to_nvs(const battery_info_t *info)
{
    if (!info) {
        return ESP_ERR_INVALID_ARG;
    }

    nvs_handle_t nvs_handle;
    esp_err_t ret = nvs_open(NVS_NAMESPACE, NVS_READWRITE, &nvs_handle);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Failed to open NVS: %s", esp_err_to_name(ret));
        return ret;
    }

    nvs_set_i32(nvs_handle, NVS_KEY_BATTERY_VOLTAGE, info->battery_voltage);
    nvs_set_i32(nvs_handle, NVS_KEY_BATTERY_PERCENT, info->battery_percentage);
    nvs_set_i32(nvs_handle, NVS_KEY_VBUS_VOLTAGE, info->vbus_voltage);
    nvs_set_i32(nvs_handle, NVS_KEY_SYSTEM_VOLTAGE, info->system_voltage);
    nvs_set_i32(nvs_handle, NVS_KEY_TEMPERATURE, info->temperature);
    nvs_set_i32(nvs_handle, NVS_KEY_CHARGE_STATUS, (int32_t)info->charge_status);

    uint32_t flags = 0;
    if (info->is_charging) flags |= FLAG_IS_CHARGING;
    if (info->is_discharging) flags |= FLAG_IS_DISCHARGING;
    if (info->is_standby) flags |= FLAG_IS_STANDBY;
    if (info->is_vbus_in) flags |= FLAG_IS_VBUS_IN;
    if (info->is_battery_connected) flags |= FLAG_IS_BATTERY_CONNECTED;
    nvs_set_u32(nvs_handle, NVS_KEY_FLAGS, flags);

    nvs_set_i64(nvs_handle, NVS_KEY_LAST_UPDATE, info->last_update_time);

    ret = nvs_commit(nvs_handle);
    nvs_close(nvs_handle);

    if (ret == ESP_OK) {
        ESP_LOGD(TAG, "Saved battery info to NVS: %dmV, %d%%",
                 info->battery_voltage, info->battery_percentage);
    }

    return ret;
}

void battery_print_info(void)
{
    battery_info_t info = {0};
    esp_err_t ret = battery_get_info(&info);

    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Failed to get battery info: %s", esp_err_to_name(ret));
        return;
    }

    // 保存到 NVS
    battery_save_to_nvs(&info);

    // 打印信息
    ESP_LOGI(TAG, "========== Battery Status ==========");
    ESP_LOGI(TAG, "Battery Voltage: %d mV", info.battery_voltage);
    ESP_LOGI(TAG, "Battery Level: %d %%", info.battery_percentage);
    ESP_LOGI(TAG, "VBUS Voltage: %d mV", info.vbus_voltage);
    ESP_LOGI(TAG, "System Voltage: %d mV", info.system_voltage);
    ESP_LOGI(TAG, "Temperature: %.2f C", info.temperature / 100.0f);

    const char *status_str = "Unknown";
    switch (info.charge_status) {
        case BATTERY_CHG_TRI_STATE: status_str = "Pre-charge Detect"; break;
        case BATTERY_CHG_PRE_STATE: status_str = "Pre-charging"; break;
        case BATTERY_CHG_CC_STATE: status_str = "Constant Current"; break;
        case BATTERY_CHG_CV_STATE: status_str = "Constant Voltage"; break;
        case BATTERY_CHG_DONE_STATE: status_str = "Charge Done"; break;
        case BATTERY_CHG_STOP_STATE: status_str = "Not Charging"; break;
    }
    ESP_LOGI(TAG, "Charge Status: %s", status_str);

    ESP_LOGI(TAG, "Charging: %s", info.is_charging ? "YES" : "NO");
    ESP_LOGI(TAG, "Discharging: %s", info.is_discharging ? "YES" : "NO");
    ESP_LOGI(TAG, "VBUS Present: %s", info.is_vbus_in ? "YES" : "NO");
    ESP_LOGI(TAG, "Battery Connected: %s", info.is_battery_connected ? "YES" : "NO");
    ESP_LOGI(TAG, "====================================");
}
