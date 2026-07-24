/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright (c) 2026 Catium2006
 */

#include "pico/stdlib.h"
#include <PCA954X.h>

#include <debug.h>
#include <i2c_port.h>

PCA954X::PCA954X(uint8_t _port, uint8_t i2c_addr) {
    port = _port;
    addr = i2c_addr;
}


int PCA954X::setChannel(uint8_t channel) {
    if (channel > 7) {
        return false;
    }
    uint8_t mask = 1 << channel;
    int result = i2c_write(port, addr, &mask, 1, false);
    return result;
}

uint8_t PCA954X::getReg() {
    uint8_t reg = 0;
    int result = i2c_read(port, addr, &reg, 1, false);
    return reg;
}

int PCA954X::setReg(uint8_t mask) {
    int result = i2c_write(port, addr, &mask, 1, false);
    return result != PICO_ERROR_GENERIC;
}
