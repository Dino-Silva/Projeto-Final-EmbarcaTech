#include "soil_moisture.h"
#include "hardware/adc.h"
#include "pico/stdlib.h"

#define SOIL_PIN 26

void soil_moisture_init(void) {
    adc_init();
    adc_gpio_init(SOIL_PIN);
}

float soil_moisture_read_percent(void) {
    adc_select_input(0);
    uint16_t raw = adc_read();           // 0 = molhado, 4095 = seco
    return 100.0f * (1.0f - (raw / 4095.0f));  // Ajuste calibração se necessário
}