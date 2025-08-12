//
// Created by hosein nahari on 8/12/25.
//

#ifndef MQTT_SUBSCRIBER_ESP32_GPIO_CONFIG_H
#define MQTT_SUBSCRIBER_ESP32_GPIO_CONFIG_H

#ifndef LED_PIN
#define LED_PIN GPIO_NUM_2
#endif


#ifndef LOW
#define LOW 0
#endif

#ifndef HIGH
#define HIGH 1
#endif


void GPIO_INIT();


#endif //MQTT_SUBSCRIBER_ESP32_GPIO_CONFIG_H


