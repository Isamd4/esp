idf_component_register(SRCS 
                    "main.c"
                    "./src/interface/lcd_rgb.c"
                    "./src/ui/lvgl_set.c"
                    "./src/ui/screens/home_screen.c"
                    "./src/interface/sensors/sht41.c"
                    "./src/interface/sensors_master.c"
                    "./src/interface/sensors/touch_ili2130.c"
                    "./src/interface/sensors/esp_lcd_touch_gt911.c"
                    "./src/interface/sensors/esp_lcd_touch_ft5446.c"
                    "./src/interface/sensors/esp_lcd_touch.c"
                    INCLUDE_DIRS "." "./include" "./include/ui"
                    "./include/net" 
                    "./include/interface"
                    "./include/ui/screens"
                    "./include/interface/sensors"
                    REQUIRES lvgl esp_timer driver esp_driver_ledc
                    )
