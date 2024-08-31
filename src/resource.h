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


/////////////Público, modificar aquí//////////////
// - Definición ID de los recursos del juego.
// - Cada identificador debe tener un significado
//   absoluto al recurso definido.
//
//   Por ejemplo, si se tiene 2 tilemap's uno para
//   el fondo y otro para el primer plano, los
//   nombres de los identificadores deben indicar
//   eso:
//   ResTilemapFore
//   ResTilemapBack
//   Un nombre como ResFore no es absoluto.
//   ¿que es? ¿un id a una paleta de color? :-)
//
//   Actualice, al final de éste mismo archivo,
//   las definiciones de los recursos, vea:
//   'resource_table[]'
//
// Importante: LIST_RES es una macro de expansión,
// si crea un identificador SoundCat se
// expandirá como ResSoundCat
#define LIST_RES        \
    X(TilesetFont0)     \
    X(PaletteFont0)     \
    X(SoundPause)       \
    X(Max)

//////////////////////////////////////////////////


///////////// Privado, no modificar //////////////
#define X(id) Res ## id,
typedef enum res_id { LIST_RES } res_id;
#undef X
#define LIST_TYPES      \
    X(Bitmap)           \
    X(Sound)            \
    X(Music)            \
    X(Tileset)          \
    X(Tilemap)          \
    X(Spriteset)        \
    X(SequencePack)     \
    X(Palette)

#define X(id) ResType ## id,
typedef enum res_type { LIST_TYPES } res_type;
#undef X
typedef struct res_def_t {
#ifdef DEBUG
    bool used;
#endif
   res_type const type;
   void *data;
   char const *const str;
} res_def_t;

//////////////////////////////////////////////////

void res_preload_all(void);

void *res_get(res_id const id);

void res_unload(res_id const id);

void res_unload_all(void);

//////////////////////////////////////////////////

#ifdef RESOURCE_IMPLEMENTATION

///////////// Público, modificar aquí ////////////
// Definir aquí los recursos usando la estructura
//
// { .type ,  .str }
//
//  Donde el campo .type puede ser los siguientes :
//
//      ResTypeTilemap        - soportado por Tilengine
//      ResTypeTileset        - soportado por Tilengine
//      ResTypePalette        - soportado por Tilengine
//      ResTypeBitmap         - soportado por Tilengine
//      ResTypeSpriteset      - soportado por Tilengine
//      ResTypeSequencePack   - soportado por Tilengine
//      ResTypeSound          - soportado por SDL2 Mixer
//      ResTypeMusic          - soportado por SDL2 Mixer

//
//  El campo .str es el nombre del recurso; la ubicación está
//  indicada en 'assets_dir.h'
//  Puede indicar el nombre de un sub-directorio si lo desea como
//  'escalera/medera.wav'
//
//
res_def_t resource_table[ResMax] = {
   [ResTilesetFont0] = {.type = ResTypeTileset, .str = "font0.tsx"},
   [ResPaletteFont0] = {.type = ResTypePalette, .str = "white0.act"},
   [ResSoundPause]   = {.type = ResTypeSound,   .str = "sound/pause.wav"},
};

#endif // RESOURCE_IMPLEMENTATION

