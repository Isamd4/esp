#include "sht41.h"
#include "driver/i2c_master.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "sensors_master.h"
#define SH41_RX_BYTES 6
#define SH41_TX_BYTES 1
#define SH41_DIVISION_CONSTANT 65535
static const char *TAG= "SHT41";

extern i2c_master_bus_handle_t master_handler;
extern bool master_initialised;
i2c_device_config_t sht41_slave_config = {
    .device_address = SHT11_ADDRESS,
    .scl_speed_hz = 320000,
    .dev_addr_length = I2C_ADDR_BIT_LEN_7,

};
static i2c_master_dev_handle_t sht41_slave_handler;
void init_sht41(){
    
    if(!master_initialised){
        init_sensors_master();
    }
    ESP_ERROR_CHECK(i2c_master_bus_add_device(master_handler,&sht41_slave_config,&sht41_slave_handler));
    ESP_LOGI(TAG,"Hi INIT");
    uint8_t message[SH41_TX_BYTES] = {0xFD};
    uint8_t rx_buffer[SH41_RX_BYTES];

    ESP_ERROR_CHECK(i2c_master_transmit(sht41_slave_handler,message,SH41_TX_BYTES,500));
    vTaskDelay(1000/portTICK_PERIOD_MS);
    ESP_ERROR_CHECK(i2c_master_receive(sht41_slave_handler,rx_buffer,SH41_RX_BYTES,500));
    ESP_LOG_BUFFER_HEX(TAG,rx_buffer,SH41_RX_BYTES);
    int raw_temp_value = rx_buffer[0] * 256 + rx_buffer[1];
    int raw_humidity_value = rx_buffer[3] * 256 + rx_buffer[4];
    float temp_degree_value = -45 + 175 * ((float)raw_temp_value/SH41_DIVISION_CONSTANT);
    float humidity_value = -6 + 125 * ((float)raw_humidity_value/SH41_DIVISION_CONSTANT);
    if(humidity_value > 100){
        humidity_value = 100;
    }
    if(humidity_value < 0){
        humidity_value = 0;
    }
    ESP_LOGI(TAG, " TEMP Value: %lf",temp_degree_value);
    ESP_LOGI(TAG, " HUMIDITY Value: %lf",humidity_value);
    vTaskDelay(750/portTICK_PERIOD_MS);

    
}