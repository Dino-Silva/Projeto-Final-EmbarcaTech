#ifndef SENSORS_TASK_H
#define SENSORS_TASK_H

#include "FreeRTOS.h"
#include "queue.h"

typedef struct {
    float temperature;
    float humidity_air;
    float humidity_soil;
    uint16_t lux;
} SensorData;

extern QueueHandle_t sensorQueue;

void task_sensores(void *pvParameters);

#endif