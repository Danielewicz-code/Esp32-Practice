#include "mcu_board.h"
#include <stdio.h>

void board_init(void) {
    printf("[Board Init] Resetting DHT pin configuration...\n");
    gpio_reset_pin(DHT_PIN);
}

// 1. MAKE THE ESP32 THE LISTENER
void set_dht_pin_input(void) {
    gpio_set_direction(DHT_PIN, GPIO_MODE_INPUT);
}

// 2. MAKE THE ESP32 THE SPEAKER
void set_dht_pin_output(void) {
    gpio_set_direction(DHT_PIN, GPIO_MODE_OUTPUT);
}

// 3. SEND A SIGNAL (1 = High Voltage, 0 = Low Voltage)
void write_dht_pin(int level) {
    gpio_set_level(DHT_PIN, level);
}

// 4. READ A SIGNAL (Returns 1 if voltage is High, 0 if Low)
int read_dht_pin(void) {
    return gpio_get_level(DHT_PIN);
}