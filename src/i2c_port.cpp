/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright (c) 2026 Catium2006
 */

#include <debug.h>
#include <hardware/i2c.h>
#include <i2c_config.h>
#include <i2c_port.h>
#include <pico/stdlib.h>

uint I2C_SDA[2] = { 0, 4 };
uint I2C_SCL[2] = { 1, 5 };

int i2c_write(uint8_t port, uint8_t addr, uint8_t* src, size_t len, bool blocking) {
#if HWI2C
    if (port == 0)
        return i2c_write_blocking(i2c0, addr, src, len, blocking);
    if (port == 1)
        return i2c_write_blocking(i2c1, addr, src, len, blocking);
    else
        return 0;
#else

#endif
}
int i2c_read(uint8_t port, uint8_t addr, uint8_t* dst, size_t len, bool blocking) {
#if HWI2C
    if (port == 0)
        return i2c_read_blocking(i2c0, addr, dst, len, blocking);
    if (port == 1)
        return i2c_read_blocking(i2c1, addr, dst, len, blocking);
    else
        return 0;
#else

#endif
}

void initI2CBus(uint8_t port, uint gpio_sda, uint gpio_scl, uint baudrate) {
    I2C_SDA[port] = gpio_sda;
    I2C_SCL[port] = gpio_scl;
#if HWI2C
    int br;
    // I2C Initialisation
    if (port == 0)
        br = i2c_init(i2c0, baudrate);
    if (port == 1)
        br = i2c_init(i2c1, baudrate);
    else
        return;
#if ENABLE_DEBUG
    // printf("baudrate:%d\n", br);
#endif
    gpio_set_function(gpio_sda, GPIO_FUNC_I2C);
    gpio_set_function(gpio_scl, GPIO_FUNC_I2C);
    gpio_pull_up(gpio_sda);
    gpio_pull_up(gpio_scl);
#else

#endif
}

