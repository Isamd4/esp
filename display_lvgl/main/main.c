#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_timer.h"
#include "esp_log.h"
#include "esp_heap_caps.h"
#include "lvgl_set.h"
#include "lcd_rgb.h"
#include "defines.h"
#include "sht41.h"
#include "touch_ili2130.h"
#include "demos/lv_demos.h"

static const char * TAG ="MAIN";
esp_lcd_panel_handle_t panel_handle = NULL;

lv_disp_t *disp; 
lv_indev_t * touch_pad;
void init_indev(){
    touch_pad = lv_indev_create();
    lv_indev_set_type(touch_pad, LV_INDEV_TYPE_POINTER);
    lv_indev_set_read_cb(touch_pad,touchscreen_read);
}
void app_main(void)
{
    /*** LCD SETUP ***/
    init_rgb_panel(&panel_handle);
    init_lvgl_set(disp,&panel_handle);
    init_touch_initial();
    init_indev();
    lv_demo_benchmark();
    // // lv_demo_widgets_start_slideshow();


    while (1) {
        // raise the task priority of LVGL and/or reduce the handler period can improve the performance
        vTaskDelay(pdMS_TO_TICKS(10));
        // The task running lv_timer_handler should have lower priority than that running `lv_tick_inc`
        lv_timer_handler();
    }

  lv_deinit();
}
