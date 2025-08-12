set(APP_SOURCES
        "main.c"
        "main.h"
        "err_handle.c"
        "err_handle.h"
        "gpio_config.c"
        "gpio_config.h"
        "MQTT_Subscriber_ESP32.c"
        "MQTT_Subscriber_ESP32.h"
        "WIFI_Handle.c"
        "WIFI_Handle.h"
)

idf_component_register(
        SRCS ${APP_SOURCES}
        INCLUDE_DIRS "."
)

message(STATUS "SRC added :\n ${APP_SOURCES}")

if (EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/CMakeListsUser.txt)
    include(${CMAKE_CURRENT_SOURCE_DIR}/CMakeListsUser.txt)
    message(STATUS "Using user-defined CMakeListsUser.txt for configuration.")
else ()
    message(WARNING "No CMakeListsUser.txt found, using default configuration.")
endif ()
