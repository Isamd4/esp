# Display LVGL

Drives an 800×480 RGB parallel display with touch on an ESP32-S3 using
[LVGL 9](https://lvgl.io/). It currently runs LVGL's benchmark demo.

| Setting | Value |
| --- | --- |
| Chip | ESP32-S3, 16 MB flash, PSRAM enabled |
| Display | 800×480, RGB565 over a 16-bit parallel bus, 16 MHz pixel clock |
| Backlight | LEDC PWM on GPIO 42 (10-bit, minimum 20 %) |
| Touch | ILI2130 over I²C (drivers for GT911 and FT5446 are included too) |
| Sensor I²C bus | SDA = GPIO 11, SCL = GPIO 12 |
| Partitions | [`part_table.csv`](part_table.csv): NVS, two 5 MB OTA slots, 5 MB storage |

## How it fits together

```mermaid
graph TD
    M[main.c] --> P[init_rgb_panel<br/>lcd_rgb.c]
    M --> L[init_lvgl_set<br/>lvgl_set.c]
    M --> T[init_touch_initial<br/>touch_ili2130.c]
    L -->|flush_cb → esp_lcd_panel_draw_bitmap| P
    L -->|2 ms esp_timer → lv_tick_inc| L
    T -->|touchscreen_read| I[LVGL pointer input]
    M -->|lv_timer_handler every 10 ms| D[lv_demo_benchmark]
```

| Folder | Contents |
| --- | --- |
| `main/include/defines.h` | Resolution, pixel clock and RGB pin map |
| `main/src/interface/lcd_rgb.c` | RGB panel setup and backlight PWM |
| `main/src/ui/lvgl_set.c` | LVGL init, two full-screen draw buffers (partial render mode), flush callback, tick timer |
| `main/src/ui/screens/` | `home_screen` placeholder (a red full-screen panel, not used yet) |
| `main/src/interface/sensors_master.c` | Shared I²C master bus (new `driver/i2c_master.h` API) |
| `main/src/interface/sensors/` | SHT41 temperature/humidity driver and the touch controller drivers |

## Build & run

LVGL (`lvgl/lvgl >= 9.4.0`) and `espressif/esp_lcd_touch_gt911` come from the
IDF Component Manager (see [`main/idf_component.yml`](main/idf_component.yml)),
so the first build downloads them. LVGL is configured through `menuconfig`
(`CONFIG_LV_CONF_SKIP=y`), not an `lv_conf.h`.

```bash
idf.py build
idf.py -p /dev/ttyUSB0 flash monitor
```

To show something other than the benchmark, swap `lv_demo_benchmark()` in
[`main.c`](main/main.c) for your own screen, for example `home_screen_init()`.

## Known issues

- The SHT41 driver works (it prints temperature and humidity once from
  `init_sht41`) but `main.c` never calls it.
- `init_lvgl_set` takes `disp` by value, so the global `disp` in `main.c`
  stays `NULL`.
