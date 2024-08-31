/* Copyright © 2024 Daniel T. Borelli <danieltborelli@gmail.com>
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */
#include <stdint.h>

//////////////////////////////////////////////////

typedef struct state_t state_t;

typedef void (state_enter_cb)(__attribute__((unused)) void *data);
typedef void (state_run_cb)(__attribute__((unused)) void *data);
typedef void (state_exit_cb)(__attribute__((unused)) void *data);

//////////////////////////////////////////////////

void state_create(uint16_t const n);

void state_destroy(void);

void state_set_callback(uint16_t const id, state_enter_cb *enter,
                        state_run_cb *run, state_exit_cb *exit, void* data);

void state_set_current(uint16_t const id);

void state_update(void);

