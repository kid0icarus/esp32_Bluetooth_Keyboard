#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_err.h"
#include "nvs_flash.h"
#include "wifi.hpp"
#include "website.hpp"


extern "C" void app_main(){
    //startup
    ESP_ERROR_CHECK(nvs_flash_init());



    printf("starup");
    wifi_init_softap();
    start_webserver();
    while(1){
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}