#include "mqtt_task.h"
#include "pico/stdlib.h"
#include "FreeRTOS.h"
#include "task.h"
#include "sensors_task.h"
#include "control_task.h"
#include "lwip/apps/mqtt.h"
#include "lwip/dns.h"
#include <stdio.h>
#include <string.h>

#define MQTT_BROKER "test.mosquitto.org"
#define MQTT_PORT   1883
#define MQTT_TOPIC  "bitdoglab/dados"
#define MQTT_CLIENT "bitdoglab_pico"

extern bool wifi_connected;

static mqtt_client_t *client;

static void mqtt_connection_cb(mqtt_client_t *c, void *arg, mqtt_connection_status_t status) {
    if (status == MQTT_CONNECT_ACCEPTED) {
        printf("MQTT conectado\n");
    } else {
        printf("MQTT falhou: %d\n", status);
    }
}

static void mqtt_pub_cb(void *arg, err_t err) {
    if (err != ERR_OK) printf("Pub err: %d\n", err);
}

void task_mqtt(void *pvParameters) {
    SensorData data;
    ActuatorCommands cmds;
    char payload[256];
    ip_addr_t ipaddr;

    while (!wifi_connected) vTaskDelay(pdMS_TO_TICKS(1000));

    dns_gethostbyname(MQTT_BROKER, &ipaddr, NULL, NULL);

    client = mqtt_client_new();

    struct mqtt_connect_client_info_t ci = {0};
    ci.client_id = MQTT_CLIENT;
    ci.keep_alive = 60;

    mqtt_client_connect(client, &ipaddr, MQTT_PORT, mqtt_connection_cb, NULL, &ci);

    while (true) {
        if (xQueuePeek(sensorQueue,   &data, pdMS_TO_TICKS(10000)) == pdTRUE &&
            xQueuePeek(actuatorQueue, &cmds, pdMS_TO_TICKS(1000))  == pdTRUE) {

            snprintf(payload, sizeof(payload),
                     "{\"temp\":%.1f,\"umid_ar\":%.1f,\"umid_solo\":%.0f,\"lux\":%u,\"vent\":%d,\"lamp\":%d}",
                     data.temperature, data.humidity_air, data.humidity_soil,
                     data.lux, cmds.fan_on, cmds.lamp_on);

            mqtt_publish(client, MQTT_TOPIC, payload, strlen(payload), 0, 0, mqtt_pub_cb, NULL);
        }

        vTaskDelay(pdMS_TO_TICKS(15000));
    }
}