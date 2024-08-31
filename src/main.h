/* Copyright © 2024 Daniel T. Borelli <danieltborelli@gmail.com>
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */
#pragma once
#include <stdint.h>
#include <stdbool.h>

//////////////////////////////////////////////////

#define WIN_W 320
#define WIN_H 180

//////////////////////////////////////////////////

typedef struct engine_t {
    int frames;
    bool playing;
} engine_t;

extern engine_t g_engine;

