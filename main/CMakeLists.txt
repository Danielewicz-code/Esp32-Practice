idf_component_register(SRCS "main.c"  "dht22/dht22_sensor.c" "wifi/wifi_manager.c" 
                       REQUIRES esp_driver_gpio
                       PRIV_REQUIRES spi_flash
                       REQUIRES esp_timer
                       REQUIRES nvs_flash esp_wifi
                       INCLUDE_DIRS "." "wifi" "dht22")
