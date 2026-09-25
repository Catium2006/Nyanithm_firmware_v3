/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright (c) 2026 Catium2006
 */

#include <boot_mode.h>
#include <controller_config.h>
#include <gpio_def.h>
#include <hardware/flash.h>
#include <hardware/watchdog.h>
#include <hw_devices.h>
#include <i2c_port.h>
#include <pico/bootrom.h>
#include <pico/flash.h>
#include <rainbow.h>
#include <serial_io.h>

void reboot() {
    watchdog_reboot(0, 0, 10);
}

void boot_flow() {
    readConfig();
    sleep_ms(10);
    led_controller.fill(32, 32, 64);
    led_controller.flush();
    for(int i = 0; i < 100; i++) {
        serialCommunicate();
        sleep_ms(2);
    }
    initHwDevices();
    sleep_ms(10);
    if(ControllerConfig.controller_mode == MODE_NORMAL) {
        boot_normalMode();
    } else if(ControllerConfig.controller_mode == MODE_4K) {
        start_4kMode();
    } else if(ControllerConfig.controller_mode == MODE_6K) {
        start_6kMode();
    } else {
        ControllerConfig.controller_mode = MODE_NORMAL;
        boot_normalMode();
    }
}

void boot_normalMode() {
    led_internal.fill(0, 0, 64);
    led_internal.flush();
    sleep_ms(10);
    hid_working = true;
    while(true) {
        if(!game_connected) {
            if(!(ControllerConfig.cfg0 & CFG0_BIT_ENABLE_LAMPARRAY)) {
                update_rainbow_frame();
            }
        }
        updateInputState();
        serialCommunicate();
    }
}

void boot_flashing() {
    led_controller.fill(100, 0, 0);
    led_controller.flush();
    rom_reset_usb_boot(0, 0);
}