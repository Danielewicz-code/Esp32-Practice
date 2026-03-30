#include "dht22_sensor.h" 
#include "rom/ets_sys.h" 
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"

// this prevents the OS from jumping to other tasks 
static portMUX_TYPE dhtMux = portMUX_INITIALIZER_UNLOCKED;

static void write_dht_pin(int level) {
    gpio_set_level(DHT_PIN, level);
}

static int read_dht_pin(void) {
    return gpio_get_level(DHT_PIN);
}

void dht22_setup(){
    gpio_reset_pin(DHT_PIN);
    
    
    gpio_config_t io_conf = {
        .mode = GPIO_MODE_INPUT_OUTPUT_OD, //set to both in/out
        .pin_bit_mask = (1ULL << DHT_PIN),
        .pull_up_en = 1,
    };
    gpio_config(&io_conf);

    vTaskDelay(pdMS_TO_TICKS(2000)); 
    printf("DHT22 Ready and stabilized\n");
}

static int wait_for_pin_state(int expected_state) {
    int64_t start_time = esp_timer_get_time();
    while (read_dht_pin() != expected_state) {
        if ((esp_timer_get_time() - start_time) > 150) { 
            return -1; 
        }
    }
    return (int)(esp_timer_get_time() - start_time);
}

bool dht22_read_data(float *temperature, float *humidity){

    // init the 40 bits the sensor gives for processing
    // 16 hum, 16 temp, 8 check-sum for accurracy
    uint8_t data[5] = {0, 0, 0, 0, 0};

    // Start synchronization
    write_dht_pin(0);
    vTaskDelay(pdMS_TO_TICKS(20)); 
    write_dht_pin(1);
    ets_delay_us(30);

    
    // locks OS to focus on the reading for the sensors
    taskENTER_CRITICAL(&dhtMux);

    // Handshake: LOW (80us) -> HIGH (80us) -> LOW (Start of data)
    if (wait_for_pin_state(0) == -1 || wait_for_pin_state(1) == -1 || wait_for_pin_state(0) == -1) {
        taskEXIT_CRITICAL(&dhtMux);
        return false; 
    }

    // read the 40 bits
    for(int i = 0; i < 40; i++){
        if (wait_for_pin_state(1) == -1) { taskEXIT_CRITICAL(&dhtMux); return false; }

        int64_t pulse_start = esp_timer_get_time();

        if (wait_for_pin_state(0) == -1) { taskEXIT_CRITICAL(&dhtMux); return false; }

        int pulse_duration = (int)(esp_timer_get_time() - pulse_start);

        if (pulse_duration > 45){ // Threshold between 26us (0) and 70us (1)
            int byte_index = i / 8;
            int bit_index = 7 - (i % 8);

            // locate byte and bit location, then use bitwise OR and shift to move the 1 to where we want
            data[byte_index] |= ( 1 << bit_index);
        }
    }

    // Unlock the CPU so other tasks (like WiFi or serial print) can run
    taskEXIT_CRITICAL(&dhtMux);

    // Dencode the binary data
    uint8_t data_sum = (data[0] + data[1] + data[2] + data[3]) & 0xFF;

    if (data[4] == data_sum){
        int raw_hum = (data[0] << 8 | data[1]);
        int raw_temp = (data[2] << 8 | data[3]);

        *humidity = raw_hum / 10.0f;

        if (raw_temp & 0x8000){
            *temperature = -(raw_temp & 0x7FFF) / 10.0f;
        } else{
            *temperature = raw_temp / 10.0f;
        }
    } else{
        return false;
    }
    
    return true;
}