//
// Created by hosein nahari on 8/11/25.
//

#ifndef MQTT_SUBSCRIBER_ESP32_WIFI_HANDLE_H
#define MQTT_SUBSCRIBER_ESP32_WIFI_HANDLE_H

#ifndef WIFI_CONNECTED_BIT
#define WIFI_CONNECTED_BIT  BIT0
#endif

#ifndef WIFI_FAIL_BIT
#define WIFI_FAIL_BIT       BIT1
#endif

#ifndef WIFI_MAXIMUM_RETRY
#define WIFI_MAXIMUM_RETRY  5
#endif


void wifi_init_sta();


#endif //MQTT_SUBSCRIBER_ESP32_WIFI_HANDLE_H
