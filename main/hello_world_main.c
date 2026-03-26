/*
 * SPDX-FileCopyrightText: 2010-2022 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: CC0-1.0
 */

#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h" 

// Best Practice: Define your pins at the top. 
// If you ever rewire your board, you only have to change this one line.
#define LED_PIN GPIO_NUM_12 

void app_main(void)
{
    printf("Starting the LED Blinker trick...\n");

    // --- 1. CONFIGURATION PHASE ---
    // First, we must reset the pin to a known state to clear any previous settings.
    // TODO: Remove the "//" on the next line to enable it:
    gpio_reset_pin(LED_PIN);
    
    // Next, we tell the ESP32 that this pin should output voltage, not read it.
    // TODO: Remove the "//" on the next line to enable it:
    gpio_set_direction(LED_PIN, GPIO_MODE_OUTPUT);


    // --- 2. THE INFINITE LOOP ---
    // Embedded devices run forever. If the program exits, the device dies!
    while (1) {
        
        // --- 3. ACTION PHASE ---
        printf("Turning on the LED...\n");
        // We set the level to 1 (HIGH voltage).
        // TODO: Remove the "//" on the next line:
        gpio_set_level(LED_PIN, 1);
        
        // Pause the program for 1000 milliseconds (1 second) so we can see it.
        // FreeRTOS uses "ticks", so we divide 1000 by portTICK_PERIOD_MS to get the math right.
        vTaskDelay(1000 / portTICK_PERIOD_MS);


        printf("Turning off the LED...\n");
        // We set the level to 0 (LOW voltage / ground).
        // TODO: Remove the "//" on the next line:
        gpio_set_level(LED_PIN, 0);

        // Pause for another second
        vTaskDelay(1000 / portTICK_PERIOD_MS);
    }
}
