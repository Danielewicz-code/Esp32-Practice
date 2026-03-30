#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "dht22_sensor.h"
#include "wifi_manager.h"

void app_main() {
    printf("Initializing DHT22...\n");
    wifi_init_sta();
    dht22_setup();


    while (1) {
        float temp = -99.9, hum = -99.9;

        if (dht22_read_data(&temp, &hum)) {
            printf("Temp: %.1f°C | Hum: %.1f%%\n", temp, hum);
        } else {
            printf("Sensor Error: Retrying...\n");
        }

        // DHT22 needs at least 2 seconds between samples
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}

