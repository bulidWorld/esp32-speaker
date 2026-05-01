# ESP-Brookesia 软件需求规格说明书

**文档版本**: V1.0  
**编制日期**: 2026-04-15  
**项目状态**: 在开发  
**保密级别**: 内部公开

---

## 文档修订记录

| 版本 | 日期 | 作者 | 修订说明 |
|------|------|------|----------|
| V1.0 | 2026-04-15 | 需求设计组 | 初始版本 |

---

## 目录

1. [引言](#1-引言)
2. [总体描述](#2-总体描述)
3. [系统架构需求](#3-系统架构需求)
4. [核心服务层需求](#4-核心服务层需求)
5. [GUI界面需求](#5-gui界面需求)
6. [应用管理需求](#6-应用管理需求)
7. [内置应用需求](#7-内置应用需求)
8. [AI框架需求](#8-ai框架需求)
9. [音频处理需求](#9-音频处理需求)
10. [表情动画需求](#10-表情动画需求)
11. [硬件模块需求](#11-硬件模块需求)
12. [非功能需求](#12-非功能需求)
13. [测试需求](#13-测试需求)
14. [附录](#14-附录)

---

## 1. 引言

### 1.1 目的

本文档详细描述 ESP-Brookesia 项目的功能需求和技术规范，作为开发团队的设计依据和测试团队的验证基准。

### 1.2 范围

ESP-Brookesia 是一个面向 AIoT 设备的人机交互 (HMI) 开发框架，基于 C/C++ 开发，原生支持 ESP-IDF 开发体系，提供丰富的功能组件支持 AI 应用场景的开发。

**目标设备类型**:
- 智能音箱 (Speaker)
- 智能手表/手环 (Phone/Watch)
- 机器人 (Robot)
- 其他 IoT 显示设备

### 1.3 定义与缩略语

| 术语 | 英文全称 | 定义 |
|------|----------|------|
| HMI | Human Machine Interface | 人机交互界面 |
| HAL | Hardware Abstraction Layer | 硬件抽象层 |
| LLM | Large Language Model | 大语言模型 |
| Agent | AI Agent | AI 对话代理模块 |
| AFE | Audio Front-end | 音频前端处理 |
| AEC | Acoustic Echo Cancellation | 回声消除 |
| WWE | Wake Word Engine | 唤醒词引擎 |
| MCP | Model Context Protocol | 模型上下文协议 |
| NVS | Non-Volatile Storage | 非易失性存储 |
| SNTP | Simple Network Time Protocol | 简单网络时间协议 |
| LVGL | Light and Versatile Graphics Library | 轻量级图形库 |
| NCM | Network Control Model | USB 网络控制模型 |
| AMOLED | Active-Matrix Organic Light-Emitting Diode | 主动矩阵有机发光二极管 |
| BSP | Board Support Package | 板级支持包 |
| GMF | Espressif Multimedia Framework | 乐鑫多媒体框架 |

### 1.4 参考资料

- [ESP-IDF 官方文档](https://docs.espressif.com/projects/esp-idf/)
- [LVGL 图形库文档](https://docs.lvgl.io/)
- [Squareline Studio 用户手册](https://squareline.io/)
- [BQ27220 电池电量计数据手册](https://www.ti.com/product/BQ27220)
- [Coze API 文档](https://www.coze.cn/docs/developer_guides/overview)
- [OpenAI API 文档](https://platform.openai.com/docs)

---

## 2. 总体描述

### 2.1 产品背景

ESP-Brookesia 旨在简化物联网设备的 UI 设计和应用程序开发流程，提供类似智能手机的系统界面体验，支持 AI 语音助手等智能交互功能。

**名称来源**: "Brookesia" 是一种变色龙属的物种，擅长伪装和适应环境，象征该框架的灵活性和可扩展性。

### 2.2 产品功能概览

```
┌─────────────────────────────────────────────────────────┐
│                  Application Layer                      │
│  ┌──────────────┐  ┌──────────────┐  ┌──────────────┐  │
│  │   AI Agent   │  │  System Apps │  │  User Apps   │  │
│  │  (Coze/OpenAI)│  │ (Settings/Timer)│  │ (Custom)   │  │
│  └──────────────┘  └──────────────┘  └──────────────┘  │
├─────────────────────────────────────────────────────────┤
│                  Middle Layer                           │
│  ┌──────────────┐  ┌──────────────┐  ┌──────────────┐  │
│  │ AI Framework │  │ GUI Engine   │  │  Services    │  │
│  │  - HMI       │  │  - LVGL      │  │  - WiFi      │  │
│  │  - Agent Mgr │  │  - Squareline│  │  - Audio     │  │
│  │  - MCP       │  │  - Assets    │  │  - NVS       │  │
│  └──────────────┘  └──────────────┘  │  - SNTP      │  │
│                                      └──────────────┘  │
├─────────────────────────────────────────────────────────┤
│                    HAL Layer                            │
│  ┌──────┐ ┌──────┐ ┌──────┐ ┌──────┐ ┌──────┐ ┌──────┐│
│  │Display│ │Audio │ │Touch │ │Power │ │WiFi  │ │USB   ││
│  └──────┘ └──────┘ └──────┘ └──────┘ └──────┘ └──────┘│
├─────────────────────────────────────────────────────────┤
│                  ESP-IDF Framework                      │
└─────────────────────────────────────────────────────────┘
```

### 2.3 用户特征

| 用户类型 | 描述 | 使用场景 |
|----------|------|----------|
| 终端用户 | 使用智能音箱、智能手表等产品的普通消费者 | 日常交互、语音控制、应用使用 |
| 应用开发者 | 使用框架开发 HMI 应用的嵌入式工程师 | 应用开发、UI 设计、功能集成 |
| UI 设计师 | 使用 Squareline Studio 设计界面的设计师 | 界面设计、动画制作、资源导出 |
| 系统集成商 | 将框架集成到产品中的厂商 | 产品定制、硬件适配、批量生产 |

### 2.4 运行环境

#### 2.4.1 硬件要求

| 项目 | 最低要求 | 推荐配置 |
|------|----------|----------|
| 目标芯片 | ESP32-S3 | ESP32-P4 |
| Flash 大小 | 16MB | 32MB |
| PSRAM | 8MB | 16MB |
| 显示屏 | 240x240 AMOLED | 720x720 AMOLED |
| 音频编解码 | I2S 接口 | I2S + PDM 麦克风阵列 |
| 触摸 | 电容触摸 | 触摸屏 + 电容按键 |

#### 2.4.2 软件要求

| 项目 | 要求 |
|------|------|
| 开发框架 | ESP-IDF v5.0+ |
| 图形库 | LVGL v8.3+ |
| 开发工具 | Squareline Studio (可选) |
| 编译器 | xtensa-esp32-elf-gcc / riscv32-esp-elf-gcc |
| 操作系统 | FreeRTOS (ESP-IDF 内置) |

#### 2.4.3 支持的开发板

| 开发板 | 芯片 | 屏幕 | 状态 |
|--------|------|------|------|
| ESP32-S3-Touch-AMOLED-2.16 | ESP32-S3 | 2.16" AMOLED | 已支持 |
| ESP32-S3-Box-3 | ESP32-S3 | LCD | 已支持 |
| ESP32-P4-Function-EV | ESP32-P4 | LCD | 已支持 |
| M5Stack Core S3 | ESP32-S3 | LCD | 已支持 |
| Phone S3 LCD EV | ESP32-S3 | LCD | 已支持 |

### 2.5 假设与依赖

| 假设/依赖 | 说明 |
|-----------|------|
| ESP-IDF 版本兼容性 | 依赖 ESP-IDF v5.0+ 的 API 稳定性 |
| 第三方组件 | 依赖乐鑫官方组件 (led_strip, gmf_ai_audio 等) |
| 网络服务 | AI 功能依赖外部 API 服务 (Coze/OpenAI) |
| 电源管理 | 电池供电设备需要 BQ27220 或兼容芯片 |

---

## 3. 系统架构需求

### 3.1 分层架构

#### 3.1.1 HAL 层 (Hardware Abstraction Layer)

**职责**: 提供硬件访问的统一接口，屏蔽硬件差异。

**组件列表**:

| 组件 ID | 组件名称 | 描述 |
|---------|----------|------|
| HAL-DISP | Display Driver | 显示屏驱动 (AMOLED/LCD) |
| HAL-TOUCH | Touch Driver | 触摸屏/按键驱动 |
| HAL-AUDIO | Audio Codec | 音频编解码器驱动 |
| HAL-PWR | Power Management | 电源管理 (电池/充电) |
| HAL-WIFI | WiFi Driver | WiFi 射频驱动 |
| HAL-USB | USB Driver | USB 设备/主机驱动 |
| HAL-STORAGE | Storage Driver | Flash/NVS 存储驱动 |
| HAL-IMU | IMU Driver | 惯性测量单元驱动 |
| HAL-LED | LED Driver | 指示灯驱动 |

**接口规范**:
```c
// 初始化接口
esp_err_t hal_<module>_init(const hal_<module>_config_t *config);

// 反初始化接口
esp_err_t hal_<module>_deinit(void);

// 控制接口
esp_err_t hal_<module>_control(uint32_t cmd, void *arg);

// 数据读写接口
esp_err_t hal_<module>_read(void *buffer, size_t size);
esp_err_t hal_<module>_write(const void *buffer, size_t size);
```

---

#### 3.1.2 服务层 (Service Layer)

**职责**: 提供系统级服务，管理硬件资源和系统功能。

**服务列表**:

| 服务 ID | 服务名称 | 描述 | 依赖 |
|---------|----------|------|------|
| SVC-MGR | Service Manager | 服务注册与管理 | 无 |
| SVC-NVS | NVS Service | 非易失性存储服务 | HAL-STORAGE |
| SVC-WIFI | WiFi Service | WiFi 连接管理 | HAL-WIFI |
| SVC-AUDIO | Audio Service | 音频播放/录制 | HAL-AUDIO |
| SVC-SNTP | SNTP Service | 网络时间同步 | SVC-WIFI |
| SVC-HELPER | Service Helper | 服务辅助工具 | SVC-MGR |

**服务生命周期**:
```
注册 → 初始化 → 启动 → 运行 → 停止 → 反初始化 → 注销
```

**服务接口规范**:
```cpp
class BaseService {
public:
    virtual const char* get_name() = 0;
    virtual esp_err_t init() = 0;
    virtual esp_err_t start() = 0;
    virtual esp_err_t stop() = 0;
    virtual esp_err_t deinit() = 0;
    virtual service_state_t get_state() = 0;
};
```

---

#### 3.1.3 应用层 (Application Layer)

**职责**: 提供用户可见的功能应用。

**应用分类**:

| 分类 | 应用 | 描述 |
|------|------|------|
| 系统应用 | Settings | 系统设置 |
| 系统应用 | AI Profile | AI 助手配置 |
| 系统应用 | Timer | 时钟/计时器 |
| 系统应用 | Calculator | 计算器 |
| 系统应用 | POS Demo | POS 终端演示 |
| 系统应用 | 2048 Game | 2048 游戏 |
| 系统应用 | Squareline Demo | LVGL 演示 |
| 系统应用 | USBD NCM | USB 网络共享 |
| 用户应用 | Custom App | 用户自定义应用 |

---

### 3.2 核心组件

#### 3.2.1 brookesia_core

**位置**: `core/brookesia_core`

**功能**: 系统核心框架，提供 GUI 引擎、应用管理、系统 UI 等核心功能。

**目录结构**:
```
brookesia_core/
cd
**API 接口**:
```c
// 系统初始化
esp_err_t esp_brookesia_init(void);
esp_err_t esp_brookesia_deinit(void);

// 系统状态
bool esp_brookesia_is_initialized(void);
esp_err_t esp_brookesia_get_version(char *version, size_t len);

// 事件处理
esp_err_t esp_brookesia_register_event_callback(esp_brookesia_event_cb_t cb);
```

---

#### 3.2.2 brookesia_service_manager

**位置**: `service/brookesia_service_manager`

**功能**: 服务注册、发现、依赖管理、RPC 通信。

**核心特性**:
- 服务自动注册 (使用宏)
- 服务依赖解析
- 服务生命周期管理
- 跨服务 RPC 通信
- 事件发布/订阅

**使用示例**:
```cpp
// 定义服务
class MyService : public BaseService {
public:
    MY_SERVICE_DEFINE("my_service");  // 服务注册宏
    
    esp_err_t init() override {
        // 初始化逻辑
        return ESP_OK;
    }
};

// 注册服务依赖
MY_SERVICE_DEPEND_ON("wifi_service");
MY_SERVICE_DEPEND_ON("nvs_service");

// 调用其他服务
auto wifi = MY_SERVICE_GET("wifi_service", WiFiService);
wifi->connect(ssid, password);
```

---

#### 3.2.3 brookesia_expression_emote

**位置**: `expression/brookesia_expression_emote`

**功能**: 表情动画播放引擎。

**支持的表情类型**:
| 表情 | 文件名 | 分辨率 | 帧数 |
|------|--------|--------|------|
| Happy | emotion_happy | 284x126 | 多帧 |
| Sad | emotion_sad | 284x126 | 多帧 |
| Angry | emotion_angry | 284x126 | 多帧 |
| Confused | emotion_confused | 284x126 | 多帧 |
| Thinking | emotion_thinking | 284x126 | 多帧 |
| Sleep | emotion_sleep | 284x126 | 多帧 |
| Dizzy | emotion_dizzy | 284x126 | 多帧 |
| Blink | emotion_blink | 284x126 | 多帧 |

**API 接口**:
```cpp
// 播放表情
esp_err_t emote_play(emotion_type_t emotion, bool loop = false);

// 停止表情
esp_err_t emote_stop(void);

// 设置表情回调
void emote_register_callback(emote_event_cb_t cb);
```

---

### 3.3 产品形态

#### 3.3.1 Speaker (智能音箱)

**位置**: `products/speaker`

**目标硬件**: ESP32-S3-Touch-AMOLED-2.16

**特性**:
- 圆形屏幕 UI 适配 (360x360)
- 语音助手集成
- 音频播放/录制
- 电池管理
- 触摸按键

**目录结构**:
```
products/speaker/
├── main/                      # 主程序
│   ├── main.c                 # 入口
│   └── modules/               # 模块
│       ├── audio_sys.h        # 音频系统
│       ├── battery_monitor.h  # 电池监控
│       ├── touch_sensor.h     # 触摸传感器
│       ├── imu_gesture.h      # IMU 手势
│       └── led_indicator.h    # LED 指示
├── common_components/         # 通用组件
│   ├── esp32_s3_touch_amoled_2_16/
│   ├── bq27220/               # 电池电量计
│   └── espressif__gmf_ai_audio/
└── test_modules/              # 测试模块
```

---

#### 3.3.2 Phone (智能终端)

**位置**: `products/phone`

**支持的开发板**:
- phone_s3_lcd_ev_board
- phone_s3_box_3
- phone_p4_function_ev_board
- phone_m5stack_core_s3

**特性**:
- 方形屏幕 UI 适配
- 状态栏/导航栏/应用启动器
- 多应用管理
- 快捷设置面板

---

## 4. 核心服务层需求

### 4.1 Service Manager [SVC-MGR]

#### 4.1.1 功能描述

服务管理器是系统的核心组件，负责所有服务的注册、发现、依赖管理和生命周期控制。

#### 4.1.2 功能需求

| 需求 ID | 需求名称 | 优先级 | 描述 |
|---------|----------|--------|------|
| SM-001 | 服务注册 | P0 | 支持服务动态注册到系统 |
| SM-002 | 服务发现 | P0 | 支持通过名称获取服务实例 |
| SM-003 | 依赖管理 | P0 | 自动解析服务依赖关系 |
| SM-004 | 启动顺序 | P0 | 按依赖关系自动排序启动 |
| SM-005 | 生命周期管理 | P0 | 管理服务的完整生命周期 |
| SM-006 | RPC 通信 | P1 | 支持服务间远程过程调用 |
| SM-007 | 事件总线 | P1 | 支持事件发布/订阅模式 |
| SM-008 | 服务隔离 | P2 | 服务故障不影响其他服务 |

#### 4.1.3 接口定义

```cpp
namespace brookesia {
namespace service_manager {

// 服务基类
class BaseService {
public:
    virtual ~BaseService() = default;
    virtual const char* get_name() = 0;
    virtual esp_err_t init() = 0;
    virtual esp_err_t start() = 0;
    virtual esp_err_t stop() = 0;
    virtual esp_err_t deinit() = 0;
    virtual service_state_t get_state() = 0;
};

// 服务管理器
class ServiceManager {
public:
    static ServiceManager& get_instance();
    
    // 服务注册
    esp_err_t register_service(BaseService* service);
    esp_err_t unregister_service(const char* name);
    
    // 服务发现
    BaseService* get_service(const char* name);
    template<typename T>
    T* get_service(const char* name);
    
    // 生命周期管理
    esp_err_t start_service(const char* name);
    esp_err_t stop_service(const char* name);
    esp_err_t start_all_services();
    esp_err_t stop_all_services();
    
    // 状态查询
    service_state_t get_service_state(const char* name);
    std::vector<const char*> get_service_list();
};

}  // namespace service_manager
}  // namespace brookesia
```

#### 4.1.4 注册宏

```cpp
// 定义服务类
#define MY_SERVICE_DEFINE(name) \
    static const char* SERVICE_NAME = name; \
    const char* get_name() override { return SERVICE_NAME; }

// 声明服务依赖
#define MY_SERVICE_DEPEND_ON(dep_name) \
    static const char* DEPS[] = {dep_name};

// 获取服务实例
#define MY_SERVICE_GET(name, type) \
    static_cast<type*>(ServiceManager::get_instance().get_service(name))
```

#### 4.1.5 测试用例

| 测试 ID | 测试场景 | 预期结果 |
|---------|----------|----------|
| SM-TEST-001 | 注册单个服务 | 注册成功，可获取服务 |
| SM-TEST-002 | 注册多个服务 | 所有服务注册成功 |
| SM-TEST-003 | 服务依赖解析 | 依赖服务先启动 |
| SM-TEST-004 | 循环依赖检测 | 检测并报错 |
| SM-TEST-005 | 服务启动停止 | 生命周期正确 |
| SM-TEST-006 | RPC 调用 | 跨服务调用成功 |
| SM-TEST-007 | 事件发布订阅 | 事件正确触发 |
| SM-TEST-008 | 服务崩溃隔离 | 不影响其他服务 |

---

### 4.2 NVS Service [SVC-NVS]

#### 4.2.1 功能描述

提供非易失性存储的封装服务，支持键值对存储、命名空间管理、数据加密。

#### 4.2.2 功能需求

| 需求 ID | 需求名称 | 优先级 | 描述 |
|---------|----------|--------|------|
| NVS-001 | 键值存储 | P0 | 支持 int/string/blob 类型 |
| NVS-002 | 命名空间 | P0 | 支持数据按命名空间隔离 |
| NVS-003 | 数据加密 | P1 | 支持敏感数据加密存储 |
| NVS-004 | 批量操作 | P2 | 支持批量读写操作 |
| NVS-005 | 数据迁移 | P2 | 支持版本迁移 |

#### 4.2.3 接口定义

```cpp
namespace brookesia {
namespace service_nvs {

class NvsService : public BaseService {
public:
    MY_SERVICE_DEFINE("nvs_service");
    
    // 整数存储
    esp_err_t set_int(const char* ns, const char* key, int32_t value);
    esp_err_t get_int(const char* ns, const char* key, int32_t* value);
    
    // 字符串存储
    esp_err_t set_str(const char* ns, const char* key, const char* value);
    esp_err_t get_str(const char* ns, const char* key, char* value, size_t* len);
    
    // 二进制存储
    esp_err_t set_blob(const char* ns, const char* key, const void* value, size_t len);
    esp_err_t get_blob(const char* ns, const char* key, void* value, size_t* len);
    
    // 删除操作
    esp_err_t erase_key(const char* ns, const char* key);
    esp_err_t erase_namespace(const char* ns);
    
    // 提交操作
    esp_err_t commit(void);
};

}  // namespace service_nvs
}  // namespace brookesia
```

#### 4.2.4 测试用例

| 测试 ID | 测试场景 | 预期结果 |
|---------|----------|----------|
| NVS-TEST-001 | 存储整数 | 读取值与写入值一致 |
| NVS-TEST-002 | 存储字符串 | 字符串完整读取 |
| NVS-TEST-003 | 存储二进制 | 二进制数据完整 |
| NVS-TEST-004 | 命名空间隔离 | 不同命名空间数据独立 |
| NVS-TEST-005 | 断电保持 | 重启后数据保留 |
| NVS-TEST-006 | 删除键 | 删除后读取返回错误 |
| NVS-TEST-007 | 加密存储 | 加密数据不可读 |

---

### 4.3 WiFi Service [SVC-WIFI]

#### 4.3.1 功能描述

提供 WiFi 连接管理、状态监控、自动重连、扫描功能。

#### 4.3.2 功能需求

| 需求 ID | 需求名称 | 优先级 | 描述 |
|---------|----------|--------|------|
| WIFI-001 | 站点模式 | P0 | 支持 STA 模式连接 AP |
| WIFI-002 | AP 模式 | P1 | 支持 SoftAP 模式 |
| WIFI-003 | 网络扫描 | P0 | 扫描附近 WiFi 网络 |
| WIFI-004 | 自动重连 | P0 | 断线自动重连 |
| WIFI-005 | 状态监控 | P0 | 实时监控连接状态 |
| WIFI-006 | 事件通知 | P0 | 连接状态变化通知 |
| WIFI-007 | 配置存储 | P1 | 保存 WiFi 配置到 NVS |

#### 4.3.3 接口定义

```cpp
namespace brookesia {
namespace service_wifi {

enum class WifiState {
    DISCONNECTED,
    CONNECTING,
    CONNECTED,
    FAILED
};

struct WifiConfig {
    char ssid[32];
    char password[64];
    bool auto_reconnect;
    uint32_t reconnect_interval_ms;
};

struct ScanResult {
    char ssid[32];
    uint8_t bssid[6];
    int8_t rssi;
    uint8_t channel;
    wifi_auth_mode_t auth_mode;
};

class WiFiService : public BaseService {
public:
    MY_SERVICE_DEFINE("wifi_service");
    
    // 连接管理
    esp_err_t connect(const WifiConfig& config);
    esp_err_t disconnect(void);
    
    // 扫描功能
    esp_err_t scan(std::vector<ScanResult>& results, uint16_t max_count = 20);
    
    // 状态查询
    WifiState get_state(void);
    int8_t get_rssi(void);
    esp_err_t get_ip_info(tcpip_adapter_ip_info_t* ip_info);
    
    // AP 模式
    esp_err_t start_ap(const char* ssid, const char* password);
    esp_err_t stop_ap(void);
    uint8_t get_sta_count(void);
    
    // 事件回调
    void register_callback(wifi_event_cb_t cb);
};

}  // namespace service_wifi
}  // namespace brookesia
```

#### 4.3.4 事件类型

```cpp
enum WifiEventType {
    WIFI_EVENT_CONNECTED,      // 连接成功
    WIFI_EVENT_DISCONNECTED,   // 断开连接
    WIFI_EVENT_CONNECTING,     // 正在连接
    WIFI_EVENT_FAILED,         // 连接失败
    WIFI_EVENT_GOT_IP,         // 获取 IP
    WIFI_EVENT_SCAN_DONE,      // 扫描完成
    WIFI_EVENT_RSSI_CHANGE     // 信号强度变化
};
```

#### 4.3.5 测试用例

| 测试 ID | 测试场景 | 预期结果 |
|---------|----------|----------|
| WIFI-TEST-001 | 连接有效 AP | 连接成功，获取 IP |
| WIFI-TEST-002 | 连接无效 AP | 返回失败错误 |
| WIFI-TEST-003 | 密码错误 | 认证失败 |
| WIFI-TEST-004 | 自动重连 | 断线后自动重连 |
| WIFI-TEST-005 | 网络扫描 | 检测到附近 AP |
| WIFI-TEST-006 | AP 模式 | 其他设备可连接 |
| WIFI-TEST-007 | 状态监控 | 状态变化正确通知 |
| WIFI-TEST-008 | 配置保存 | 重启后自动连接 |

---

### 4.4 Audio Service [SVC-AUDIO]

#### 4.4.1 功能描述

提供音频播放、录制、音量控制、音频焦点管理服务。

#### 4.4.2 功能需求

| 需求 ID | 需求名称 | 优先级 | 描述 |
|---------|----------|--------|------|
| AUD-001 | 音频播放 | P0 | 支持本地文件播放 |
| AUD-002 | 音频录制 | P0 | 支持麦克风录音 |
| AUD-003 | 音量控制 | P0 | 支持音量调节 0-100 |
| AUD-004 | 播放控制 | P0 | 播放/暂停/停止 |
| AUD-005 | 音频焦点 | P1 | 多应用音频冲突处理 |
| AUD-006 | 格式支持 | P1 | 支持 WAV/MP3/AAC |
| AUD-007 | 流媒体 | P2 | 支持网络流媒体播放 |

#### 4.4.3 接口定义

```cpp
namespace brookesia {
namespace service_audio {

enum class AudioState {
    IDLE,
    PLAYING,
    PAUSED,
    STOPPED,
    RECORDING
};

struct AudioConfig {
    uint32_t sample_rate;
    uint8_t bits_per_sample;
    uint8_t channel_count;
    audio_format_t format;
};

class AudioService : public BaseService {
public:
    MY_SERVICE_DEFINE("audio_service");
    
    // 播放控制
    esp_err_t play(const char* uri);
    esp_err_t play_from_buffer(const uint8_t* data, size_t size);
    esp_err_t stop(void);
    esp_err_t pause(void);
    esp_err_t resume(void);
    
    // 录制控制
    esp_err_t record_start(uint32_t duration_ms);
    esp_err_t record_stop(void);
    esp_err_t record_get_data(uint8_t* buffer, size_t* size);
    
    // 音量控制
    esp_err_t set_volume(uint8_t volume);  // 0-100
    uint8_t get_volume(void);
    esp_err_t set_mute(bool mute);
    bool is_muted(void);
    
    // 状态查询
    AudioState get_state(void);
    esp_err_t get_position(uint32_t* pos_ms);
    esp_err_t get_duration(uint32_t* dur_ms);
    
    // 音频焦点
    esp_err_t request_focus(audio_focus_type_t type);
    esp_err_t release_focus(void);
};

}  // namespace service_audio
}  // namespace brookesia
```

#### 4.4.4 测试用例

| 测试 ID | 测试场景 | 预期结果 |
|---------|----------|----------|
| AUD-TEST-001 | 播放 WAV 文件 | 正常播放完成 |
| AUD-TEST-002 | 播放控制 | 暂停/恢复/停止正常 |
| AUD-TEST-003 | 音量调节 | 音量线性变化 |
| AUD-TEST-004 | 录音功能 | 录音文件可播放 |
| AUD-TEST-005 | 音频焦点 | 焦点切换正确 |
| AUD-TEST-006 | 静音功能 | 静音后无声输出 |
| AUD-TEST-007 | 格式支持 | 支持多种格式 |

---

### 4.5 SNTP Service [SVC-SNTP]

#### 4.5.1 功能描述

提供网络时间同步功能，支持 NTP 服务器配置、时区设置、定期同步。

#### 4.5.2 功能需求

| 需求 ID | 需求名称 | 优先级 | 描述 |
|---------|----------|--------|------|
| SNTP-001 | 时间同步 | P0 | 从 NTP 服务器获取时间 |
| SNTP-002 | 时区设置 | P0 | 支持时区配置 |
| SNTP-003 | 定期同步 | P1 | 自动定期同步时间 |
| SNTP-004 | 状态查询 | P0 | 查询同步状态 |
| SNTP-005 | 多服务器 | P2 | 支持多个 NTP 服务器 |

#### 4.5.3 接口定义

```cpp
namespace brookesia {
namespace service_sntp {

struct SntpConfig {
    char server1[64];      // 主 NTP 服务器
    char server2[64];      // 备用 NTP 服务器
    int timezone;          // 时区 (小时)
    uint32_t sync_interval; // 同步间隔 (秒)
    bool auto_sync;        // 自动同步开关
};

class SntpService : public BaseService {
public:
    MY_SERVICE_DEFINE("sntp_service");
    
    // 配置
    esp_err_t init(const SntpConfig& config);
    
    // 同步控制
    esp_err_t sync_now(void);
    esp_err_t start_auto_sync(void);
    esp_err_t stop_auto_sync(void);
    
    // 时间获取
    time_t get_time(void);
    struct tm get_local_time(void);
    struct tm get_utc_time(void);
    
    // 状态查询
    bool is_synced(void);
    uint32_t get_time_since_sync(void);  // 距上次同步时间 (秒)
};

}  // namespace service_sntp
}  // namespace brookesia
```

#### 4.5.4 测试用例

| 测试 ID | 测试场景 | 预期结果 |
|---------|----------|----------|
| SNTP-TEST-001 | 时间同步 | 10 秒内同步成功 |
| SNTP-TEST-002 | 时区设置 | 本地时间正确 |
| SNTP-TEST-003 | 自动同步 | 定时自动同步 |
| SNTP-TEST-004 | 断网恢复 | 网络恢复后自动同步 |
| SNTP-TEST-005 | 备用服务器 | 主服务器失败用备用 |

---

## 5. GUI 界面需求

### 5.1 系统 UI 组件

#### 5.1.1 状态栏 [GUI-001]

**功能描述**: 显示系统状态信息的顶部栏。

**显示区域**:
| 屏幕尺寸 | 高度 | 位置 |
|----------|------|------|
| Small (240x240) | 20px | 顶部 |
| Middle (360x360) | 24px | 顶部 |
| Large (720x720) | 36px | 顶部 |

**显示内容**:
| 元素 | 位置 | 内容 | 更新频率 |
|------|------|------|----------|
| 时间 | 居中 | HH:MM | 每分钟 |
| WiFi 图标 | 右侧 | 信号强度 | 实时 |
| 电池图标 | 右侧 | 电量百分比 | 每 5 秒 |
| 充电图标 | 右侧 | 充电状态 | 实时 |

**接口定义**:
```c
// 初始化
esp_err_t ui_status_bar_init(void);

// 显示控制
esp_err_t ui_status_bar_show(void);
esp_err_t ui_status_bar_hide(void);

// 内容更新
void ui_status_bar_update_time(struct tm *time);
void ui_status_bar_update_wifi(int8_t rssi, bool connected);
void ui_status_bar_update_battery(uint8_t level, bool charging);
```

**测试用例**:
| 测试 ID | 测试场景 | 验收标准 |
|---------|----------|----------|
| GUI-TEST-001 | 时间显示 | 格式正确 HH:MM |
| GUI-TEST-002 | 电池更新 | 电量变化正确显示 |
| GUI-TEST-003 | WiFi 更新 | 信号变化正确显示 |
| GUI-TEST-004 | 隐藏显示 | 切换正常无闪烁 |
| GUI-TEST-005 | 响应时间 | 状态变化≤100ms |

---

#### 5.1.2 导航栏 [GUI-002]

**功能描述**: 提供返回、主页、最近任务导航功能的底部栏。

**按钮定义**:
| 按钮 | 图标 | 功能 | 长按功能 |
|------|------|------|----------|
| 返回 | ← | 返回上一页面 | 无 |
| 主页 | 🏠 | 回到主界面 | 清理全部应用 |
| 最近任务 | ☐ | 打开任务列表 | 无 |

**接口定义**:
```c
esp_err_t ui_nav_bar_init(void);
esp_err_t ui_nav_bar_show(void);
esp_err_t ui_nav_bar_hide(void);
void ui_nav_bar_set_back_enabled(bool enabled);
void ui_nav_bar_set_home_enabled(bool enabled);
void ui_nav_bar_set_recents_enabled(bool enabled);
void ui_nav_bar_register_callback(nav_event_cb_t cb);
```

**测试用例**:
| 测试 ID | 测试场景 | 验收标准 |
|---------|----------|----------|
| GUI-TEST-011 | 返回功能 | 返回上一界面 |
| GUI-TEST-012 | 主页功能 | 回到主界面 |
| GUI-TEST-013 | 最近任务 | 显示任务列表 |
| GUI-TEST-014 | 长按清理 | 清理全部应用 |
| GUI-TEST-015 | 禁用状态 | 灰色不可点击 |

---

#### 5.1.3 应用启动器 [GUI-003]

**功能描述**: 显示已安装应用图标的主界面。

**布局规格**:
| 屏幕尺寸 | 图标尺寸 | 列数 | 行数 | 页面容量 |
|----------|----------|------|------|----------|
| Small | 48x48 | 4 | 4 | 16 应用 |
| Middle | 72x72 | 4 | 4 | 16 应用 |
| Large | 112x112 | 5 | 5 | 25 应用 |

**交互方式**:
- 点击图标启动应用
- 左右滑动切换页面
- 长按图标进入编辑模式 (可选)

**接口定义**:
```c
esp_err_t ui_app_launcher_init(void);
esp_err_t ui_app_launcher_show(void);
esp_err_t ui_app_launcher_hide(void);
esp_err_t ui_app_launcher_refresh(void);
void ui_app_launcher_register_callback(launcher_event_cb_t cb);
```

**测试用例**:
| 测试 ID | 测试场景 | 验收标准 |
|---------|----------|----------|
| GUI-TEST-021 | 图标显示 | 所有应用正确显示 |
| GUI-TEST-022 | 应用启动 | 点击图标启动应用 |
| GUI-TEST-023 | 页面滑动 | 左右滑动切换页 |
| GUI-TEST-024 | 图标更新 | 新增应用后刷新 |
| GUI-TEST-025 | 空状态 | 无应用时显示提示 |

---

#### 5.1.4 快捷设置面板 [GUI-004]

**功能描述**: 下拉式快捷控制面板。

**触发方式**: 从状态栏区域下拉

**控制项**:
| 项目 | 类型 | 范围 | 说明 |
|------|------|------|------|
| WiFi 开关 | 按钮 | 开/关 | 开启/关闭 WiFi |
| 亮度调节 | 滑动条 | 0-100% | 屏幕亮度 |
| 音量调节 | 滑动条 | 0-100% | 系统音量 |
| 设置入口 | 按钮 | - | 打开设置应用 |
| 锁屏 | 按钮 | - | 锁定屏幕 |

**接口定义**:
```c
esp_err_t ui_quick_settings_init(void);
esp_err_t ui_quick_settings_show(void);
esp_err_t ui_quick_settings_hide(void);
void ui_quick_settings_update_wifi(bool enabled);
void ui_quick_settings_update_brightness(uint8_t level);
void ui_quick_settings_update_volume(uint8_t level);
```

**测试用例**:
| 测试 ID | 测试场景 | 验收标准 |
|---------|----------|----------|
| GUI-TEST-031 | 下拉展开 | 动画流畅 |
| GUI-TEST-032 | WiFi 开关 | 状态正确切换 |
| GUI-TEST-033 | 亮度调节 | 屏幕亮度变化 |
| GUI-TEST-034 | 音量调节 | 音量变化 |
| GUI-TEST-035 | 上滑关闭 | 面板关闭 |

---

#### 5.1.5 最近任务界面 [GUI-005]

**功能描述**: 显示最近打开的应用列表。

**显示方式**: 水平滚动的卡片列表

**卡片内容**:
- 应用图标 (48x48)
- 应用名称
- 应用预览截图 (可选)
- 关闭按钮 (垃圾桶图标)

**接口定义**:
```c
esp_err_t ui_recents_screen_init(void);
esp_err_t ui_recents_screen_show(void);
esp_err_t ui_recents_screen_hide(void);
esp_err_t ui_recents_screen_refresh(void);
void ui_recents_screen_register_callback(recents_event_cb_t cb);
```

**测试用例**:
| 测试 ID | 测试场景 | 验收标准 |
|---------|----------|----------|
| GUI-TEST-041 | 任务列表 | 显示正确数量 |
| GUI-TEST-042 | 任务切换 | 切换到该应用 |
| GUI-TEST-043 | 任务关闭 | 应用关闭卡片消失 |
| GUI-TEST-044 | 滑动浏览 | 卡片切换流畅 |
| GUI-TEST-045 | 全部清理 | 所有任务关闭 |

---

#### 5.1.6 壁纸管理 [GUI-006]

**功能描述**: 支持系统壁纸的设置和更换。

**壁纸规格**:
| 屏幕尺寸 | 壁纸尺寸 | 格式 |
|----------|----------|------|
| Small | 240x240 | PNG |
| Middle | 480x480 | PNG |
| Large | 720x720 | PNG |

**接口定义**:
```c
esp_err_t ui_wallpaper_init(void);
esp_err_t ui_wallpaper_set(const char *path);
esp_err_t ui_wallpaper_set_default(void);
esp_err_t ui_wallpaper_set_solid(uint16_t color);
```

**测试用例**:
| 测试 ID | 测试场景 | 验收标准 |
|---------|----------|----------|
| GUI-TEST-051 | 默认壁纸 | 启动显示默认 |
| GUI-TEST-052 | 更换壁纸 | 壁纸正确显示 |
| GUI-TEST-053 | 壁纸保存 | 重启后保留 |
| GUI-TEST-054 | 纯色壁纸 | 纯色正常显示 |

---

### 5.2 屏幕适配

#### 5.2.1 小尺寸屏幕 [GUI-007]

**分辨率**: 240x240 像素

**适配规则**:
- 状态栏高度: 20px
- 导航栏高度: 24px
- 应用图标: 48x48
- 字体基准: 12px
- 按钮最小尺寸: 40x40 (触摸友好)

---

#### 5.2.2 中尺寸屏幕 [GUI-008]

**分辨率**: 360x360 像素

**适配规则**:
- 状态栏高度: 24px
- 导航栏高度: 32px
- 应用图标: 72x72
- 字体基准: 16px
- 按钮最小尺寸: 56x56

---

#### 5.2.3 大尺寸屏幕 [GUI-009]

**分辨率**: 720x720 像素

**适配规则**:
- 状态栏高度: 36px
- 导航栏高度: 48px
- 应用图标: 112x112
- 字体基准: 24px
- 按钮最小尺寸: 88x88

---

#### 5.2.4 双屏支持 [GUI-010]

**功能描述**: 支持双显示屏同步或独立显示。

**显示模式**:
| 模式 | 描述 | 使用场景 |
|------|------|----------|
| 同步模式 | 两屏显示相同内容 | 演示模式 |
| 独立模式 | 两屏显示不同内容 | 主屏 UI+ 副屏表情 |

**接口定义**:
```c
esp_err_t ui_dual_display_init(void);
esp_err_t ui_dual_display_set_mode(dual_display_mode_t mode);
esp_err_t ui_dual_display_set_primary(lv_disp_t *disp);
esp_err_t ui_dual_display_set_secondary(lv_disp_t *disp);
```

**测试用例**:
| 测试 ID | 测试场景 | 验收标准 |
|---------|----------|----------|
| GUI-TEST-061 | 双屏初始化 | 两屏都初始化成功 |
| GUI-TEST-062 | 同步显示 | 两屏显示相同内容 |
| GUI-TEST-063 | 独立显示 | 两屏显示不同内容 |
| GUI-TEST-064 | 模式切换 | 切换流畅无闪烁 |

---

## 6. 应用管理需求

### 6.1 应用注册 [APP-001]

**功能描述**: 支持应用组件动态注册到系统。

**注册信息**:
```cpp
struct AppInfo {
    const char *id;            // 应用唯一 ID
    const char *name;          // 应用显示名称
    const char *icon_path;     // 图标资源路径
    const char *version;       // 版本号
    app_type_t type;           // 应用类型
    
    // 生命周期回调
    esp_err_t (*on_create)(void);
    esp_err_t (*on_start)(void);
    esp_err_t (*on_stop)(void);
    esp_err_t (*on_destroy)(void);
};
```

**接口定义**:
```c
esp_err_t app_manager_register(const AppInfo *info);
esp_err_t app_manager_unregister(const char *id);
```

**测试用例**:
| 测试 ID | 测试场景 | 验收标准 |
|---------|----------|----------|
| APP-TEST-001 | 正常注册 | 注册成功 |
| APP-TEST-002 | 参数缺失 | 注册失败返回错误 |
| APP-TEST-003 | 重复注册 | 返回已存在错误 |
| APP-TEST-004 | 图标加载 | 图标正确加载 |

---

### 6.2 应用启动 [APP-002]

**功能描述**: 支持通过应用 ID 或图标点击启动应用。

**启动流程**:
```
1. 查找应用注册表
2. 验证应用存在性
3. 创建应用 UI 资源
4. 调用 on_create 回调
5. 调用 on_start 回调
6. 显示应用界面
7. 添加到最近任务列表
```

**接口定义**:
```c
esp_err_t app_manager_start(const char *id, void *params);
```

**性能要求**:
| 指标 | 要求 |
|------|------|
| 启动时间 | ≤500ms |
| 内存占用 | ≤2MB/应用 |

**测试用例**:
| 测试 ID | 测试场景 | 验收标准 |
|---------|----------|----------|
| APP-TEST-011 | 正常启动 | 应用界面显示 |
| APP-TEST-012 | 启动不存在 | 返回错误 |
| APP-TEST-013 | 重复启动 | 切换到该应用 |
| APP-TEST-014 | 启动时间 | ≤500ms |

---

### 6.3 应用切换 [APP-003]

**功能描述**: 支持在多个运行中的应用间切换。

**切换流程**:
```
1. 暂停当前应用 (保存状态)
2. 恢复目标应用界面
3. 调用目标应用 on_start 回调
4. 更新应用显示层级
```

**接口定义**:
```c
esp_err_t app_manager_switch(const char *id);
esp_err_t app_manager_switch_to_recent(int index);
```

**性能要求**:
| 指标 | 要求 |
|------|------|
| 切换时间 | ≤200ms |

**测试用例**:
| 测试 ID | 测试场景 | 验收标准 |
|---------|----------|----------|
| APP-TEST-021 | 正常切换 | 应用界面切换 |
| APP-TEST-022 | 状态保持 | 应用状态恢复 |
| APP-TEST-023 | 切换时间 | ≤200ms |

---

### 6.4 应用关闭 [APP-004]

**功能描述**: 支持应用主动关闭或被系统关闭。

**关闭流程**:
```
1. 调用 on_stop 回调
2. 调用 on_destroy 回调
3. 释放应用 UI 资源
4. 从最近任务列表移除
5. 切换到主界面或下一个应用
```

**接口定义**:
```c
esp_err_t app_manager_stop(const char *id);
esp_err_t app_manager_stop_all(void);
```

**测试用例**:
| 测试 ID | 测试场景 | 验收标准 |
|---------|----------|----------|
| APP-TEST-031 | 正常关闭 | 应用界面消失 |
| APP-TEST-032 | 资源释放 | 内存正确释放 |
| APP-TEST-033 | 全部关闭 | 所有应用关闭 |

---

### 6.5 应用隔离 [APP-005]

**功能描述**: 确保各应用的 UI 资源和状态独立互不干扰。

**隔离机制**:
- 独立 UI 容器
- 命名空间隔离
- 资源独立加载
- 崩溃隔离

**测试用例**:
| 测试 ID | 测试场景 | 验收标准 |
|---------|----------|----------|
| APP-TEST-041 | UI 隔离 | 修改应用 A UI，应用 B 不受影响 |
| APP-TEST-042 | 状态隔离 | 修改应用 A 状态，应用 B 状态不变 |
| APP-TEST-043 | 崩溃隔离 | 应用 A 崩溃，系统和其他应用正常 |

---

### 6.6 应用图标 [APP-006]

**功能描述**: 支持自定义应用启动图标。

**图标规格**:
| 屏幕尺寸 | 图标尺寸 | 格式 |
|----------|----------|------|
| Small | 48x48 | PNG |
| Middle | 72x72 | PNG |
| Large | 112x112 | PNG |

**测试用例**:
| 测试 ID | 测试场景 | 验收标准 |
|---------|----------|----------|
| APP-TEST-051 | 自定义图标 | 图标正确显示 |
| APP-TEST-052 | 默认图标 | 无图标时显示默认 |
| APP-TEST-053 | 图标缩放 | 不同屏幕正确缩放 |

---

## 7. 内置应用需求

### 7.1 设置应用

**应用 ID**: `brookesia_app_settings`

**入口图标**: 设置齿轮图标

#### 7.1.1 WiFi 设置 [SET-001]

**功能**: WiFi 网络扫描、连接、断开。

**界面元素**:
- WiFi 开关按钮
- 扫描结果列表
- 当前连接信息
- 密码输入对话框

**测试用例**:
| 测试 ID | 测试场景 | 验收标准 |
|---------|----------|----------|
| SET-TEST-001 | 扫描显示 | 列表显示 AP 信息 |
| SET-TEST-002 | 连接流程 | 连接成功 |
| SET-TEST-003 | 断开功能 | WiFi 断开 |
| SET-TEST-004 | 密码错误 | 显示错误提示 |

---

#### 7.1.2 显示设置 [SET-002]

**功能**: 屏幕亮度调节。

**界面元素**:
- 亮度滑动条 (0-100%)
- 当前亮度百分比显示
- 自动亮度开关 (可选)

**测试用例**:
| 测试 ID | 测试场景 | 验收标准 |
|---------|----------|----------|
| SET-TEST-011 | 亮度调节 | 屏幕亮度变化 |
| SET-TEST-012 | 亮度保存 | 重启后保留 |
| SET-TEST-013 | 亮度范围 | 0%-100% |

---

#### 7.1.3 声音设置 [SET-003]

**功能**: 系统音量调节。

**界面元素**:
- 音量滑动条 (0-100%)
- 当前音量百分比显示
- 静音按钮

**测试用例**:
| 测试 ID | 测试场景 | 验收标准 |
|---------|----------|----------|
| SET-TEST-021 | 音量调节 | 音量变化 |
| SET-TEST-022 | 音量保存 | 重启后保留 |
| SET-TEST-023 | 静音功能 | 音量变为 0 |

---

#### 7.1.4 关于信息 [SET-004]

**功能**: 显示设备型号、版本、芯片信息。

**显示内容**:
| 项目 | 数据来源 |
|------|----------|
| 设备型号 | 预定义配置 |
| 软件版本 | 编译时版本号 |
| ESP-IDF 版本 | 系统 API |
| 芯片型号 | esp_chip_info |
| CPU 核心数 | esp_chip_info |
| Flash 大小 | esp_flash_get_size |
| PSRAM 大小 | 编译配置 |
| MAC 地址 | esp_efuse_mac |

**测试用例**:
| 测试 ID | 测试场景 | 验收标准 |
|---------|----------|----------|
| SET-TEST-031 | 信息显示 | 所有信息正确显示 |
| SET-TEST-032 | 版本更新 | 显示新版本号 |

---

### 7.2 时钟应用

**应用 ID**: `brookesia_app_timer`

**入口图标**: 时钟图标

#### 7.2.1 数字时钟 [CLK-001]

**功能**: 数字格式时间显示。

**显示格式**: `HH:MM:SS` (24 小时制)

**字体**: 36px

**测试用例**:
| 测试 ID | 测试场景 | 验收标准 |
|---------|----------|----------|
| CLK-TEST-001 | 时间显示 | 格式正确 |
| CLK-TEST-002 | 时间更新 | 每秒更新 |

---

#### 7.2.2 模拟时钟 [CLK-002]

**功能**: 表盘指针式时间显示。

**界面元素**:
- 圆形表盘背景
- 时针 (短)
- 分针 (中)
- 秒针 (长)
- 表盘刻度

**测试用例**:
| 测试 ID | 测试场景 | 验收标准 |
|---------|----------|----------|
| CLK-TEST-011 | 表盘绘制 | 表盘完整 |
| CLK-TEST-012 | 指针位置 | 与实际时间匹配 |
| CLK-TEST-013 | 指针移动 | 指针正确移动 |

---

#### 7.2.3 秒针动画 [CLK-003]

**功能**: 秒针平滑移动动画。

**动画规格**:
- 移动方式: 平滑移动
- 每秒角度: 6 度
- 帧率: 60fps

**测试用例**:
| 测试 ID | 测试场景 | 验收标准 |
|---------|----------|----------|
| CLK-TEST-021 | 平滑度 | 平滑无卡顿 |
| CLK-TEST-022 | 角度精度 | 60 秒回到起点 |

---

### 7.3 AI 助手应用

**应用 ID**: `brookesia_app_ai_profile`

**入口图标**: AI 助手图标

#### 7.3.1 AI 配置界面 [AI-001]

**功能**: 选择 AI 服务提供商。

**界面元素**:
- 服务提供商列表
- 当前选中状态
- 配置入口按钮

**测试用例**:
| 测试 ID | 测试场景 | 验收标准 |
|---------|----------|----------|
| AI-TEST-001 | 列表显示 | 显示提供商列表 |
| AI-TEST-002 | 选择功能 | 选中状态更新 |
| AI-TEST-003 | 配置保存 | 重启后保留 |

---

#### 7.3.2 豆包配置 [AI-002]

**功能**: Coze 豆包 API 密钥配置。

**界面元素**:
- API 密钥输入框
- Bot ID 输入框
- 连接测试按钮
- 保存按钮

**测试用例**:
| 测试 ID | 测试场景 | 验收标准 |
|---------|----------|----------|
| AI-TEST-011 | 密钥输入 | 密钥正确接收 |
| AI-TEST-012 | 连接测试 | 测试成功/失败提示 |
| AI-TEST-013 | 配置保存 | 配置保留 |

---

#### 7.3.3 OpenAI 配置 [AI-003]

**功能**: OpenAI API 密钥配置。

**界面元素**:
- API 密钥输入框
- 模型选择 (GPT-3.5/GPT-4)
- 基础 URL 输入 (可选)
- 连接测试按钮
- 保存按钮

**测试用例**:
| 测试 ID | 测试场景 | 验收标准 |
|---------|----------|----------|
| AI-TEST-021 | 密钥输入 | 密钥正确接收 |
| AI-TEST-022 | 模型选择 | 配置正确保存 |
| AI-TEST-023 | URL 配置 | URL 生效 |

---

### 7.4 USB 网络应用

**应用 ID**: `brookesia_app_usbd_ncm`

**入口图标**: USB 网络图标

#### 7.4.1 NCM 启用 [USB-001]

**功能**: USB 网络共享模式启用控制。

**界面元素**:
- NCM 开关按钮
- 当前状态显示
- 网络信息显示

**测试用例**:
| 测试 ID | 测试场景 | 验收标准 |
|---------|----------|----------|
| USB-TEST-001 | NCM 开启 | PC 识别网络设备 |
| USB-TEST-002 | NCM 关闭 | 网络断开 |
| USB-TEST-003 | IP 分配 | IP 正确分配 |

---

#### 7.4.2 上传速率 [USB-002]

**功能**: 显示网络上传速度。

**显示内容**:
- 当前上传速率 (KB/s)
- 累计上传流量 (MB)

---

#### 7.4.3 下载速率 [USB-003]

**功能**: 显示网络下载速度。

**显示内容**:
- 当前下载速率 (KB/s)
- 累计下载流量 (MB)

---

### 7.5 其他应用

#### 7.5.1 计算器应用

**应用 ID**: `brookesia_app_calculator`

**功能**: 基本算术运算。

---

#### 7.5.2 2048 游戏

**应用 ID**: `brookesia_app_game_2048`

**功能**: 2048 数字益智游戏。

---

#### 7.5.3 POS 演示

**应用 ID**: `brookesia_app_pos`

**功能**: POS 终端界面演示。

---

#### 7.5.4 Squareline 演示

**应用 ID**: `brookesia_app_squareline_demo`

**功能**: LVGL/Squareline功能演示。

---

## 8. AI 框架需求

### 8.1 Agent 管理

**位置**: `agent/brookesia_agent_manager`

#### 8.1.1 Agent 注册 [AGT-001]

**功能**: 多 Agent 实例注册与管理。

**接口定义**:
```cpp
namespace brookesia {
namespace agent_manager {

class AgentManager {
public:
    static AgentManager& get_instance();
    
    // Agent 注册
    esp_err_t register_agent(const AgentInfo* info);
    
    // Agent 创建
    AgentHandle create_agent(const char* type, const AgentConfig* config);
    esp_err_t destroy_agent(AgentHandle handle);
    
    // Agent 切换
    esp_err_t set_active_agent(AgentHandle handle);
    AgentHandle get_active_agent();
};

}  // namespace agent_manager
}  // namespace brookesia
```

**测试用例**:
| 测试 ID | 测试场景 | 验收标准 |
|---------|----------|----------|
| AGT-TEST-001 | Agent 注册 | 注册成功 |
| AGT-TEST-002 | Agent 创建 | 实例创建成功 |
| AGT-TEST-003 | Agent 切换 | 正确切换 |

---

#### 8.1.2 豆包 Agent [AGT-002]

**位置**: `agent/brookesia_agent_coze`

**功能**: 豆包 LLM 对话集成。

**API 接口**: `https://api.coze.cn`

**请求格式**:
```json
{
    "bot_id": "xxx",
    "user_id": "device_id",
    "stream": false,
    "additional_messages": [
        {
            "role": "user",
            "content": "用户消息"
        }
    ]
}
```

**响应格式**:
```json
{
    "code": 0,
    "msg": "success",
    "data": {
        "messages": [
            {
                "role": "assistant",
                "type": "answer",
                "content": "回复内容"
            }
        ]
    }
}
```

**测试用例**:
| 测试 ID | 测试场景 | 验收标准 |
|---------|----------|----------|
| AGT-TEST-011 | 连接测试 | 收到回复 |
| AGT-TEST-012 | 消息发送 | 正确响应 |
| AGT-TEST-013 | 错误处理 | 返回错误码 |
| AGT-TEST-014 | 超时处理 | 正确处理超时 |

---

#### 8.1.3 OpenAI Agent [AGT-003]

**位置**: `agent/brookesia_agent_openai`

**功能**: OpenAI GPT 对话集成。

**API 接口**: `https://api.openai.com/v1/chat/completions`

**支持模型**: GPT-3.5-turbo, GPT-4

**请求格式**:
```json
{
    "model": "gpt-3.5-turbo",
    "messages": [
        {"role": "user", "content": "用户消息"}
    ]
}
```

**测试用例**:
| 测试 ID | 测试场景 | 验收标准 |
|---------|----------|----------|
| AGT-TEST-021 | 连接测试 | 收到回复 |
| AGT-TEST-022 | 模型切换 | 使用正确模型 |
| AGT-TEST-023 | 自定义 URL | URL 生效 |

---

### 8.2 HTTP 客户端 [AGT-004]

**功能**: HTTPS 安全请求发送模块。

**功能支持**:
- HTTPS 安全连接
- TLS 证书验证
- 请求超时配置
- 重试机制

**接口定义**:
```cpp
esp_err_t https_client_init(void);
esp_err_t https_client_get(const char *url, char *response, size_t len);
esp_err_t https_client_post(const char *url, const char *body, char *response, size_t len);
esp_err_t https_client_set_header(const char *key, const char *value);
esp_err_t https_client_set_timeout(uint32_t timeout_ms);
```

**测试用例**:
| 测试 ID | 测试场景 | 验收标准 |
|---------|----------|----------|
| HTTP-TEST-001 | HTTPS 连接 | 成功建立连接 |
| HTTP-TEST-002 | POST 请求 | 正确发送接收 |
| HTTP-TEST-003 | 超时处理 | 超时正确触发 |

---

### 8.3 WebSocket [AGT-005]

**功能**: 实时双向通信支持。

**功能支持**:
- WebSocket 连接建立
- 消息发送/接收
- 心跳保活
- 断线重连

**接口定义**:
```cpp
esp_err_t ws_client_init(const char *uri);
esp_err_t ws_client_connect(void);
esp_err_t ws_client_send(const char *message);
esp_err_t ws_client_receive(char *message, size_t len);
esp_err_t ws_client_close(void);
void ws_client_register_callback(ws_event_cb_t cb);
```

**测试用例**:
| 测试 ID | 测试场景 | 验收标准 |
|---------|----------|----------|
| WS-TEST-001 | 连接建立 | 连接成功 |
| WS-TEST-002 | 消息发送 | 消息正确发送 |
| WS-TEST-003 | 消息接收 | 消息正确接收 |
| WS-TEST-004 | 重连测试 | 自动重连 |

---

### 8.4 MCP 协议 [AGT-006]

**功能**: Model Context Protocol 协议实现。

**消息格式**:
```json
{
    "jsonrpc": "2.0",
    "method": "xxx",
    "params": {...},
    "id": 1
}
```

**支持方法**:
| 方法 | 功能 |
|------|------|
| get_wifi_status | 获取 WiFi 状态 |
| set_wifi | 设置 WiFi 连接 |
| get_volume | 获取音量 |
| set_volume | 设置音量 |
| get_brightness | 获取亮度 |
| set_brightness | 设置亮度 |
| get_time | 获取当前时间 |
| play_audio | 播放音频 |

**测试用例**:
| 测试 ID | 测试场景 | 验收标准 |
|---------|----------|----------|
| MCP-TEST-001 | WiFi 查询 | 返回正确状态 |
| MCP-TEST-002 | 设置控制 | 正确执行 |
| MCP-TEST-003 | 错误方法 | 返回错误 |

---

## 9. 音频处理需求

### 9.1 AFE 前端处理 [AUD-001]

**位置**: `common_components/espressif__gmf_ai_audio`

**功能**: 音频前端信号处理。

**功能支持**:
- 多麦克风输入处理
- 信号增益控制
- 自动增益控制 (AGC)
- 声道混音

**配置参数**:
```cpp
struct AfeConfig {
    uint32_t sample_rate;      // 采样率 16kHz
    uint8_t mic_count;         // 麦克风数量
    uint8_t ref_count;         // 参考信号数量
    bool agc_enable;           // 自动增益
    int agc_gain;              // 增益值
};
```

**接口定义**:
```cpp
esp_err_t afe_init(const AfeConfig* config);
esp_err_t afe_process(int16_t* input, int16_t* output, size_t samples);
esp_err_t afe_destroy(void);
```

**性能指标**:
| 指标 | 要求 |
|------|------|
| 信噪比提升 | ≥10dB |
| 处理延迟 | ≤10ms |

**测试用例**:
| 测试 ID | 测试场景 | 验收标准 |
|---------|----------|----------|
| AFE-TEST-001 | 初始化测试 | 返回成功 |
| AFE-TEST-002 | 信号处理 | 输出信号正常 |
| AFE-TEST-003 | 增益测试 | 输出音量变化 |

---

### 9.2 AEC 回声消除 [AUD-002]

**功能**: 回声消除算法模块。

**功能说明**: 消除扬声器播放声音对麦克风输入的干扰。

**性能指标**:
| 指标 | 要求 |
|------|------|
| 回声消除率 | ≥20dB |
| 处理延迟 | ≤20ms |

**接口定义**:
```cpp
esp_err_t aec_init(const AecConfig* config);
esp_err_t aec_process(int16_t* mic_input, int16_t* ref_input, int16_t* output);
esp_err_t aec_destroy(void);
```

**测试用例**:
| 测试 ID | 测试场景 | 验收标准 |
|---------|----------|----------|
| AEC-TEST-001 | 消除效果 | 回声明显减弱 |
| AEC-TEST-002 | 延迟测试 | 延迟≤20ms |
| AEC-TEST-003 | 语音保留 | 语音保留清晰 |

---

### 9.3 噪声抑制 [AUD-003]

**功能**: 环境噪声抑制模块。

**性能指标**:
| 指标 | 要求 |
|------|------|
| 噪声抑制 | ≥15dB |
| 语音失真 | ≤5% |

---

### 9.4 唤醒词检测 [AUD-004]

**功能**: 语音唤醒词识别模块。

**唤醒词**: 可配置 (如"你好小智"、"Hi ESP"等)

**性能指标**:
| 指标 | 要求 |
|------|------|
| 唤醒率 | ≥95% |
| 误唤醒率 | ≤1 次/小时 |
| 响应时间 | ≤500ms |

**接口定义**:
```cpp
esp_err_t wn_init(const WnConfig* config);
esp_err_t wn_start(void);
esp_err_t wn_stop(void);
void wn_register_callback(wn_event_cb_t cb);
```

**测试用例**:
| 测试 ID | 测试场景 | 验收标准 |
|---------|----------|----------|
| WN-TEST-001 | 唤醒检测 | 触发 DETECTED 事件 |
| WN-TEST-002 | 灵敏度调节 | 不同灵敏度效果不同 |
| WN-TEST-003 | 噪声环境 | 正确检测 |
| WN-TEST-004 | 误唤醒率 | ≤1 次/小时 |

---

### 9.5 音频池管理 [AUD-005]

**功能**: GMF 音频处理管线管理。

**处理节点类型**:
- AFE 节点
- AEC 节点
- NS 节点
- 编解码节点
- 文件读写节点

**接口定义**:
```cpp
esp_err_t gmf_pool_init(void);
esp_err_t gmf_pool_add_element(const char* name, gmf_element_t* element);
esp_err_t gmf_pool_link_elements(const char* src, const char* dst);
esp_err_t gmf_pool_start(void);
esp_err_t gmf_pool_stop(void);
```

**测试用例**:
| 测试 ID | 测试场景 | 验收标准 |
|---------|----------|----------|
| GMF-TEST-001 | 管线创建 | 管线创建成功 |
| GMF-TEST-002 | 管线运行 | 正常运行 |
| GMF-TEST-003 | 管线停止 | 正常停止 |

---

## 10. 表情动画需求

### 10.1 基础表情

#### 10.1.1 开心表情 [EMO-001]

**功能**: happy 开心动画播放。

**动画规格**:
- 分辨率: 284x126 像素
- 播放时长: 2-3 秒
- 循环模式: 单次/循环

**接口定义**:
```cpp
esp_err_t emotion_play_happy(bool loop);
esp_err_t emotion_stop(void);
```

**测试用例**:
| 测试 ID | 测试场景 | 验收标准 |
|---------|----------|----------|
| EMO-TEST-001 | 动画播放 | 动画流畅播放 |
| EMO-TEST-002 | 循环模式 | 循环播放 |
| EMO-TEST-003 | 动画停止 | 立即停止 |

---

#### 10.1.2 悲伤表情 [EMO-002]

**动画规格**: 284x126 像素，3 秒

---

#### 10.1.3 愤怒表情 [EMO-003]

**动画规格**: 284x126 像素

---

#### 10.1.4 困惑表情 [EMO-004]

**动画规格**: 284x126 像素

---

#### 10.1.5 思考表情 [EMO-005]

**动画规格**: 284x126 像素

---

#### 10.1.6 眨眼动画 [EMO-006]

**动画类型**:
- blink_fast: 快速眨眼
- blink_slow: 慢速眨眼
- blink1: 普通眨眼

---

#### 10.1.7 睡眠表情 [EMO-007]

**触发条件**: 设备进入休眠模式

---

#### 10.1.8 启动动画 [EMO-008]

**动画规格**:
- 分辨率: 360x360 像素
- 播放时机: 设备启动时
- 播放次数: 单次

---

#### 10.1.9 图标动画 [EMO-009]

**动画规格**: 64x64 像素

**图标类型**:
| 图标 | 说明 |
|------|------|
| volume_mute | 静音 |
| volume_up | 音量增加 |
| volume_down | 音量减少 |
| brightness_up | 亮度增加 |
| brightness_down | 亮度减少 |
| wifi_disconnect | WiFi 断开 |
| server_connecting | 连接中 |
| server_connected | 已连接 |
| emotion_thinking | 思考 |
| emotion_sleep | 睡眠 |
| emotion_confused | 困惑 |
| invalid_file | 无效文件 |

---

## 11. 硬件模块需求

### 11.1 电池监控

#### 11.1.1 电量读取 [BAT-001]

**芯片**: BQ27220

**精度**: ±3%

**读取频率**: 每 5 秒

**接口定义**:
```c
uint8_t battery_get_level(void);
```

**测试用例**:
| 测试 ID | 测试场景 | 验收标准 |
|---------|----------|----------|
| BAT-TEST-001 | 电量读取 | 数值稳定波动≤2% |
| BAT-TEST-002 | 充电检测 | charging=true |
| BAT-TEST-003 | 低电量警告 | 电量低于 10% 触发事件 |

---

#### 11.1.2 充电状态 [BAT-002]

**接口定义**:
```c
bool battery_is_charging(void);
```

---

#### 11.1.3 电压检测 [BAT-003]

**单位**: mV

**接口定义**:
```c
uint16_t battery_get_voltage(void);
```

---

#### 11.1.4 温度检测 [BAT-004]

**单位**: °C

**接口定义**:
```c
int8_t battery_get_temperature(void);
```

---

#### 11.1.5 BQ27220 驱动 [BAT-005]

**通信接口**: I2C

**寄存器地址**:
| 寄存器 | 地址 | 说明 |
|--------|------|------|
| SOC | 0x2C | 电量百分比 |
| Voltage | 0x08 | 电池电压 |
| Temperature | 0x06 | 电池温度 |
| Flags | 0x0A | 状态标志 |

---

### 11.2 LED 指示

#### 11.2.1 状态 LED [LED-001]

**LED 功能**:
| 状态 | LED 表现 |
|------|----------|
| 正常运行 | 常亮或慢闪烁 |
| WiFi 连接 | 快闪烁 |
| 充电中 | 呼吸灯效果 |
| 低电量 | 快闪烁红色 |

**接口定义**:
```c
esp_err_t led_set_state(led_state_t state);
esp_err_t led_set_color(uint8_t r, uint8_t g, uint8_t b);
esp_err_t led_set_brightness(uint8_t level);
```

---

#### 11.2.2 LED 动画 [LED-002]

**动画类型**:
- 常亮
- 慢闪烁 (1Hz)
- 快闪烁 (4Hz)
- 呼吸灯效果

---

### 11.3 IMU 手势

#### 11.3.1 加速度检测 [IMU-001]

**采样频率**: 100Hz

**接口定义**:
```c
esp_err_t imu_init(void);
esp_err_t imu_read_accel(float *x, float *y, float *z);
```

---

#### 11.3.2 手势识别 [IMU-002]

**识别手势**:
| 手势 | 动作描述 |
|------|----------|
| 摇晃 | 左右晃动 |
| 翻转 | 翻转 180 度 |
| 拍打 | 拍打表面 |
| 举起 | 将设备举起 |

---

### 11.4 触摸按键

#### 11.4.1 触摸检测 [TCH-001]

**检测方式**: 电容触摸

**接口定义**:
```c
esp_err_t touch_sensor_init(void);
bool touch_sensor_is_pressed(uint8_t channel);
void touch_sensor_set_threshold(uint8_t channel, uint16_t threshold);
```

---

#### 11.4.2 多键支持 [TCH-002]

**按键数量**: 可配置 (如 4 键)

**按键映射**:
| 按键 | 功能 |
|------|------|
| 按键 1 | 音量加 |
| 按键 2 | 音量减 |
| 按键 3 | 播放/暂停 |
| 按键 4 | 自定义 |

---

## 12. 非功能需求

### 12.1 性能需求

| 指标 | 要求 | 测量方法 |
|------|------|----------|
| 系统启动时间 | ≤3 秒 | 从通电到主界面显示 |
| 应用启动时间 | ≤500ms | 从点击到界面显示 |
| UI 帧率 | ≥55fps | LVGL 性能监控 |
| 触摸响应延迟 | ≤50ms | 从触摸到响应 |
| 音频处理延迟 | ≤20ms | 从输入到输出 |
| WiFi 连接时间 | ≤10 秒 | 从请求到连接成功 |
| 内存占用 | ≤80% 可用内存 | heap_caps_print_heap_info |
| 表情动画帧率 | ≥30fps | 动画流畅度 |

### 12.2 可靠性需求

| 指标 | 要求 | 验证方法 |
|------|------|----------|
| 系统稳定性 | 连续运行 7 天无崩溃 | 长期运行测试 |
| 崩溃恢复 | 自动重启恢复 | 看门狗测试 |
| 数据可靠性 | NVS 数据 100% 可靠 | 断电测试 |
| 断网恢复 | 自动重连成功率≥95% | 网络中断测试 |
| 内存泄漏 | 无内存泄漏 | 内存监控工具 |

### 12.3 安全需求

| 项目 | 要求 | 验证方法 |
|------|------|----------|
| API 密钥存储 | 不在日志中显示 | 日志审计 |
| WiFi 密码存储 | NVS 加密存储 | 数据读取验证 |
| TLS 通信 | 支持证书验证 | 证书验证测试 |
| 固件验证 | 支持安全启动 (可选) | 安全启动测试 |
| 缓冲区溢出 | 无缓冲区溢出 | 静态分析工具 |

### 12.4 可维护性需求

| 项目 | 要求 |
|------|------|
| 代码规范 | 遵循 ESP-IDF 编码规范 |
| 日志分级 | ERROR/WARN/INFO/DEBUG |
| 模块化设计 | 各模块独立可测试 |
| 版本管理 | Git 版本控制 |
| 文档完整性 | 代码注释覆盖率≥80% |
| 单元测试 | 核心模块单元测试覆盖率≥70% |

### 12.5 兼容性需求

| 项目 | 要求 |
|------|------|
| ESP-IDF 版本 | ≥v5.0 |
| 芯片兼容 | ESP32-S3, ESP32-P4, ESP32-C3 等 |
| 屏幕兼容 | 240x240 ~ 720x720 |
| 向后兼容 | 保持 API 向后兼容 |

---

## 13. 测试需求

### 13.1 单元测试

**测试框架**: Unity / GoogleTest

**测试范围**:

| 模块 | 覆盖率要求 |
|------|------------|
| HAL 层 | ≥80% |
| 服务层 | ≥70% |
| 应用层 | ≥60% |

**测试类型**:
- 正常流程测试
- 边界条件测试
- 异常输入测试
- 性能边界测试

**示例**:
```cpp
TEST(ServiceManagerTest, RegisterService) {
    // 准备
    auto& manager = ServiceManager::get_instance();
    TestService service;
    
    // 执行
    auto result = manager.register_service(&service);
    
    // 验证
    ASSERT_EQ(result, ESP_OK);
    ASSERT_NE(manager.get_service("test_service"), nullptr);
}
```

---

### 13.2 集成测试

**测试范围**: 模块间交互测试

**测试场景**:

| 场景 | 测试内容 |
|------|----------|
| WiFi 连接流程 | 扫描→连接→获取 IP→断开 |
| 音频播放流程 | 选择→播放→暂停→恢复→停止 |
| 应用生命周期 | 注册→启动→切换→关闭 |
| AI 对话流程 | 配置→唤醒→录音→发送→接收→播放 |

---

### 13.3 系统测试

**测试范围**: 整体系统功能测试

**测试场景**:

| 场景 | 测试内容 |
|------|----------|
| 系统启动 | 冷启动→显示启动动画→进入主界面 |
| 正常使用 | 打开应用→使用功能→返回→关闭 |
| 异常恢复 | 断电重启→崩溃重启→网络恢复 |
| 长期稳定 | 连续运行 24 小时 |

---

### 13.4 性能测试

**测试指标**:

| 指标 | 测试方法 |
|------|----------|
| 启动时间 | 测量从通电到主界面显示时间 |
| UI 帧率 | 使用 LVGL 性能监控 |
| 内存占用 | 使用 heap_caps_print_heap_info |
| CPU 占用 | 使用 esp_task_wdt 监控 |
| 功耗 | 使用功率计测量 |

---

### 13.5 用户验收测试

**测试场景**:

| 场景 | 验收标准 |
|------|----------|
| WiFi 连接 | 用户能成功连接 WiFi |
| 设置调节 | 用户能调节亮度/音量 |
| AI 对话 | 用户能与 AI 正常对话 |
| 应用使用 | 用户能正常使用各应用 |
| 界面响应 | 触摸响应流畅无卡顿 |

---

## 14. 附录

### 14.1 错误码定义

| 错误码 | 名称 | 说明 |
|--------|------|------|
| 0x0000 | SUCCESS | 成功 |
| 0x0001 | ERR_INVALID_PARAM | 参数无效 |
| 0x0002 | ERR_NO_MEMORY | 内存不足 |
| 0x0003 | ERR_TIMEOUT | 操作超时 |
| 0x0004 | ERR_NOT_FOUND | 资源未找到 |
| 0x0005 | ERR_ALREADY_EXISTS | 资源已存在 |
| 0x0100 | ERR_DISPLAY_INIT | 显示初始化失败 |
| 0x0101 | ERR_DISPLAY_TIMEOUT | 显示超时 |
| 0x0200 | ERR_WIFI_CONNECT | WiFi 连接失败 |
| 0x0201 | ERR_WIFI_TIMEOUT | WiFi 超时 |
| 0x0300 | ERR_AUDIO_INIT | 音频初始化失败 |
| 0x0400 | ERR_AGENT_CONNECT | Agent 连接失败 |
| 0x0401 | ERR_AGENT_TIMEOUT | Agent 超时 |
| 0x0500 | ERR_BATTERY_LOW | 低电量 |
| 0x0501 | ERR_BATTERY_ERROR | 电池错误 |

---

### 14.2 事件定义

| 事件码 | 名称 | 说明 |
|--------|------|------|
| 0x1000 | EVENT_WIFI_CONNECTED | WiFi 连接成功 |
| 0x1001 | EVENT_WIFI_DISCONNECTED | WiFi 断开 |
| 0x1002 | EVENT_WIFI_GOT_IP | 获取 IP 地址 |
| 0x2000 | EVENT_TOUCH_PRESS | 触摸按下 |
| 0x2001 | EVENT_TOUCH_RELEASE | 触摸释放 |
| 0x3000 | EVENT_BATTERY_LOW | 低电量警告 |
| 0x3001 | EVENT_BATTERY_CHARGING | 开始充电 |
| 0x3002 | EVENT_BATTERY_FULL | 充电完成 |
| 0x4000 | EVENT_WAKE_WORD | 唤醒词检测 |
| 0x4001 | EVENT_AI_RESPONSE | AI 响应 |
| 0x5000 | EVENT_APP_START | 应用启动 |
| 0x5001 | EVENT_APP_STOP | 应用停止 |
| 0x6000 | EVENT_EMOTION_PLAY | 表情播放 |
| 0x6001 | EVENT_EMOTION_STOP | 表情停止 |

---

### 14.3 配置参数

| 参数 | 默认值 | 说明 |
|------|--------|------|
| DISPLAY_BRIGHTNESS_DEFAULT | 80 | 默认亮度 |
| AUDIO_VOLUME_DEFAULT | 50 | 默认音量 |
| WIFI_AUTO_RECONNECT_INTERVAL | 30000 | WiFi 重连间隔 ms |
| SNTP_SYNC_INTERVAL | 3600000 | SNTP 同步间隔 ms |
| SCREEN_LOCK_TIMEOUT | 30000 | 自动锁屏时间 ms |
| BATTERY_LOW_THRESHOLD | 10 | 低电量阈值% |
| ANIMATION_FRAME_RATE | 60 | 动画帧率 |
| TOUCH_DEBOUNCE_MS | 50 | 触摸去抖动 ms |
| LED_PWM_FREQ_HZ | 5000 | LED PWM 频率 Hz |

---

### 14.4 资源文件清单

#### 14.4.1 字体资源

| 文件名 | 字号 | 用途 |
|--------|------|------|
| maison_neue_book_8.c | 8px | 最小提示文字 |
| maison_neue_book_12.c | 12px | 小图标标签 |
| maison_neue_book_16.c | 16px | 正文文字 |
| maison_neue_book_24.c | 24px | 标题 |
| maison_neue_book_36.c | 36px | 时钟数字 |
| maison_neue_book_48.c | 48px | 最大显示 |

#### 14.4.2 图片资源

| 类别 | 数量 | 位置 |
|------|------|------|
| 状态栏图标 | 20+ | `assets/phone/images/` |
| 导航栏图标 | 5+ | `assets/phone/images/` |
| 应用图标 | 15+ | `apps/*/assets/` |
| 设置图标 | 10+ | `apps/settings/assets/` |
| 快捷设置图标 | 15+ | `assets/speaker/images/` |

#### 14.4.3 动画资源

| 类别 | 数量 | 位置 |
|------|------|------|
| 表情动画 | 10+ | `docs/_static/assets/animations/emotion/` |
| 图标动画 | 15+ | `docs/_static/assets/animations/icon/` |
| 启动动画 | 1 | `docs/_static/assets/animations/boot/` |

---

### 14.5 项目目录结构

```
esp-brookesia/
├── agent/                      # AI Agent
│   ├── brookesia_agent_coze/   # 豆包 Agent
│   ├── brookesia_agent_openai/ # OpenAI Agent
│   └── brookesia_agent_manager/# Agent 管理
├── apps/                       # 应用程序
│   ├── brookesia_app_settings/ # 设置应用
│   ├── brookesia_app_timer/    # 时钟应用
│   ├── brookesia_app_ai_profile/# AI 配置
│   ├── brookesia_app_usbd_ncm/ # USB 网络
│   ├── brookesia_app_calculator/# 计算器
│   ├── brookesia_app_game_2048/# 2048 游戏
│   ├── brookesia_app_pos/      # POS 演示
│   └── brookesia_app_squareline_demo/
├── core/                       # 核心框架
│   └── brookesia_core/
├── expression/                 # 表情动画
│   └── brookesia_expression_emote/
├── products/                   # 产品
│   ├── speaker/                # 音箱产品
│   └── phone/                  # 手机产品
├── service/                    # 系统服务
│   ├── brookesia_service_manager/
│   ├── brookesia_service_nvs/
│   ├── brookesia_service_wifi/
│   ├── brookesia_service_audio/
│   ├── brookesia_service_sntp/
│   └── brookesia_service_helper/
├── utils/                      # 工具库
│   └── brookesia_lib_utils/
├── examples/                   # 示例
│   └── service_console/
├── docs/                       # 文档
├── README.md
└── README_CN.md
```

---

**文档结束**

---

*本需求文档由需求设计组编制，用于指导 ESP-Brookesia 项目的开发和测试工作。*

*如有疑问或需要变更，请联系项目负责人。*
