#include <stdio.h>
#include "esp_log.h"
#include "driver/i2c.h"
#include "esp_err.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"


#define I2C_TIMEOUT 1000
#define DELAY_MS 1000
#define MPU_ADDRESS 0x68
static const char *TAG = "main";
uint8_t rx_buffer[1024];
esp_err_t mpu_init(){
    i2c_config_t mpu_config ={
        .mode = I2C_MODE_MASTER,
        .sda_io_num=21,
        .sda_pullup_en= GPIO_PULLUP_ENABLE,
        .scl_io_num=22,
        .scl_pullup_en= GPIO_PULLUP_ENABLE,
        .master.clk_speed= 400000
    };
    i2c_param_config(I2C_NUM_0,&mpu_config);
    return i2c_driver_install(I2C_NUM_0,I2C_MODE_MASTER,0,0,0);
}
void app_main(void)
{
 if(mpu_init() == ESP_OK){
    i2c_master_read_from_device(I2C_NUM_0,MPU_ADDRESS,rx_buffer,1024,I2C_TIMEOUT/portTICK_PERIOD_MS);
    ESP_LOG_BUFFER_HEX(TAG,rx_buffer,1024);
    vTaskDelay(DELAY_MS/portTICK_PERIOD_MS);
 }
 else{
    ESP_LOGE(TAG,"RED FLAG");
 }
 
}
