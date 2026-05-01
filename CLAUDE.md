# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## 项目概述
ESP-Brookesia 是一个面向 AIoT 设备的人机交互 (HMI) 开发框架，基于 ESP-IDF 开发体系。当前项目是 `esp-speaker-advanced`，基于 ESP32-S3-Touch-AMOLED-2.16 开发板。这个项目定义了一系列的功能
- 已实现，正在开发的功能记录在 @docs/项目功能.md 文件中


## 开发命令，架构规范
代码规范，目录规范记录在 @docs/项目架构.md 文件中

### 基础命令

```bash
# 设置目标芯片
idf.py set-target esp32s3

# 配置项目 (menuconfig)
idf.py menuconfig

# 编译项目
idf.py build

# 烧录到开发板 (替换 PORT 为实际串口号)
idf.py -p /dev/ttyUSB0 flash

# 查看串口输出
idf.py -p /dev/ttyUSB0 monitor

# 一键烧录监控
idf.py -p PORT flash monitor

# 清理构建
idf.py fullclean
```


## 硬件配置
芯片引脚定义记录在 @docs/芯片引脚定义.md 文件中

## 相关项目
相关示例项目位于： @./docs/项目示例.md 文件当中。写代码前，引用组件前，先参考示例项目。看看示例项目怎么做的

## 开发环境
- **开发框架**: ESP-IDF v5.0+
- **目标芯片**: ESP32-S3
- **图形库**: LVGL v9
- **编译器**: xtensa-esp32-elf-gcc
- **操作系统**: FreeRTOS

## 注意事项
1. 写功能前先看示例功能
2. 多加一些日志，以辅助后续功能出问题可以进行调试定位
3. 芯片引脚定义参考 @docs/芯片引脚定义.md ，写到sdk.defaults中