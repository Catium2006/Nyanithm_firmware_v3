/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright (c) 2026 Catium2006
 */

#include <gpio_def.h>
#include <psoc.h>
#include <stdio.h>
#include <cstring>
#include "controller_config.h"
#include "hardware/uart.h"
#include "hw_devices.h"
#include "pico/stdlib.h"
#include "serial_io.h"

void initPsoc() {
    uart_init(uart0, PSOC_BR);
    gpio_set_function(GPIO_UART0_RX, GPIO_FUNC_UART);

    // 关闭硬件流控（CTS/RTS）
    uart_set_hw_flow(uart0, false, false);

    // 串口参数：8数据位，1停止位，无校验
    uart_set_format(uart0, 8, 1, UART_PARITY_NONE);

    // 关闭串口中断（轮询读取方式）
    uart_set_irq_enables(uart0, false, false);

    gpio_init(GPIO_PSOC_RST);
    gpio_set_dir(GPIO_PSOC_RST, true);
    gpio_set_drive_strength(GPIO_PSOC_RST, GPIO_DRIVE_STRENGTH_8MA);
    gpio_pull_up(GPIO_PSOC_RST);
}

uint16_t psoc_raw[32] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                         0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};

uint16_t psoc_baseline[32] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                              0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};

uint16_t psoc_baseline_init[32] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                                   0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};

extern uint8_t touchData32[32];
#define abs(x) ((x) < 0 ? -(x) : (x))
uint16_t psoc_raw_0_last = 0;

void unpackPsoc() {
    while(uart_is_readable(uart0)) {
        uint8_t sync = 0;
        while(sync != 0xBB) {
            sync = uart_getc(uart0);
        }
        uint8_t d1 = uart_getc(uart0);
        uint8_t d2 = uart_getc(uart0);
        uint8_t d3 = uart_getc(uart0);
        psoc_raw[d1] = d2 | (d3 << 8);
        // 屏蔽有问题的区域
        if(d1 == 0){
            if(abs((int)psoc_raw[0] - (int)psoc_raw_0_last) > 4096) {
                continue;
            }else{
                psoc_raw_0_last = psoc_raw[0];
            }
        }
        // 动态基线，注意到我们希望解决的是静电积累，所以只处理缓慢上升的情况，而不是下降的情况，下降时raw与baseline做差显然是负数，允许将基线拉低，而快速上升(>512)认为是触摸，不能拉高基线
        if(((int)psoc_raw[d1] - (int)psoc_baseline[d1]) < 512) { // 512为经验值
            psoc_baseline[d1] = (psoc_baseline[d1] + psoc_raw[d1]) >> 1;
        }
    }
}

void resetPsoc() {
    gpio_put(GPIO_PSOC_RST, 1);
    sleep_ms(10);
    gpio_put(GPIO_PSOC_RST, 0);
}

void buildBaseline() {
    for(uint8_t st = 0; st < PSOC_BASELINE_SAMPLE_TIME; st++) {
        sleep_ms(15);
        serialCommunicate();
        for(uint8_t i = 0; i < 32; i++) {
            psoc_baseline[i] += (psoc_raw[i] / PSOC_BASELINE_SAMPLE_TIME);
        }
    }
    for(uint8_t i = 0; i < 32; i++) {
        psoc_baseline_init[i] = psoc_baseline[i];
    }
    psoc_raw_0_last = psoc_raw[0];
}

void generateTouchData32() {
    for(uint8_t i = 0; i < 32; i++) {
        int delta = int(psoc_raw[i]) - int(psoc_baseline[i]);
        if(delta < 0) {
            delta = 0;
        }
        // 认为delta不超过16384
        delta >>= 5;
        if(delta < 100)
            switch(i) {
                case 0:
                case 1:
                    delta *= 1.3;
                    break;
                case 2:
                case 3:
                    delta *= 1.3;
                    break;
                case 4:
                case 5:
                    delta *= 1.2;
                    break;
                case 6:
                case 7:
                    delta *= 1.1;
                    break;
                case 8:
                case 9:
                    // delta *= 1.1;
                    break;
                case 10:
                case 11:
                    break;
                case 12:
                case 13:
                    delta *= 0.9;
                    break;
                case 14:
                case 15:
                case 16:
                case 17:
                    delta *= 0.8;
                    break;
                case 18:
                case 19:
                    delta *= 0.9;
                    break;
                case 20:
                case 21:
                    break;
                case 22:
                case 23:
                    // delta *= 1.1;
                    break;
                case 24:
                case 25:
                    delta *= 1.1;
                    break;
                case 26:
                case 27:
                    delta *= 1.2;
                    break;
                case 28:
                case 29:
                    delta *= 1.3;
                    break;
                case 30:
                case 31:
                    delta *= 1.3;
                    break;
                default:
                    break;
            }
        if(i & 1) {
            delta *= 1.1;
        }
        // 屏蔽有问题的区域
        if(i == 31 && (psoc_raw[31] - psoc_baseline_init[31]) > 4096) {
            if(touchData32[0] < 128) {
                touchData32[0] >>= 2;
            }
        }
        if(delta > 255) {
            delta = 255;
        }
        if(ControllerConfig.cfg1 & CFG1_BIT_ENABLE_IIR) {
            uint16_t tmp = touchData32[i] + delta;
            tmp >>= 1;
            if(tmp > 255) {
                tmp = 255;
            }
            touchData32[i] = tmp;
        } else {
            touchData32[i] = delta;
        }
    }
    if(ControllerConfig.cfg1 & CFG1_BIT_ENABLE_MERGE_GAP) {
        for(uint8_t i = 0; i < 30; i++) {
            uint8_t a = touchData32[i];
            uint8_t b = touchData32[i + 1];
            uint8_t tmg = ControllerConfig.threshold_mg;
            if(a + b > tmg) {
                if(a > b) {
                    if(a - b < 10) {
                        touchData32[i] += 20;
                        continue;
                    }
                } else {
                    if(b - a < 10) {
                        touchData32[i] += 20;
                        continue;
                    }
                }
            }
            b = touchData32[i + 2];
            if(a + b > tmg) {
                if(a > b) {
                    if(a - b < 10) {
                        touchData32[i] += 20;
                        continue;
                    }
                } else {
                    if(b - a < 10) {
                        touchData32[i] += 20;
                        continue;
                    }
                }
            }
        }
    }
    for(uint8_t i = 0; i < 32; i++) {
        // 阈值限制
        int16_t t = touchData32[i];
        t -= ControllerConfig.threshold[i];
        if(t < 0) {
            t = 0;
        }
        touchData32[i] = t;
    }
}
