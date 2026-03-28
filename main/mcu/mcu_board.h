#ifndef MCU_BOARD_H
#define MCU_BOARD_H
#include "driver/gpio.h"
#define DHT_PIN GPIO_NUM_4


void board_init(void);

void set_dht_pin_input(void);
void set_dht_pin_output(void);
void write_dht_pin(int level);
int read_dht_pin(void);

#endif 