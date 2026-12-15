#ifndef TOUCH_ILI2130_H
#define TOUCH_ILI2130_H
/******* TOUCH ILI2130 ******/
/**
 * Protocol I2C
 * PIN_SDA PIN 19
 * PIN_SCL PIN 20
 * ADDRESS     0x44
 */
#define I2C_CLOCK_SPEED 320000

#define CONFIG_LCD_HRES 800
#define CONFIG_LCD_VRES 480
#define ILI2130_ADDRESS 0x41
#define GET_PANEL_INFO 0x20
#define GET_FIRMWARE_VERSION 0x40
#define GET_KERNEL_VERSION 0x61
#define MODE_CONTROL 0xF0
#define SET_CDC_INITIAL 0xF1
#define GET_CDC_DATA 0xF2
#define GET_SYSTEM_STATUS 0x80
#define ILI_RESET 0x60
#define GET_MODE_CHECK 0xC0
#define SET_AP_MODE 0xC1
#define GET_BL_MODE 0xC1
#define SET_BL_MODE 0xC2
#define SET_ROM_CODE 0xC3
#define SET_FLASH_ENABLED 0xCC
#define GET_AP_CRC 0xC7
#define GET_BLOCK_CRC 0xCD
#define SET_SLEEP 0x30
#define SET_WAKEUP 0x31

#include "lvgl.h"
void init_touch();
void init_touch_initial();
void touchscreen_read(lv_indev_t *drv, lv_indev_data_t *data);
#endif