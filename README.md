# ESP32 Learning & Projects

![C](https://img.shields.io/badge/C-ESP--IDF%205.4-A8B9CC?logo=c&logoColor=white)
![Platform](https://img.shields.io/badge/platform-ESP32%20%7C%20ESP32--S3-E7352C?logo=espressif&logoColor=white)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](LICENSE)

A collection of ESP32 firmware projects I wrote while learning embedded C with
Espressif's ESP-IDF: talking to a sensor over raw I²C, connecting to Wi-Fi and
making HTTP requests, and driving an 800×480 RGB touchscreen with LVGL. They
are learning exercises, not production code, so feel free to read, copy, and
adapt them.

## Contents

| Folder | Chip | Topic | Concepts |
| --- | --- | --- | --- |
| [`mpu6050/`](mpu6050/) | ESP32 | First I²C read from an MPU6050 IMU | legacy `driver/i2c.h`, `i2c_master_read_from_device`, hex dumps |
| [`esp_network_sta/`](esp_network_sta/) | ESP32 | Wi-Fi station + HTTP client | NVS, `esp_netif`, Wi-Fi/IP event handlers, auto-reconnect, `esp_http_client` |
| [`display_lvgl/`](display_lvgl/) | ESP32-S3 | RGB touchscreen with LVGL 9 | `esp_lcd` RGB panel, LEDC backlight PWM, LVGL display/input drivers, new `i2c_master` API, touch controllers, SHT41 sensor |

```
.
├── mpu6050/
│   └── main/mpu6050.c              # init I²C, read raw bytes from 0x68
├── esp_network_sta/
│   └── main/
│       ├── esp_network_sta.c       # NVS → Wi-Fi → HTTP GET every 5 s
│       └── src/network/            # nvs, wifi and http_client modules
└── display_lvgl/
    ├── part_table.csv              # 16 MB flash: two 5 MB OTA slots + 5 MB storage
    └── main/
        ├── main.c                  # panel → LVGL → touch → benchmark demo
        ├── include/defines.h       # resolution and RGB pin map
        └── src/
            ├── ui/                 # LVGL setup, flush callback, screens
            └── interface/          # RGB panel, backlight, I²C bus, sensors, touch
```

## Highlights

The projects build on each other. Every one starts in `app_main`, and the
display project wires its pieces together like this:

```mermaid
graph LR
    RGB[RGB panel<br/>esp_lcd] --> LV[LVGL display<br/>flush_cb]
    T[esp_timer 2 ms] -->|lv_tick_inc| LV
    TP[ILI2130 touch<br/>I²C] -->|read_cb| LV
    LV -->|lv_timer_handler<br/>every 10 ms| D[Benchmark demo]
```

## Getting started

**Requirements:** [ESP-IDF](https://docs.espressif.com/projects/esp-idf/en/stable/esp32/get-started/)
v5.4 (the projects were built with v5.4.3) and an ESP32 or ESP32-S3 board.

```bash
git clone https://github.com/Isamd4/esp.git
cd esp/esp_network_sta
. $HOME/esp/esp-idf/export.sh   # wherever ESP-IDF is installed
idf.py build                    # target comes from the committed sdkconfig
idf.py -p /dev/ttyUSB0 flash monitor
```

`display_lvgl` pulls LVGL and the GT911 driver through the IDF Component
Manager, so its first build needs internet access. Each folder has its own
README with details.

## Configuration

| Project | What to set | Where |
| --- | --- | --- |
| `esp_network_sta` | Wi-Fi SSID and password (committed as `*******`) | [`main/src/network/wifi_module.c`](esp_network_sta/main/src/network/wifi_module.c) |
| `mpu6050` | SDA/SCL pins (GPIO 21/22) | [`main/mpu6050.c`](mpu6050/main/mpu6050.c) |
| `display_lvgl` | RGB, backlight and I²C pins for your panel | [`main/include/defines.h`](display_lvgl/main/include/defines.h), [`sensors_master.h`](display_lvgl/main/include/interface/sensors_master.h) |

## Contributing

Spotted a bug or have a cleaner solution? Issues and pull requests are welcome.

## License

Released under the [MIT License](LICENSE).
