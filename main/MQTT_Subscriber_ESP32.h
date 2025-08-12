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

void led_on();

void led_off();


#endif //MQTT_SUBSCRIBER_ESP32_MQTT_SUBSCRIBER_ESP32_H
