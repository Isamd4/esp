#ifndef LVGL_SET_
#define LVGL_SET_
#include "lvgl.h"
#include "esp_lcd_panel_rgb.h"
#include "lcd_rgb.h"
#include "esp_timer.h"
void flush_cb(lv_display_t * disp, const lv_area_t * area, uint8_t * px_buf);
void init_lvgl_set(lv_display_t * disp,esp_lcd_panel_handle_t *panel_handle);
#endif