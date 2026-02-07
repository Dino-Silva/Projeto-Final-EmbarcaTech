/*
Projeto Final EmbarcaTech
*/

#include <stdio.h>
#include "pico/stdlib.h"
#include "pico/cyw43_arch.h"
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "wifi_task.h"
#include "sensors_task.h"
#include "control_task.h"
#include "actuators_task.h"
#include "mqtt_task.h"

extern QueueHandle_t sensorQueue;
extern QueueHandle_t actuatorQueue;

int main() {
    stdio_init_all();
    cyw43_arch_init();

    sensorQueue   = xQueueCreate(1, sizeof(SensorData));
    actuatorQueue = xQueueCreate(1, sizeof(ActuatorCommands));

    if (sensorQueue == NULL || actuatorQueue == NULL) {
        printf("Erro ao criar filas!\n");
        while (true);
    }

    xTaskCreate(task_wifi,      "WiFi",      512,  NULL, 2, NULL);
    xTaskCreate(task_sensores,  "Sensores",  512,  NULL, 2, NULL);
    xTaskCreate(task_controle,  "Controle",  512,  NULL, 2, NULL);
    xTaskCreate(task_atuadores, "Atuadores", 256,  NULL, 2, NULL);
    xTaskCreate(task_mqtt,      "MQTT",      1024, NULL, 1, NULL);

    printf("Iniciando scheduler FreeRTOS...\n");
    vTaskStartScheduler();

    while (true);
}