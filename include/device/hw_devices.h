/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright (c) 2026 Catium2006
 */

#ifndef __HW_DEVICES_H__
#define __HW_DEVICES_H__
#include <ws2812.h>
#include <gpio_def.h>
#include <i2c_port.h>
#include <pca954x.h>
#include <vl53l0x.h>

extern VL53L0X tof0;
extern VL53L0X tof1;
extern VL53L0X tof2;
extern VL53L0X tof3;
extern VL53L0X tof4;

extern PCA954X mux0;

extern WS2812 led_controller;
extern WS2812 led_internal;

void initHwDevices();
void updateInputState();


void updateTouchData4k();
void updateTouchData6k();

extern int16_t heightData[6];
extern uint16_t heightDataOriginal[6];
extern bool airKeys[6];

extern uint8_t touchData[4];
extern bool touchData4k[4];
extern bool touchData6k[6];


#endif