/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright (c) 2026 Catium2006
 */

#include <stdint-gcc.h>

// must fit into psoc firmware
#define PSOC_BR 115200

// 15ms per sample
#define PSOC_BASELINE_SAMPLE_TIME 8

void initPsoc();

void unpackPsoc();

void resetPsoc();

void buildBaseline();

void generateTouchData32();