#include <stdio.h>
#include <stdlib.h>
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


extern const uint8_t hivemq_ca_pem_start[] asm("_binary_hivemq_ca_pem_start");
extern const uint8_t hivemq_ca_pem_end[]   asm("_binary_hivemq_ca_pem_end");

static void mqtt_event_handler(void *handler_args, esp_event_base_t base, int32_t event_id, void *event_data);


void mqtt_app_start() {

    esp_mqtt_client_config_t mqttConfig;

    MqttConfiguration(&mqttConfig);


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
            OnMQTTBeforeDeviceConnected(eventHandle, clientHandle);
            break;
        case MQTT_EVENT_CONNECTED:
            ESP_LOGI(TAG, "MQTT_EVENT_CONNECTED");
            OnMQTTDeviceConnected(eventHandle, clientHandle);
            break;
        case MQTT_EVENT_DISCONNECTED:
            ESP_LOGI(TAG, "MQTT_EVENT_DISCONNECTED");
            OnMQTTDeviceDisconnected(eventHandle, clientHandle);
            break;
        case MQTT_EVENT_SUBSCRIBED:
            ESP_LOGI(TAG, "MQTT_EVENT_SUBSCRIBED, msg_id=%d", eventHandle->msg_id);
            OnSubscribeEvent(eventHandle, clientHandle);
            break;
        case MQTT_EVENT_UNSUBSCRIBED:
            ESP_LOGI(TAG, "MQTT_EVENT_UNSUBSCRIBED, msg_id=%d", eventHandle->msg_id);
            OnUnSubscribeEvent(eventHandle, clientHandle);
            break;
        case MQTT_EVENT_PUBLISHED:
            ESP_LOGI(TAG, "MQTT_EVENT_PUBLISHED, msg_id=%d", eventHandle->msg_id);
            OnPublishedEvent(eventHandle, clientHandle);
            break;
        case MQTT_EVENT_DATA:
            ESP_LOGI(TAG, "MQTT_EVENT_DATA");

            OnNewEventData(eventHandle, clientHandle);

            break;
        case MQTT_EVENT_ERROR:
            ESP_LOGE(TAG, "MQTT_EVENT_ERROR");
            OnErrorEvent(eventHandle, clientHandle);
            break;
        default:
            ESP_LOGW(TAG, "Unhandled event id: %d", event_id);
            DefaultEvent(eventHandle,clientHandle);
            break;
    }

}



__weak_symbol
void MqttConfiguration(esp_mqtt_client_config_t *mqttConfig) {
    ESP_UNUSED(mqttConfig);
}


__weak_symbol
void OnMQTTDeviceConnected(esp_mqtt_event_handle_t eventHandle, esp_mqtt_client_handle_t clientHandle) {
    ESP_UNUSED(eventHandle);
    ESP_UNUSED(clientHandle);
}

__weak_symbol
void OnMQTTBeforeDeviceConnected(esp_mqtt_event_handle_t eventHandle, esp_mqtt_client_handle_t clientHandle) {
    ESP_UNUSED(eventHandle);
    ESP_UNUSED(clientHandle);
}

__weak_symbol
void OnMQTTDeviceDisconnected(esp_mqtt_event_handle_t eventHandle, esp_mqtt_client_handle_t clientHandle) {
    ESP_UNUSED(eventHandle);
    ESP_UNUSED(clientHandle);
}

__weak_symbol
void OnSubscribeEvent(esp_mqtt_event_handle_t eventHandle, esp_mqtt_client_handle_t clientHandle) {
    ESP_UNUSED(eventHandle);
    ESP_UNUSED(clientHandle);
}

__weak_symbol
void OnUnSubscribeEvent(esp_mqtt_event_handle_t eventHandle, esp_mqtt_client_handle_t clientHandle) {
    ESP_UNUSED(eventHandle);
    ESP_UNUSED(clientHandle);
}

__weak_symbol
void OnPublishedEvent(esp_mqtt_event_handle_t eventHandle, esp_mqtt_client_handle_t clientHandle) {
    ESP_UNUSED(eventHandle);
    ESP_UNUSED(clientHandle);
}

__weak_symbol
void OnNewEventData(esp_mqtt_event_handle_t eventHandle, esp_mqtt_client_handle_t clientHandle) {
    ESP_UNUSED(eventHandle);
    ESP_UNUSED(clientHandle);
}

__weak_symbol
void OnErrorEvent(esp_mqtt_event_handle_t eventHandle, esp_mqtt_client_handle_t clientHandle) {
    ESP_UNUSED(eventHandle);
    ESP_UNUSED(clientHandle);
}


__weak_symbol
void DefaultEvent(esp_mqtt_event_handle_t eventHandle, esp_mqtt_client_handle_t clientHandle) {
    ESP_UNUSED(eventHandle);
    ESP_UNUSED(clientHandle);
}





