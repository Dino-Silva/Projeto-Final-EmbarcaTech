#include "actuators_task.h"
#include "pico/stdlib.h"
#include "FreeRTOS.h"
#include "task.h"
#include "control_task.h"

#define RELAY_FAN_PIN  16
#define RELAY_LAMP_PIN 17

void task_atuadores(void *pvParameters) {
    ActuatorCommands cmds;

    gpio_init(RELAY_FAN_PIN);
    gpio_set_dir(RELAY_FAN_PIN, GPIO_OUT);
    gpio_put(RELAY_FAN_PIN, 0);

    gpio_init(RELAY_LAMP_PIN);
    gpio_set_dir(RELAY_LAMP_PIN, GPIO_OUT);
    gpio_put(RELAY_LAMP_PIN, 0);

    while (true) {
        if (xQueueReceive(actuatorQueue, &cmds, portMAX_DELAY) == pdTRUE) {
            gpio_put(RELAY_FAN_PIN,  cmds.fan_on  ? 1 : 0);
            gpio_put(RELAY_LAMP_PIN, cmds.lamp_on ? 1 : 0);
        }
    }
}