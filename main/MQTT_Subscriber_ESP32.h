//
// Created by hosein nahari on 8/11/25.
//


#ifndef MQTT_SUBSCRIBER_ESP32_MQTT_SUBSCRIBER_ESP32_H
#define MQTT_SUBSCRIBER_ESP32_MQTT_SUBSCRIBER_ESP32_H


#ifndef WIFI_SSID
#error "please define WIFI_SSID"
#endif

#ifndef WIFI_PASSWORD
#error "please define WIFI_PASSWORD"
#endif

#ifndef WIFI_AUTH_MODE
#error "please define WIFI_AUTH_MODE"
#endif


void mqtt_app_start();

void MqttConfiguration(esp_mqtt_client_config_t *mqttConfig);

void OnMQTTDeviceConnected(esp_mqtt_event_handle_t eventHandle, esp_mqtt_client_handle_t clientHandle);

void OnMQTTBeforeDeviceConnected(esp_mqtt_event_handle_t eventHandle, esp_mqtt_client_handle_t clientHandle);

void OnMQTTDeviceDisconnected(esp_mqtt_event_handle_t eventHandle, esp_mqtt_client_handle_t clientHandle);

void OnSubscribeEvent(esp_mqtt_event_handle_t eventHandle, esp_mqtt_client_handle_t clientHandle);

void OnUnSubscribeEvent(esp_mqtt_event_handle_t eventHandle, esp_mqtt_client_handle_t clientHandle);

void OnPublishedEvent(esp_mqtt_event_handle_t eventHandle, esp_mqtt_client_handle_t clientHandle);

void OnNewEventData(esp_mqtt_event_handle_t eventHandle, esp_mqtt_client_handle_t clientHandle);

void OnErrorEvent(esp_mqtt_event_handle_t eventHandle, esp_mqtt_client_handle_t clientHandle);

void DefaultEvent(esp_mqtt_event_handle_t eventHandle, esp_mqtt_client_handle_t clientHandle);


#endif //MQTT_SUBSCRIBER_ESP32_MQTT_SUBSCRIBER_ESP32_H
