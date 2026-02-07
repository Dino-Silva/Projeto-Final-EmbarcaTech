#include "sensors_task.h"
#include "sensors/aht10.h"
#include "sensors/bh1750.h"
#include "sensors/soil_moisture.h"
#include "FreeRTOS.h"
#include "task.h"

void task_sensores(void *pvParameters) {
    SensorData data;

    aht10_init();
    bh1750_init();
    soil_moisture_init();

    while (true) {
        data.temperature   = aht10_read_temperature();
        data.humidity_air  = aht10_read_humidity();
        data.lux           = bh1750_read_light();
        data.humidity_soil = soil_moisture_read_percent();

        xQueueOverwrite(sensorQueue, &data);

        vTaskDelay(pdMS_TO_TICKS(5000));
    }
}