/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright (c) 2026 Catium2006
 */

#include <controller_config.h>
#include <hw_devices.h>
#include <psoc.h>
#include <stdio.h>

VL53L0X tof0(1, 0x29);
VL53L0X tof1(1, 0x29);
VL53L0X tof2(1, 0x29);
VL53L0X tof3(1, 0x29);
VL53L0X tof4(1, 0x29);
VL53L0X tof5(1, 0x29);

PCA954X mux0(1, 0x70);

WS2812 led_controller(pio0, 0, GPIO_LED_CONTROLLER, 31);
WS2812 led_internal(pio0, 1, GPIO_LED_INTERNAL, 1);

bool usingIR = false;

void initToF() {

    sleep_ms(2);

    mux0.setChannel(0);
    tof0.setTimeout(100);
    tof0.forceInit();
    tof0.setMeasurementTimingBudget(20000);
    tof0.startContinuous(0);

    sleep_ms(2);
    mux0.setChannel(1);
    tof1.setTimeout(100);
    tof1.forceInit();
    tof1.setMeasurementTimingBudget(20000);
    tof1.startContinuous(0);

    sleep_ms(2);
    mux0.setChannel(2);
    tof2.setTimeout(100);
    tof2.forceInit();
    tof2.setMeasurementTimingBudget(20000);
    tof2.startContinuous(0);

    sleep_ms(2);
    mux0.setChannel(3);
    tof3.setTimeout(100);
    tof3.forceInit();
    tof3.setMeasurementTimingBudget(20000);
    tof3.startContinuous(0);

    sleep_ms(2);
    mux0.setChannel(4);
    tof4.setTimeout(100);
    tof4.forceInit();
    tof4.setMeasurementTimingBudget(30000);
    tof4.startContinuous(0);

    if(ControllerConfig.hwVer == HW_32_V3) {
        sleep_ms(2);
        mux0.setChannel(5);
        tof5.setTimeout(0);
        tof5.forceInit();
        tof5.setMeasurementTimingBudget(30000);
        tof5.startContinuous(0);
    }
}

void initI2C() {
    initI2CBus(1, GPIO_I2C_1_SDA, GPIO_I2C_1_SCL, BR_I2C);
}

void initHwDevices() {
    sleep_ms(10);
    initI2C();
    sleep_ms(10);
    initToF();
    sleep_ms(10);
    initPsoc();
    sleep_ms(10);
    buildBaseline();
}

uint8_t touchData[4];
uint8_t touchData32[32];

#define GET_BIT(UNUM, BIT) (UNUM & (1 << BIT))

bool touchData4k[4];
bool touchData6k[6];

void updateTouchData4k() {
    for(uint8_t i = 0; i < 4; i++) {
        touchData4k[i] = 0;
    }
    for(int i = 0; i < 4; i++) {
        for(int j = 0; j < 8; j++) {
            touchData4k[i] |= (touchData32[i * 8 + j] > 40);
        }
    }
}

void updateTouchData6k() {
    for(uint8_t i = 0; i < 6; i++)
        touchData6k[i] = 0;

    for(uint8_t i = 29; i > 25; i--) {
        touchData6k[0] |= (touchData32[i] > 40);
    }
    for(uint8_t i = 25; i > 21; i--) {
        touchData6k[1] |= (touchData32[i] > 40);
    }
    for(uint8_t i = 21; i > 17; i--) {
        touchData6k[2] |= (touchData32[i] > 40);
    }
    for(uint8_t i = 13; i > 9; i--) {
        touchData6k[3] |= (touchData32[i] > 40);
    }
    for(uint8_t i = 9; i > 5; i--) {
        touchData6k[4] |= (touchData32[i] > 40);
    }
    for(uint8_t i = 5; i > 1; i--) {
        touchData6k[5] |= (touchData32[i] > 40);
    }
}

uint16_t heightDataOriginal[6] = {4095, 4095, 4095, 4095, 4095, 4095};
int16_t heightData[6] = {4094, 4094, 4094, 4094, 4094, 4094};
bool airKeys[6];

const uint8_t heightRange = 10;

void updateAir() {
    bool updated = false;
    mux0.setChannel(0);
    if(tof0.readRangeContinuousMillimetersAsync(heightDataOriginal + 0)) {
        heightData[0] = heightDataOriginal[0];
        heightData[0] += ControllerConfig.heightOffset[0];
        updated = true;
    }
    mux0.setChannel(1);
    if(tof1.readRangeContinuousMillimetersAsync(heightDataOriginal + 1)) {
        heightData[1] = heightDataOriginal[1];
        heightData[1] += ControllerConfig.heightOffset[1];
        updated = true;
    }
    mux0.setChannel(2);
    if(tof2.readRangeContinuousMillimetersAsync(heightDataOriginal + 2)) {
        heightData[2] = heightDataOriginal[2];
        heightData[2] += ControllerConfig.heightOffset[2];
        updated = true;
    }
    mux0.setChannel(3);
    if(tof3.readRangeContinuousMillimetersAsync(heightDataOriginal + 3)) {
        heightData[3] = heightDataOriginal[3];
        heightData[3] += ControllerConfig.heightOffset[3];
        updated = true;
    }
    mux0.setChannel(4);
    if(tof4.readRangeContinuousMillimetersAsync(heightDataOriginal + 4)) {
        heightData[4] = heightDataOriginal[4];
        heightData[4] += ControllerConfig.heightOffset[4];
        updated = true;
    }
    if(ControllerConfig.hwVer == HW_32_V3) {
        mux0.setChannel(5);
        if(tof5.readRangeContinuousMillimetersAsync(heightDataOriginal + 5)) {
            heightData[5] = heightDataOriginal[5];
            heightData[5] += ControllerConfig.heightOffset[5];
            updated = true;
        }
    }
    if(!updated) {
        return;
    }
    // 统计有效高度, 此处应为 dH = (..) / 6, 优化为dH = (..) * 21 / 128
    int16_t dH = ((ControllerConfig.airHigh - ControllerConfig.airLow) * 21) >> 7;
    for(int j = 0; j < 6; j++) {
        bool detected = false;
        for(int i = 0; i < 5; i++) {
            if(ControllerConfig.airLow + dH * j - heightRange <= heightData[i] &&
               ControllerConfig.airLow + dH * (j + 1) + heightRange >= heightData[i]) {
                detected = true;
                break;
            }
        }
        airKeys[j] = detected;
    }
}

inline void updateTouch() {
    generateTouchData32();
}

void updateInputState() {
    updateAir();
    updateTouch();
}