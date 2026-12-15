#ifndef LCD_RGB_H_
#define LCD_RGB_H_
#include "defines.h"
#include "esp_lcd_panel_rgb.h"
#include "driver/gpio.h"
#include "driver/ledc.h"
#include "esp_lcd_panel_ops.h"
void init_rgb_panel(esp_lcd_panel_handle_t * panel_handle);
void adjust_backlight(int duty);
void set_backlight();
#endif
