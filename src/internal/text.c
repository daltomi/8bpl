/* Copyright © 2024 Daniel T. Borelli <danieltborelli@gmail.com>
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */
#include <stdlib.h>
#include <stdarg.h>
#include <stddef.h>
#include <wchar.h>

#include "text.h"
#include "macro.h"


//////////////////////////////////////////////////

#define TEXT_BUFFER_LEN 256

//////////////////////////////////////////////////

typedef struct text_t
{
    wchar_t buffer[TEXT_BUFFER_LEN];
    uint32_t count;
    TLN_Tilemap tilemap[];
} text_t;

static text_t *memory = 0;

//////////////////////////////////////////////////

static void draw(uint32_t const id, uint32_t const row,
                 uint32_t column, wchar_t const *const str);


#ifdef DEBUG
static void assert_if_not_valid_mem(void)
{
    ASSERT_DBG(memory != 0);
    ASSERT_DBG(memory->count > 0);
}

#else
__attribute__((unused)) static void assert_if_not_valid_mem(void)
{
}
#endif

//////////////////////////////////////////////////

// Crea un array de todos los textos que se usarán en el juego.
void text_create(uint32_t n_texts)
{
    ASSERT_DBG(n_texts > 0);
    ASSERT_DBG(memory == 0);

    memory = malloc(sizeof(*memory) + sizeof(TLN_Tilemap[n_texts]));

    ASSERT_DBG(NULL != memory);

    memory->count = n_texts;
}

//////////////////////////////////////////////////

void text_destroy(void)
{
    ASSERT_DBG(memory != 0);

    for (uint32_t i = 0U; i < memory->count; ++i)
    {
        TLN_DeleteTilemap(memory->tilemap[i]);
    }

    free(memory);

    memory = 0;

    ASSERT_DBG(memory == 0);
}

//////////////////////////////////////////////////

static void create_tilemap(uint32_t const id, uint32_t const row,
                           uint32_t const column, TLN_Tileset const tileset)
{
    ASSERT_DBG(row > 0U);
    ASSERT_DBG(column > 0U);
    ASSERT_DBG(tileset != 0);

    memory->tilemap[id] = TLN_CreateTilemap(row, column, 0, 0, tileset);

    ASSERT_DBG(memory->tilemap[id] != 0);

    TLN_SetLayerTilemap(id, memory->tilemap[id]);
}

//////////////////////////////////////////////////

void text_set_tileset_resource(uint32_t const id, uint32_t const row,
                               uint32_t const column, res_id const res_id)
{
    assert_if_not_valid_mem();

    TLN_Tileset tileset = (TLN_Tileset)res_get(res_id);

    ASSERT_DBG(tileset != 0);

    create_tilemap(id, row, column, tileset);
}

//////////////////////////////////////////////////


void text_set_tileset(uint32_t const id, uint32_t const row,
                      uint32_t const column, TLN_Tileset const tileset)
{
    assert_if_not_valid_mem();

    create_tilemap(id, row, column, tileset);
}

//////////////////////////////////////////////////

TLN_Tilemap text_get_tilemap(uint32_t const id)
{
    assert_if_not_valid_mem();

    return memory->tilemap[id];
}

//////////////////////////////////////////////////


TLN_Tileset text_get_tileset(uint32_t const id)
{
    assert_if_not_valid_mem();

    return TLN_GetTilemapTileset(memory->tilemap[id]);
}

//////////////////////////////////////////////////

void text_draw(uint32_t const id, uint32_t const row, uint32_t const column,
               wchar_t const *const  str)
{
    assert_if_not_valid_mem();

    ASSERT_DBG(str != 0);

    draw(id, row, column, str);
}

//////////////////////////////////////////////////

void text_draw_format(uint32_t const id, uint32_t const row,
                      uint32_t const column, wchar_t const *const format, ...)
{
    assert_if_not_valid_mem();

    ASSERT_DBG(format != 0);

    wchar_t *const text_buffer_ptr = memory->buffer;

    va_list vl;

    va_start(vl, format);
    vswprintf(text_buffer_ptr, TEXT_BUFFER_LEN, format, vl);
    va_end(vl);
    text_draw(id, row, column, text_buffer_ptr);
}

//////////////////////////////////////////////////

void text_hide(uint32_t const id)
{
    assert_if_not_valid_mem();

    TLN_DisableLayer(id);
}

//////////////////////////////////////////////////

void text_show(uint32_t const id)
{
    assert_if_not_valid_mem();

    TLN_SetLayer(id, 0, text_get_tilemap(id));
}

//////////////////////////////////////////////////

static void draw(uint32_t const id, uint32_t const row,
                 uint32_t column, wchar_t const *const str)
{
    ASSERT_DBG(str);

    TLN_Tilemap const tilemap = memory->tilemap[id];

    ASSERT_DBG(tilemap);

    Tile tile = (Tile){0}; /* valgrind indica un comportamiento
                              posiblemente no definido en Tilengine::Draw.c
                              si no se inicializa a 0.
                           */
    wchar_t const *s = str;

    do
    {
        tile.index = *s++ + 1;

        TLN_SetTilemapTile(tilemap, row, column++, &tile);

    } while (*s);
}

