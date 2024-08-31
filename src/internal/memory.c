/* Copyright © 2024 Daniel T. Borelli <danieltborelli@gmail.com>
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */
/*
    Ref.: http://www.thinkmind.org/download.php?articleid=computation_tools_2012_1_10_80006
*/

#include "memory.h"
#include "macro.h"

//////////////////////////////////////////////////

static memory_t init_default(void);

static void free_custom(void **memory);

//////////////////////////////////////////////////

uint_least32_t mem_get_used_blocks(memory_t const memory)
{
    return memory.blocks - memory.free_blocks;
}

//////////////////////////////////////////////////

uint_least32_t mem_index_from_address(memory_t const *const memory,
                                      uint8_t const* const address)
{
    return (((uint_least32_t) (address - memory->mem_start)) \
                               / memory->size_of_each_block);
}

//////////////////////////////////////////////////

uint8_t *mem_address_from_index(memory_t const *const memory,
                                uint_least32_t const index)
{
    return memory->mem_start + (index * memory->size_of_each_block);
}

//////////////////////////////////////////////////

memory_t mem_create(size_t const size_of_each_block,
                    uint_least32_t const blocks)
{
    ASSERT_DBG(size_of_each_block > sizeof(uint_least32_t));
    ASSERT_DBG(blocks > 0U);

    memory_t new = init_default();

    new.size_of_each_block = size_of_each_block;

    new.blocks = blocks;
    new.mem_start = malloc (size_of_each_block * blocks);
    new.mem_next = new.mem_start;
    new.free_blocks = blocks;

    return new;
}

//////////////////////////////////////////////////

void mem_destroy(memory_t const memory)
{
    ASSERT_DBG(memory.mem_start != 0);

    free_custom((void **) &(memory.mem_start));
}

//////////////////////////////////////////////////

void* mem_allocate(memory_t *const memory)
{
    ASSERT_DBG(memory != NULL);

    if (memory->initialized < memory->blocks)
    {
        uint_least32_t *address = 0;
        address = (uint_least32_t *) mem_address_from_index(memory,
                                                           memory->initialized);
        *address = memory->initialized + 1;
        memory->initialized++;
    }

    void *address = 0;

    if (memory->free_blocks > 0U)
    {
        address = (void*) memory->mem_next;
        memory->free_blocks--;

        if (memory->free_blocks != 0U)
        {
            memory->mem_next = mem_address_from_index(memory,
                                        *((uint_least32_t*) memory->mem_next));
        }
        else
        {
            memory->mem_next = 0;
        }
    }

    if (address == 0)
    {
        STOP("%s","mem_allocate returns 0. Do you try to allocate more"
             "than expected?");
    }

    mem_info(memory);

    return address;
}

//////////////////////////////////////////////////

void mem_deallocate(memory_t *const memory, void *address)
{
    ASSERT_DBG(memory != NULL);

    if (memory->mem_next != 0)
    {
        (*(uint_least32_t*) address) = mem_index_from_address(memory,
                                                              memory->mem_next);
        memory->mem_next = (uint8_t*) address;
    }
    else
    {
        (*(uint_least32_t*)address) = memory->blocks;
        memory->mem_next = (uint8_t*) address;
    }

    memory->free_blocks++;

    mem_info(memory);
}

//////////////////////////////////////////////////

static memory_t init_default(void )
{
    return (memory_t) {
        .blocks = 0U,
        .free_blocks = 0U,
        .size_of_each_block = 0U,
        .initialized = 0U,
        .mem_start = NULL,
        .mem_next = NULL,
    };
}

//////////////////////////////////////////////////

static void free_custom(void **memory)
{
    ASSERT_DBG(memory !=NULL && *memory != NULL);
    free(*memory);
    *memory = 0;
}

//////////////////////////////////////////////////

#ifdef DEBUG
void mem_info(memory_t const *const memory)
{
    ASSERT_DBG(memory != NULL);

    uint_least32_t const blocks = memory->blocks ;
    uint_least32_t const nfree_blocks = memory->free_blocks;
    uint_least32_t const size_of_each_block = memory->size_of_each_block;
    uint_least32_t const initialized = memory->initialized;
    uint8_t const *const mem_start = memory->mem_start;
    uint8_t const *const mem_next = memory->mem_next;

#ifdef __i386__
    MESSAGE_DBG("Memory info\n"
        /*A*/     "%-20s:%lld\n%-20s:%lld\n%-20s:%lld\n%-20s:%lld\n%-20s:%p\n%-20s:%p\n"
        /*B*/     "Memory %llu byte x %zu blocks - Total: %lld bytes\n",
        /*A*/     "blocks", blocks, "free blocks", nfree_blocks, "size blocks", size_of_each_block,
        "initilized", initialized,
        "start", mem_start,
        "next", mem_next,
        /*B*/ size_of_each_block, blocks, size_of_each_block * blocks);
#else
    MESSAGE_DBG("Memory info\n"
        /*A*/     "%-20s:%ul\n%-20s:%ul\n%-20s:%ul\n%-20s:%ul\n%-20s:%p\n%-20s:%p\n"
        /*B*/     "Memory %ul byte x %ul blocks - Total: %ul bytes\n",
        /*A*/     "blocks", blocks, "free blocks", nfree_blocks, "size blocks", size_of_each_block,
        "initilized", initialized,
        "start", mem_start,
        "next", mem_next,
        /*B*/ size_of_each_block, blocks, size_of_each_block * blocks);
#endif
}
#else
void mem_info(memory_t const* const memory)
{ }
#endif
