idf_component_register(SRCS "main.c" "mcu/mcu_board.c" "dht22/dht22_sensor.c"
                       REQUIRES esp_driver_gpio
                       PRIV_REQUIRES spi_flash
                       REQUIRES esp_timer
                       INCLUDE_DIRS "." "mcu" "dht22")
