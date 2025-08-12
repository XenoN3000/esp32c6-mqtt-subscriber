//
// Created by hosein nahari on 8/12/25.
//


#include <driver/gpio.h>

#include "gpio_config.h"
#include "err_handle.h"


void GPIO_INIT() {

#define OUTPUT_PINS (1ULL << LED_PIN )

    gpio_config_t gpioConfig = {
            .pin_bit_mask = (OUTPUT_PINS),
            .mode = GPIO_MODE_OUTPUT,
            .pull_up_en = GPIO_PULLUP_DISABLE,
            .pull_down_en = GPIO_PULLDOWN_DISABLE,
            .intr_type = GPIO_INTR_DISABLE

    };

    esp_err_t espErr;
    if ((espErr = gpio_config(&gpioConfig)) != ESP_OK) {
        ErrorHandler(espErr);
    }
}