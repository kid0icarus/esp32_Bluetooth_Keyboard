//the wifi code 
// code form waveshare esp-idf tutorials section 8 

#include "wifi.hpp"

#include <stdio.h>
#include "string.h"

#include "esp_wifi.h"
#include "esp_log.h"

#define ESP_WIFI_SSID "fuck_of"
#define ESP_WIFI_PASS "12345678"
#define ESP_WIFI_CHANNEL 1
#define MAX_STA_CONN 2

static const char *TAG = "wifi";

static void wifi_event_handler(void *arg, esp_event_base_t event_base, int32_t event_id, void *event_data){
    printf("Event nr: %ld!\n", event_id);
}

void wifi_init_softap(){
    esp_netif_init();
    esp_event_loop_create_default();
    esp_netif_create_default_wifi_ap();
    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
    esp_wifi_init(&cfg);
    esp_event_handler_instance_register(WIFI_EVENT,ESP_EVENT_ANY_ID,&wifi_event_handler,NULL,NULL);

    wifi_config_t wifi_config = {};

    strcpy((char *)wifi_config.ap.ssid, ESP_WIFI_SSID);
    wifi_config.ap.ssid_len = strlen(ESP_WIFI_SSID);

    strcpy((char *)wifi_config.ap.password, ESP_WIFI_PASS);

    wifi_config.ap.channel = ESP_WIFI_CHANNEL;
    wifi_config.ap.max_connection = MAX_STA_CONN;
    wifi_config.ap.authmode = WIFI_AUTH_WPA2_PSK;

    wifi_config.ap.pmf_cfg.required = true;

    esp_wifi_set_mode(WIFI_MODE_AP);
    esp_wifi_set_config(WIFI_IF_AP, &wifi_config);
    esp_wifi_start();
}