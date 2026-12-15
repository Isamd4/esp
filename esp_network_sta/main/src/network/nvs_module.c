#include "nvs_module.h"
#include "nvs_flash.h"
#include "esp_log.h"
#include "esp_err.h"

static const char *TAG = "NVS_DRIVER";
void nvs_driver_init(){
    esp_err_t ret = nvs_flash_init();

    if(ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND){
        ESP_ERROR_CHECK(nvs_flash_erase());
        ret = nvs_flash_init();
    }
    ESP_ERROR_CHECK(ret);
    ESP_LOGI(TAG,"NVS INIT SUCCESSFUL");

}