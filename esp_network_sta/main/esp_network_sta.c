#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "nvs_module.h"
#include "wifi_module.h"
#include "http_client_module.h"
static const char *TAG = "Main";
static const int delay_sec =5;
 const TickType_t xDelay = delay_sec*1000 / portTICK_PERIOD_MS;
bool should_disconnect=false;
extern bool ap_connected;
void app_main(void)
{
nvs_driver_init();
wifi_driver_init();
 while(1){
    http_client_driver_init();
    vTaskDelay(xDelay);
 }
}
