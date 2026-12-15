#include "lcd_rgb.h"

static const char * TAG = "LCD_RGB";
void adjust_backlight(int duty){
    //printf("set backlight to %d\n", duty);
    uint8_t current_backlight_lvl=0;
    if(duty!= current_backlight_lvl){

    //printf("called %d\n", duty);
    if(duty<20)duty = 20;
    int new_duty = (duty * 1024.0) / 100;
    ESP_ERROR_CHECK(ledc_set_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0, new_duty));
    ESP_ERROR_CHECK(ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0));
    current_backlight_lvl = duty;
    }
}

void set_backlight(){
    ledc_timer_config_t ledc_timer = {
        .speed_mode       = LEDC_LOW_SPEED_MODE,
        .duty_resolution  = LEDC_TIMER_10_BIT ,
        .timer_num        = LEDC_TIMER_0,
        .freq_hz          = 60000,  // Set output frequency at 4 kHz
        .clk_cfg          = LEDC_AUTO_CLK,
        .deconfigure = false
    };
    ESP_ERROR_CHECK(ledc_timer_config(&ledc_timer));

    // Prepare and then apply the LEDC PWM channel configuration
    ledc_channel_config_t ledc_channel = {
        .speed_mode     = LEDC_LOW_SPEED_MODE,
        .channel        = LEDC_CHANNEL_0,
        .timer_sel      = LEDC_TIMER_0,
        .intr_type      = LEDC_INTR_DISABLE,
        .gpio_num       = PIN_NUM_BK_LIGHT,
        .duty           = 1000, // Set duty to 0%
        .hpoint         = 0,
    };
    ESP_ERROR_CHECK(ledc_channel_config(&ledc_channel));
    adjust_backlight(100);
        
}

void init_rgb_panel(esp_lcd_panel_handle_t * panel_handle){    
 
 esp_lcd_rgb_panel_config_t panel_config = {
                .data_width = 16, // RGB565 in parallel mode, thus 16bit in width
                .num_fbs = 1,       
                .clk_src = LCD_CLK_SRC_DEFAULT,
                .disp_gpio_num = PIN_NUM_DISP_EN,
                .pclk_gpio_num = PIN_NUM_PCLK,
                .vsync_gpio_num = PIN_NUM_VSYNC,
                .hsync_gpio_num = PIN_NUM_HSYNC,
                .de_gpio_num = PIN_NUM_DE,
                .data_gpio_nums = {     

                PIN_NUM_DATA11, //RED
                PIN_NUM_DATA12,
                PIN_NUM_DATA13,
                PIN_NUM_DATA14,
                PIN_NUM_DATA15,                                              

                PIN_NUM_DATA5, //Green
                PIN_NUM_DATA6,
                PIN_NUM_DATA7,
                PIN_NUM_DATA8,
                PIN_NUM_DATA9,
                PIN_NUM_DATA10,

                PIN_NUM_DATA0, //Blue
                PIN_NUM_DATA1,
                PIN_NUM_DATA2,
                PIN_NUM_DATA3,
                PIN_NUM_DATA4,                 
                },
                .timings = {
                .pclk_hz = LCD_PIXEL_CLOCK_HZ,
                .h_res = LCD_H_RES,
                .v_res = LCD_V_RES,
                // The following parameters should refer to LCD spec
                .hsync_back_porch = 8,
                .hsync_front_porch = 8,
                .hsync_pulse_width = 4,
                .vsync_back_porch = 8,
                .vsync_front_porch = 8,
                .vsync_pulse_width = 4,                
                .flags.pclk_active_neg = true,                
                },
                .flags.fb_in_psram = true, // allocate frame buffer in PSRAM                
                
        };   
            
        ESP_ERROR_CHECK(esp_lcd_new_rgb_panel(&panel_config, panel_handle));   
           
        set_backlight();
        ESP_ERROR_CHECK(esp_lcd_panel_reset(*panel_handle));
        ESP_ERROR_CHECK(esp_lcd_panel_init(*panel_handle));
   
}