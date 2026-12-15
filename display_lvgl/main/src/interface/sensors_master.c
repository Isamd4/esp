#include "sensors_master.h"
#include "driver/i2c_master.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static const char *TAG = "SENSORS MASTER";
bool master_initialised = false;
i2c_master_bus_config_t master_config={
    .i2c_port =MASTER_I2C_PORT,
    .sda_io_num = SDA_IO,
    .scl_io_num = SCL_IO,
    .clk_source = I2C_CLK_SRC_DEFAULT,
    .glitch_ignore_cnt = 7,
    .flags.enable_internal_pullup = false
};
i2c_master_bus_handle_t master_handler;
void init_sensors_master(){
  ESP_ERROR_CHECK(i2c_new_master_bus(&master_config,&master_handler));
  master_initialised = true;
  ESP_LOGI(TAG, "Initialized: %s",master_initialised?"true":"else");
}