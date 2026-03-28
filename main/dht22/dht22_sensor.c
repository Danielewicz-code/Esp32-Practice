#include "dht22_sensor.h"
#include "mcu_board.h"   
#include "rom/ets_sys.h" 
#include "esp_timer.h"
// Sensor sources: https://cdn.sparkfun.com/assets/f/7/d/9/c/DHT22.pdf 

void dht22_setup(){
    gpio_reset_pin(DHT_PIN);

    vTaskDelay(pdMS_TO_TICKS(1000));

    printf("DHT22 Ready and stabilized\n");
}

// waits for pit to reach (0 || 1) and returns the duration in microseconds, -1 if timeout
static int wait_for_pin_state(int expected_state) {
    int64_t start_time = esp_timer_get_time();
    
    while (read_dht_pin() != expected_state) {
        if ((esp_timer_get_time() - start_time) > 100) { 
            return -1; 
        }
    }
    return (int)(esp_timer_get_time() - start_time);
}

// Read and process data bits into actual readings
void dht22_read_data(float *temperature, float *humidity){

    // 40 bits from the dht22 sensor in 5  bytes
    // 16 bits humidity
    // 16 bits temp
    // 8 bits checksum
    uint8_t data[5] = {0, 0, 0, 0, 0};

    // Send start signal to dht22:
    // MCU pulls the data line LOW for ~2ms to request a reading,
    // then releases the line (HIGH) and switches to input so the sensor can respond
    set_dht_pin_output();
    write_dht_pin(0);
    ets_delay_us(2000);
    write_dht_pin(1);
    set_dht_pin_input();

    // The sensor should pull LOW for ~80us, then HIGH for ~80us, then LOW again (start of FIRST data bit) or return if it deviates
    // were trying to synchronize the code here to match our loop after these 3 lines
    if (wait_for_pin_state(0) == -1) return; 
    if (wait_for_pin_state(1) == -1) return; 
    if (wait_for_pin_state(0) == -1) return;

    for(int i = 0; i < 40; i++){
        
        //start a stopwatch to meassure the eleapsed time of the high pulse
        if (wait_for_pin_state(1) == -1) return; 

        int64_t pulse_start = esp_timer_get_time();

        if (wait_for_pin_state(0) == -1) return;

        int pulse_duration = (int) esp_timer_get_time() - pulse_start;

        if (pulse_duration > 50){ // we know 0 ~26mus and 1 ~70mus so we will pick a threshold in between to cathegorize the bits based on pulse_duration
            int byte_index = i / 8; //decides which byte to go
            int bit_index = 7 - (i % 8); // decide where it goes in the bit with modular arithmetic

            // 1 << bit_index litterally shifts the 1 arround so if we had 001 and bit index was 3 we move it 3 times to the left like 1000
            data[byte_index] |= ( 1 << bit_index); // bitwise or to uptdate the byte without touching other bits
        }
    }

    uint8_t data_sum = data[0] + data[1] + data[2] + data[3];

    // to check if the data transition is right we check-sum should be the last byte of the transmision
    if (data[4] == data_sum){
        // merging both high and low bytes for each feature
        int raw_hum = (data[0] << 8 | data[1]);
        int raw_temp = (data[2] << 8 | data[3]);

        *humidity = raw_hum / 10.0f;

        // check for most significant bit in temp to know if its + or -
        if (raw_temp & 0x8000){
            *temperature = -(raw_temp & 0x7FFF) / 10.0f;
        } else{
            *temperature = raw_temp / 10.0f;
        }
    }

    return;
}
