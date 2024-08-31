/* Copyright © 2024 Daniel T. Borelli <danieltborelli@gmail.com>
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */
#pragma once
#include <stdint.h>
#include "Tilengine.h"
#include "../resource.h"

//////////////////////////////////////////////////

// Crea un array de todos los textos que se usarán en el juego.
void text_create(uint32_t n_texts);

void text_destroy(void);

void text_set_tileset_resource(uint32_t const id, uint32_t const row,
                               uint32_t const column, res_id const res_id);

void text_set_tileset(uint32_t const id, uint32_t const row,
                      uint32_t const column, TLN_Tileset const tileset);

TLN_Tileset text_get_tileset(uint32_t const id);

TLN_Tilemap text_get_tilemap(uint32_t const id);

void text_hide(uint32_t const id);

void text_show(uint32_t const id);

void text_draw(uint32_t const id, uint32_t const row, uint32_t const column,
               wchar_t const *const str);

void text_draw_format(uint32_t const id, uint32_t const row,
                      uint32_t const column, wchar_t const *const format, ...);

