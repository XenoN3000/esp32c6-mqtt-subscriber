//
// Created by hosein nahari on 8/11/25.
//

#include <string.h>
#include <esp_event_base.h>
#include <esp_log.h>
#include <mqtt_client.h>
#include <esp_rom_sys.h>
#include <nvs_flash.h>
#include <driver/gpio.h>

#include "main.h"
#include "gpio_config.h"
#include "WIFI_Handle.h"
#include "MQTT_Subscriber_ESP32.h"


const char *TAG = "MAIN_APP";

extern EventGroupHandle_t s_wifi_event_group;


void app_main(void) {

    // Initialize GPIO
    GPIO_INIT();

    esp_err_t ret = nvs_flash_init();

    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        // NVS partition was truncated and needs to be erased
        ESP_ERROR_CHECK(nvs_flash_erase());
        ret = nvs_flash_init();
    }
    ESP_ERROR_CHECK(ret);

    // Initialize Wi-Fi
    ESP_LOGI(TAG, "ESP_WIFI_MODE_STA Starting WI-Fi connection...");
    wifi_init_sta();


    // Start the MQTT client after Wi-Fi connection is established
    if (xEventGroupGetBits(s_wifi_event_group) & WIFI_CONNECTED_BIT) {
        ESP_LOGI(TAG, "Connected to Wi-Fi, Starting MQTT client...");
        mqtt_app_start();
    } else {
        ESP_LOGE(TAG, "Failed to connect to Wi-Fi, cannot start MQTT client.");
    }

}


void led_on() {
    gpio_set_level(LED_PIN, HIGH);
}

void led_off() {
    gpio_set_level(LED_PIN, LOW);
}

void MqttConfiguration(esp_mqtt_client_config_t *mqttConfig) {
    *mqttConfig = (esp_mqtt_client_config_t) {
            .broker ={
                    .address= {
                            .uri = MQTT_BROKER_URI,
                            .port = MQTT_BROKER_PORT,
                    }
            }
    };
}

void OnNewEventData(esp_mqtt_event_handle_t eventHandle, esp_mqtt_client_handle_t clientHandle) {
    printf("Received data:\r\n topic=%.*s\r\n data=%.*s\r\n",
           eventHandle->topic_len, eventHandle->topic,
           eventHandle->data_len, eventHandle->data);

    if (strncmp(eventHandle->data, "ON", eventHandle->data_len) == 0) {
        led_on();
    } else if (strncmp(eventHandle->data, "OFF", eventHandle->data_len) == 0) {
        led_off();
    }
}


void OnMQTTDeviceConnected(esp_mqtt_event_handle_t eventHandle, esp_mqtt_client_handle_t clientHandle) {

    esp_mqtt_client_subscribe(clientHandle, "/topic/esp/device_control", 0);
    ESP_LOGI(TAG, "Subscribed to /topic/esp/device_control");

}
