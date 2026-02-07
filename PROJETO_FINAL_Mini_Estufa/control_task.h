#ifndef CONTROL_TASK_H
#define CONTROL_TASK_H

#include "FreeRTOS.h"
#include "queue.h"
#include "sensors_task.h"

typedef struct {
    bool fan_on;
    bool lamp_on;
} ActuatorCommands;

extern QueueHandle_t actuatorQueue;

void task_controle(void *pvParameters);

#endif