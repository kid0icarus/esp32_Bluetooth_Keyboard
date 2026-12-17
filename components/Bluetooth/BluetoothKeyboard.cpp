#include "BluetoothKeyboard.hpp"

#include "esp_err.h"
#include "esp_log.h"
#include "esp_bt.h"
#include "esp_bt_main.h"
#include "esp_gap_ble_api.h"

static const char *TAG = "BluetoothKeyboard";

static esp_ble_adv_params_t adv_params = {
    .adv_int_min = 0x20,
    .adv_int_max = 0x40,
    .adv_type = ADV_TYPE_IND,
    .own_addr_type = BLE_ADDR_TYPE_PUBLIC,
    .channel_map = ADV_CHNL_ALL,
    .adv_filter_policy = ADV_FILTER_ALLOW_SCAN_ANY_CON_ANY,
};

static uint8_t adv_data[] = {
    // Bluetooth flags
    0x02, 0x01, 0x06,

    // HID Service UUID (0x1812)
    0x03, 0x03, 0x12, 0x18,

    // Keyboard appearance (0x03C1)
    0x03, 0x19, 0xC1, 0x03,

    // Bluetooth name: dont mind me
    0x0E, 0x09,
    'd', 'o', 'n', ' ', 't', ' ',
    'm', 'i', 'n', 'd', ' ',
    'm', 'e'
};

static void gap_callback(
    esp_gap_ble_cb_event_t event,
    esp_ble_gap_cb_param_t *param)
{
    switch (event)
    {
        case ESP_GAP_BLE_ADV_DATA_RAW_SET_COMPLETE_EVT:
            ESP_ERROR_CHECK(esp_ble_gap_start_advertising(&adv_params));
            break;

        case ESP_GAP_BLE_ADV_START_COMPLETE_EVT:
            ESP_LOGI(TAG, "Bluetooth advertising gestart");
            break;

        default:
            break;
    }
}

void BluetoothKeyboard::init()
{
    ESP_LOGI(TAG, "Bluetooth starten");

    ESP_ERROR_CHECK(
        esp_bt_controller_mem_release(ESP_BT_MODE_CLASSIC_BT)
    );

    esp_bt_controller_config_t bt_cfg =
        BT_CONTROLLER_INIT_CONFIG_DEFAULT();

    ESP_ERROR_CHECK(esp_bt_controller_init(&bt_cfg));
    ESP_ERROR_CHECK(esp_bt_controller_enable(ESP_BT_MODE_BLE));

    ESP_ERROR_CHECK(esp_bluedroid_init());
    ESP_ERROR_CHECK(esp_bluedroid_enable());

    ESP_ERROR_CHECK(esp_ble_gap_register_callback(gap_callback));

    ESP_ERROR_CHECK(
        esp_ble_gap_set_device_name("dont mind me")
    );

    ESP_ERROR_CHECK(
        esp_ble_gap_config_adv_data_raw(
            adv_data,
            sizeof(adv_data)
        )
    );

    ESP_LOGI(TAG, "Bluetooth initialisatie voltooid");
}

bool BluetoothKeyboard::isConnected()
{
    // TODO: Bijwerken vanuit BLE HID-connectiecallback.
    return false;
}

void BluetoothKeyboard::sendKey(uint8_t key)
{
    // TODO: HID keyboard input report versturen.
    (void)key;
}

void BluetoothKeyboard::sendKeyWithModifier(
    uint8_t key,
    uint8_t modifier)
{
    // TODO: HID keyboard input report met modifier versturen.
    (void)key;
    (void)modifier;
}
