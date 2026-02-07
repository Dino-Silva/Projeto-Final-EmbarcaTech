#include "wifi_task.h"
#include "pico/cyw43_arch.h"
#include "FreeRTOS.h"
#include "task.h"
#include <stdio.h>

#define WIFI_SSID     "dino.silva"
#define WIFI_PASSWORD "Alexa2020"

extern bool wifi_connected;

void task_wifi(void *pvParameters) {
    while (true) {
        if (!wifi_connected) {
            printf("Conectando WiFi...\n");
            if (cyw43_arch_wifi_connect_timeout_ms(WIFI_SSID, WIFI_PASSWORD, CYW43_AUTH_WPA2_AES_PSK, 30000) == 0) {
                printf("WiFi conectado!\n");
                wifi_connected = true;
            } else {
                printf("Falha na conexão WiFi\n");
            }
        }
        vTaskDelay(pdMS_TO_TICKS(10000));
    }
}