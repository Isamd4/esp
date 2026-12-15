#include "home_screen.h"
#include "lvgl.h"
#include "defines.h"
void home_screen_init(){
 
    lv_obj_t * test_image = lv_obj_create(lv_screen_active());
    lv_obj_set_style_bg_color(test_image, lv_color_make(255,0,0),0);
    lv_obj_set_size(test_image,LCD_H_RES,LCD_V_RES);
}

