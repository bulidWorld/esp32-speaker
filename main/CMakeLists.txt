idf_component_register(
    SRCS
        "main.c"
        "battery_manager.c"
        "display_manager.c"
        "system_monitor.c"
        "ui_battery_widget.c"
        "ui_system_info_widget.c"
    INCLUDE_DIRS "."
    REQUIRES
        nvs_flash
        driver
        esp_timer
        esp32_s3_touch_amoled_2_16
)
