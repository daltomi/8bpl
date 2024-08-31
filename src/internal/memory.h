/* Copyright © 2024 Daniel T. Borelli <danieltborelli@gmail.com>
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */
/*
    Ref.: http://www.thinkmind.org/download.php?articleid=computation_tools_2012_1_10_80006
*/
#pragma once
#include <stdint.h>
#include <stddef.h>

//////////////////////////////////////////////////

typedef struct memory_t
{
    uint_least32_t blocks;
    uint_least32_t free_blocks;
    uint_least32_t size_of_each_block;
    uint_least32_t initialized;
    uint8_t *mem_start;
    uint8_t *mem_next;
} memory_t;

//////////////////////////////////////////////////

uint_least32_t mem_get_used_blocks(memory_t const memory);

memory_t mem_create(size_t const size_of_each_block,
                    uint_least32_t const blocks);

void mem_destroy(memory_t const memory);

void *mem_allocate(memory_t *const memory);

void mem_deallocate(memory_t *const memory, void *address);

uint_least32_t mem_index_from_address(memory_t const *const memory,
                                      uint8_t const *address);

uint8_t *mem_address_from_index(memory_t const *const memory,
                                uint_least32_t const index);

void mem_info(memory_t const *const memory);

void mem_free(void **memory);

