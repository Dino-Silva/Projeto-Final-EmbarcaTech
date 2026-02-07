#include "control_task.h"
#include "FreeRTOS.h"
#include "task.h"

#define TEMP_THRESHOLD 27.0f
#define LUX_THRESHOLD  50

void task_controle(void *pvParameters) {
    SensorData data;
    ActuatorCommands cmds;

    while (true) {
        if (xQueueReceive(sensorQueue, &data, portMAX_DELAY) == pdTRUE) {
            cmds.fan_on  = (data.temperature >= TEMP_THRESHOLD);
            cmds.lamp_on = (data.lux < LUX_THRESHOLD);

            xQueueOverwrite(actuatorQueue, &cmds);
        }
    }
}