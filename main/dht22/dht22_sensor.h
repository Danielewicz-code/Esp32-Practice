#ifndef DHT22_SENSOR_H
#define DHT22_SENSOR_H
#include "driver/gpio.h"
#define DHT_PIN GPIO_NUM_4

void dht22_setup();
bool dht22_read_data(float *temperature, float *humidity);

#endif 