#include <stdio.h>
#include <string.h>
#include <esp_event_base.h>
#include <esp_log.h>
#include <mqtt_client.h>
#include <driver/gpio.h>
#include <soc/gpio_num.h>
#include <esp_rom_sys.h>
#include <nvs_flash.h>

#include "MQTT_Subscriber_ESP32.h"

static const char *TAG = "MQTT_SUBSCRIBER";

static void mqtt_event_handler(void *handler_args, esp_event_base_t base, int32_t event_id, void *event_data);

void led_on() {
    gpio_set_level(LED_PIN, HIGH);
}

void led_off() {
    gpio_set_level(LED_PIN, LOW);
}

void mqtt_app_start() {

    esp_mqtt_client_config_t mqttConfig = {
//            .broker.address.uri = MQTT_BROKER_URI, // mosquito broker address
            .broker.address.uri = "mqtt://192.168.1.107"
    };

    esp_mqtt_client_handle_t clientHandle = esp_mqtt_client_init(&mqttConfig);
    esp_mqtt_client_register_event(clientHandle, ESP_EVENT_ANY_ID, mqtt_event_handler, NULL);
    esp_mqtt_client_start(clientHandle);
}


static void mqtt_event_handler(void *handler_args, esp_event_base_t base, int32_t event_id, void *event_data) {
    ESP_LOGD(TAG, "Event dispatched from event loop base=%s, event_id=%d", base, event_id);

    esp_mqtt_event_handle_t eventHandle = event_data;
    esp_mqtt_client_handle_t clientHandle = eventHandle->client;

    switch ((esp_mqtt_event_id_t) event_id) {

        case MQTT_EVENT_BEFORE_CONNECT:
            ESP_LOGI(TAG, "MQTT_EVENT_BEFORE_CONNECT, about to connect to the broker...");
            break;
        case MQTT_EVENT_CONNECTED:
            ESP_LOGI(TAG, "MQTT_EVENT_CONNECTED");

            esp_mqtt_client_subscribe(clientHandle, "/topic/esp/device_control", 0);
            ESP_LOGI(TAG, "Subscribed to /topic/esp/device_control");
            break;
        case MQTT_EVENT_DISCONNECTED:
            ESP_LOGI(TAG, "MQTT_EVENT_DISCONNECTED");
            break;
        case MQTT_EVENT_SUBSCRIBED:
            ESP_LOGI(TAG, "MQTT_EVENT_SUBSCRIBED, msg_id=%d", eventHandle->msg_id);
            break;
        case MQTT_EVENT_UNSUBSCRIBED:
            ESP_LOGI(TAG, "MQTT_EVENT_UNSUBSCRIBED, msg_id=%d", eventHandle->msg_id);
            break;
        case MQTT_EVENT_PUBLISHED:
            ESP_LOGI(TAG, "MQTT_EVENT_PUBLISHED, msg_id=%d", eventHandle->msg_id);
            break;
        case MQTT_EVENT_DATA:
            ESP_LOGI(TAG, "MQTT_EVENT_DATA");
            printf("Received data:\r\n topic=%.*s\r\n data=%.*s\r\n",
                   eventHandle->topic_len, eventHandle->topic,
                   eventHandle->data_len, eventHandle->data);

            if (strncmp(eventHandle->data, "ON", eventHandle->data_len) == 0) {
                led_on();
            } else if (strncmp(eventHandle->data, "OFF", eventHandle->data_len) == 0) {
                led_off();
            }
            break;
        case MQTT_EVENT_ERROR:
            ESP_LOGE(TAG, "MQTT_EVENT_ERROR");
            break;
        default:
            ESP_LOGW(TAG, "Unhandled event id: %d", event_id);
            break;
    }

}



