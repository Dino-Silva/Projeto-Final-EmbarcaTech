#include "aht10.h"
#include "hardware/i2c.h"
#include "pico/stdlib.h"

#define AHT10_ADDR  0x38
#define I2C_PORT    i2c1

void aht10_init(void) {
    i2c_init(I2C_PORT, 100000);
    gpio_set_function(2, GPIO_FUNC_I2C);  // SDA
    gpio_set_function(3, GPIO_FUNC_I2C);  // SCL
    gpio_pull_up(2);
    gpio_pull_up(3);
}

static bool aht10_read_raw(uint8_t *buf) {
    uint8_t cmd[] = {0xAC, 0x33, 0x00};
    i2c_write_blocking(I2C_PORT, AHT10_ADDR, cmd, 3, false);
    sleep_ms(80);
    return i2c_read_blocking(I2C_PORT, AHT10_ADDR, buf, 6, false) == 6;
}

float aht10_read_temperature(void) {
    uint8_t buf[6];
    if (!aht10_read_raw(buf) || (buf[0] & 0x80)) return -999.0f;

    uint32_t raw = ((uint32_t)buf[3] & 0x0F) << 16 | (buf[4] << 8) | buf[5];
    return (raw * 200.0f / (1 << 20)) - 50.0f;
}

float aht10_read_humidity(void) {
    uint8_t buf[6];
    if (!aht10_read_raw(buf) || (buf[0] & 0x80)) return -999.0f;

    uint32_t raw = (buf[1] << 12) | (buf[2] << 4) | (buf[3] >> 4);
    return raw * 100.0f / (1 << 20);
}