
Main file
[Open main.c](main\main.c)

Initializor: Contains the setup code for the current temperature/humidity sensor.

DHT22 Sensor C-Driver
[Open dht22_sensor.c](main\dht22\dht22_sensor.c)

Sources: https://cdn.sparkfun.com/assets/f/7/d/9/c/DHT22.pdf

Module: Built from scratch to request and process temperature and humidity readings.

Task Locking: The OS is locked in a task to ensure synchronization during data reading.

Sensor Initialization: Initializes the DHT22 sensor.

Data Reading: Reads 40 bits of information from the sensor, splitting it into 5 parts.

Processing: Converts the sensor data into human-readable values (temperature and humidity).

Functionality: Uses the dht22_read_data() method to read and process the sensor data.