#include "bh1750.h"
#include "hardware/i2c.h"
#include "pico/stdlib.h"

#define BH1750_ADDR 0x23
#define I2C_PORT    i2c1

void bh1750_init(void) {
    // Já inicializado no aht10_init (mesmo barramento)
}

uint16_t bh1750_read_light(void) {
    uint8_t cmd = 0x10;  // 
    uint8_t buf[2];

    i2c_write_blocking(I2C_PORT, BH1750_ADDR, &cmd, 1, false);
    sleep_ms(180);
    i2c_read_blocking(I2C_PORT, BH1750_ADDR, buf, 2, false);

    return ((buf[0] << 8) | buf[1]) / 1.2;
}