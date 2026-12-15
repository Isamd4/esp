#include "wifi_module.h"
#include "esp_netif.h"
#include "esp_wifi.h"
#include "esp_log.h"
static const char *TAG ="WIFI_DRIVER";
extern bool should_disconnect;
bool ap_connected = false;
esp_event_handler_instance_t any_id;
esp_event_handler_instance_t any_ip;
static void event_handler(void *args, esp_event_base_t event_base, int32_t event_id, void *event_data ){
    if(event_base == WIFI_EVENT && event_id == WIFI_EVENT_STA_START){
        esp_wifi_connect();
    }
    else if(event_base == WIFI_EVENT && event_id == WIFI_EVENT_STA_DISCONNECTED){
        ap_connected =false;
        ESP_LOGE(TAG, "SSID ODER PASSWORD IST FALSCH");
        if(should_disconnect==false){
            esp_wifi_connect();
        }
    }
    if(event_base == IP_EVENT && event_id == IP_EVENT_STA_GOT_IP){
        ip_event_got_ip_t* event = (ip_event_got_ip_t*) event_data;
        ESP_LOGI(TAG, "got ip:" IPSTR, IP2STR(&event->ip_info.ip));
        ap_connected = true;
    }
}
void wifi_driver_init(){
    ESP_ERROR_CHECK(esp_netif_init());
    ESP_ERROR_CHECK(esp_event_loop_create_default());
    esp_event_handler_instance_register(WIFI_EVENT,ESP_EVENT_ANY_ID,&event_handler,NULL,&any_id);
    esp_event_handler_instance_register(IP_EVENT,IP_EVENT_STA_GOT_IP,&event_handler,NULL,&any_ip);

    esp_netif_create_default_wifi_sta();
    
    wifi_init_config_t wifi_init_config = WIFI_INIT_CONFIG_DEFAULT();
    ESP_ERROR_CHECK(esp_wifi_init(&wifi_init_config));
    wifi_config_t wifi_config ={.sta={.ssid="*******",.password="*******"}};
    ESP_ERROR_CHECK(esp_wifi_set_config(WIFI_IF_STA,&wifi_config));
    ESP_ERROR_CHECK(esp_wifi_start());
}