#ifndef DHT22_SENSOR_H
#define DHT22_SENSOR_H
#include "driver/gpio.h"
#define DHT_PIN GPIO_NUM_4

void setup();
int wait_for_pin_state(int expected_state);
void dht22_read_data(float *temperature, float *humidity);

#endif 