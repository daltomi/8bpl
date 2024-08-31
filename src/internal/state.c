/* Copyright © 2024 Daniel T. Borelli <danieltborelli@gmail.com>
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */
#include "state.h"
#include "macro.h"

//////////////////////////////////////////////////

typedef struct callback_t {
    state_enter_cb *enter;
    state_run_cb *run;
    state_exit_cb *exit;
    void *data;
} callback_t;

typedef struct state_t {
    callback_t *prev;
    callback_t *curr;
    uint16_t count;
    callback_t callback[];
} state_t;

static state_t *memory;

//////////////////////////////////////////////////

static void assert_if_not_valid(uint16_t const id);

//////////////////////////////////////////////////


void state_create(uint16_t const n)
{
    ASSERT_DBG(memory == NULL);
    ASSERT_DBG(n >= 1);

    memory = malloc(sizeof(*memory) + sizeof(callback_t[n]));

    ASSERT_DBG(NULL != memory);

    memory->count = n;
}

//////////////////////////////////////////////////

void state_destroy(void)
{
    ASSERT_DBG(memory != NULL);
    free(memory);
    memory = NULL;
}

//////////////////////////////////////////////////

void state_set_callback(uint16_t const id,
                        state_enter_cb *enter,
                        state_run_cb *run,
                        state_exit_cb *exit,
                        void *data)
{
    assert_if_not_valid(id);

    ASSERT_DBG(enter != NULL);
    ASSERT_DBG(run != NULL);
    ASSERT_DBG(exit != NULL);

    callback_t *const cb = &memory->callback[id];

    cb->enter = enter;
    cb->run = run;
    cb->exit = exit;
    cb->data = data;
}

//////////////////////////////////////////////////

void state_set_current(uint16_t const id)
{
    assert_if_not_valid(id);

    memory->prev = memory->curr;
    memory->curr = &memory->callback[id];

    if (memory->prev != NULL)
    {
        memory->prev->exit(memory->prev->data);
    }

    memory->curr->enter(memory->curr->data);
}

//////////////////////////////////////////////////

void state_update(void)
{
    ASSERT_DBG(memory != NULL);
    ASSERT_DBG(memory->curr != NULL);

    memory->curr->run(memory->curr->data);
}

//////////////////////////////////////////////////

#ifdef DEBUG
static void assert_if_not_valid(uint16_t const id)
{
    ASSERT_DBG(memory != NULL);
    ASSERT_DBG(id < memory->count);
}

#else
__attribute__((unused)) static void assert_if_not_valid(uint16_t const id)
{
    (void)id;
}
#endif


