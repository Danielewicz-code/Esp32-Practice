#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "mcu_board.h"
#include "dht22_sensor.h"

void app_main()
{
    printf("Starting the Multi-Module Weather Station!\n");

    // setup MCU and sensor
    board_init();
    dht22_setup();
    
    for (int i = 0; i <= 10; i++) {
        
        printf("Loop %d: Fetching data from Sensor module...\n", i);
        
        float temp = 0;
        float hum = 0.0f;

        dht22_read_data(&temp, &hum);
        
        printf("Report:\n -> Temp: %.1f C\n -> Hum: %.1f %%\n\n", temp, hum);
        
        vTaskDelay(2000 / portTICK_PERIOD_MS);
    }

}

