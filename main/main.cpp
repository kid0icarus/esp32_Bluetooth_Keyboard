#include <cstdio>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "esp_err.h"
#include "nvs_flash.h"

#include "wifi.hpp"
#include "website.hpp"

#include "BluetoothKeyboard.hpp"

extern "C" void app_main()
{
    ESP_ERROR_CHECK(nvs_flash_init());

    printf("Startup\n");

    wifi_init_softap();
    start_webserver();

    BluetoothKeyboard keyboard;
    keyboard.init();

    while (true)
    {
        if (keyboard.isConnected())
        {
            keyboard.sendKey(0x04); // A
        }

        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}