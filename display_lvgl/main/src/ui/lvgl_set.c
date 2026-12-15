#include "lvgl_set.h"
#include "defines.h"
#include "home_screen.h"
#include "esp_lcd_panel_ops.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#define PARTIAL_RENDER
static const char *TAG = "LVGL_SET";
static void example_increase_lvgl_tick(void *arg)
{    
    //printf("tick increase!\n");
    lv_tick_inc(2);
}
void flush_cb(lv_display_t * disp, const lv_area_t * area, uint8_t * px_buf)
{
    /* Show the rendered image on the display */
    esp_lcd_panel_handle_t panel_handle =(esp_lcd_panel_handle_t) lv_display_get_user_data(disp);
    int offsetx1 = area->x1;
    int offsetx2 = area->x2;
    int offsety1 = area->y1;
    int offsety2 = area->y2;
    // because SPI LCD is big-endian, we need to swap the RGB bytes order
    // lv_draw_sw_rgb565_swap(px_buf, (offsetx2 + 1 - offsetx1) * (offsety2 + 1 - offsety1));
    // copy a buffer's content to a specific area of the display
    esp_lcd_panel_draw_bitmap(panel_handle, offsetx1, offsety1, offsetx2 + 1, offsety2 + 1, px_buf);


    /* Indicate that the buffer is available.
     * If DMA were used, call in the DMA complete interrupt. */
    lv_display_flush_ready(disp);
}
void init_lvgl_set(lv_display_t *disp,esp_lcd_panel_handle_t *panel_handle){
        /***  LVGL SETUP ****/
    /***REference https://docs.lvgl.io/master/getting_started/learn_the_basics.html#overview ****/
    lv_init();
#ifdef PARTIAL_RENDER
    void * buf3 = heap_caps_malloc(LCD_H_RES * LCD_V_RES * 2, MALLOC_CAP_DEFAULT);
    void * buf4 = heap_caps_malloc(LCD_H_RES * LCD_V_RES * 2, MALLOC_CAP_DEFAULT);
#else
    void *buf1 = NULL;
    void *buf2 = NULL;
    esp_lcd_rgb_panel_get_frame_buffer(panel_handle,2,&buf1,&buf2);
#endif
   disp= lv_display_create(LCD_H_RES,LCD_V_RES);
   lv_display_set_user_data(disp,*panel_handle);
   lv_display_set_flush_cb(disp,flush_cb);

#ifdef PARTIAL_RENDER
    lv_display_set_buffers(disp,buf3,buf4, LCD_H_RES * LCD_V_RES * 2, LV_DISPLAY_RENDER_MODE_PARTIAL);
#else
    lv_display_set_buffers(disp,buf1,buf2, LCD_H_RES * LCD_V_RES * 2, LV_DISPLAY_RENDER_MODE_DIRECT);
#endif  
    
    ESP_LOGI(TAG, "Install LVGL tick timer");
    const esp_timer_create_args_t lvgl_tick_timer_args = {
        .callback = &example_increase_lvgl_tick,
        .name = "lvgl_tick"
    };
    esp_timer_handle_t lvgl_tick_timer = NULL;
    ESP_ERROR_CHECK(esp_timer_create(&lvgl_tick_timer_args, &lvgl_tick_timer));
    ESP_ERROR_CHECK(esp_timer_start_periodic(lvgl_tick_timer, 2 * 1000));
    
    // lv_obj_t * test_image = lv_obj_create(lv_screen_active());
    // lv_obj_set_style_bg_color(test_image, lv_color_make(0,0,0),0);
    // lv_obj_set_size(test_image,LCD_H_RES,LCD_V_RES);
    // lv_obj_t* label = lv_label_create(test_image);
    // lv_label_set_text(label,"Hi from Isa");
    
    adjust_backlight(100);   

}