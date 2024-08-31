/* Copyright © 2024 Daniel T. Borelli <danieltborelli@gmail.com>
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */
#include <string.h>

#include "Tilengine.h"
#include "assets_dir.h"
#include "audio.h"

#include "macro.h"
#include "../resource.h"

//////////////////////////////////////////////////

#ifdef DEBUG
#define debug_mark_used() resource_table[id].used=true;
#else
#define debug_mark_used() (void)0
#endif

extern res_def_t resource_table[ResMax];

#define RES_TABLE_LEN (sizeof(resource_table) / sizeof(*resource_table))

//////////////////////////////////////////////////

static void load_resource(res_id const id);

static char *get_res_type_str(res_id const id);

static char *get_res_id_str(res_id const id);

static void *load_audio(res_type const type, char const *const str);

static void debug_check_res_table(res_id const id);

static void print_references(void);

#ifdef SOME_DAY
static void init_sdl_ttf_font(void);

static void deinit_sdl_ttf_font(void);

static TTF_Font *load_sdl_ttf_font(char const *const name, uint32_t size);
#endif

//////////////////////////////////////////////////

void res_preload_all(void)
{
    WARNING_DBG("%s","loading all the resources..., are you sure to do that?");

    ASSERT_DBG((ResMax <= RES_TABLE_LEN));

#ifdef SOME_DAY
    init_sdl_ttf_font();
#endif

    for (res_id i = 0u; i < ResMax; i++)
    {
        load_resource(i);
    }
}

//////////////////////////////////////////////////

void *res_get(res_id const id)
{
    debug_check_res_table(id);
#ifdef SOME_DAY
    init_sdl_ttf_font();
#endif

    if (NULL != resource_table[id].data)
    {
        return resource_table[id].data;
    }

    load_resource(id);

    debug_mark_used();

    return resource_table[id].data;
}

//////////////////////////////////////////////////

void res_unload_all(void)
{
    MESSAGE_DBG("release all resources (%ld) ...", RES_TABLE_LEN);

    for (res_id id = 0u; id < RES_TABLE_LEN; id++)
    {
        res_unload(id);
    }
#ifdef SOME_DAY
    deinit_sdl_ttf_font();
#endif
    print_references();
}

//////////////////////////////////////////////////

void res_unload(res_id const id)
{
    void *const data = resource_table[id].data;

    if (data)
    {
        switch (resource_table[id].type)
        {
            case ResTypeBitmap:
                TLN_DeleteBitmap(data);
                break;
            case ResTypeTileset:
                TLN_DeleteTileset(data);
                break;
            case ResTypeSpriteset:
                TLN_DeleteSpriteset(data);
                break;
            case ResTypeSequencePack:
                TLN_DeleteSequencePack(data);
                break;
            case ResTypeTilemap:
                TLN_DeleteTilemap(data);
                break;
            case ResTypePalette:
                TLN_DeletePalette(data);
                break;
#ifdef SOME_DAY
            case ResTypeFont:
                TTF_CloseFont(data);
                break;
#endif
            case ResTypeSound:
                Mix_FreeChunk((Mix_Chunk*) data);
                break;
            case ResTypeMusic:
                Mix_FreeMusic((Mix_Music*) data);
                break;
            default:
                ASSERT_DBG(0);
        }
        resource_table[id].data = NULL;
    }
    else
    {
        WARNING_DBG("attempted to free an empty resource, " \
                    "id '%s' '%s' ('%s') used: %d",
                    get_res_id_str(id),
                    resource_table[id].str,
                    get_res_type_str(id),
                    resource_table[id].used);
    }
}

//////////////////////////////////////////////////

#ifdef DEBUG
static void print_references(void)
{
    MESSAGE_DBG("%s", "print references:");

    for (res_id id = 0u; id < RES_TABLE_LEN; id++)
    {
        // res_unload() ya se encarga de notificar
        // los recursos sin usar
        if (resource_table[id].used)
        {
            MESSAGE_DBG("RES: id: '%s' '%s' ('%s') used: %d",
                        get_res_id_str(id),
                        resource_table[id].str,
                        get_res_type_str(id),
                        resource_table[id].used);
        }
    }
}
#else
__attribute__((unused)) static void print_references(void)
{
}
#endif

//////////////////////////////////////////////////

static void load_resource(res_id const id)
{
    char const *const str  = resource_table[id].str;
    res_type const type = resource_table[id].type;
    void *data = NULL;

    switch (type)
    {
        case ResTypeBitmap:
            data = (TLN_Bitmap) TLN_LoadBitmap(str);
            break;
        case ResTypeTileset:
            data = (TLN_Tileset) TLN_LoadTileset(str);
            break;
        case ResTypeSpriteset:
             data = (TLN_Spriteset) TLN_LoadSpriteset(str);
            break;
        case ResTypeSequencePack:
            data = (TLN_SequencePack) TLN_LoadSequencePack(str);
            break;
#ifdef SOME_DAY
        case ResTypeFont:
            ASSERT_DBG(resource_table[id].size > 0);
            data = (TT_Font) load_sdl_ttf_font(str, resource_table[id].size);
            break;
#endif
        case ResTypePalette:
            data = (TLN_Palette) TLN_LoadPalette(str);
            break;
        case ResTypeTilemap:
            data = (TLN_Tilemap) TLN_LoadTilemap(str, NULL);
            break;
        case ResTypeSound:
        case ResTypeMusic: // fallthrow
            data = load_audio(type, str);
            break;
        default:
            ASSERT_DBG(0);
    };

    resource_table[id].data = data;

    ASSERT_MESSAGE((0 != resource_table[id].data),
                   "failed to load resource:"     \
                   "id '%s' '%s' ('%s')",         \
                   get_res_id_str(id), str,       \
                   get_res_type_str(id));
}

//////////////////////////////////////////////////

#ifdef DEBUG
static char *get_res_type_str(res_id const id)
{
    char *str = NULL;

    res_type const type = resource_table[id].type;

#define X(id) if (type == ResType ## id) str = #id;
    LIST_TYPES
#undef X
    return str;
}
#else

__attribute__((unused)) static char *get_res_type_str(res_id const id)
{
    (void) id;
    return NULL;
}
#endif

//////////////////////////////////////////////////

#ifdef DEBUG
static char *get_res_id_str(res_id const id)
{
    char *str = NULL;

#define X(n) if (id == Res ## n) str = #n;
    LIST_RES
#undef X
    return str;
}
#else

__attribute__((unused)) static char *get_res_id_str(res_id const id)
{
    (void) id;
    return NULL;
}
#endif

//////////////////////////////////////////////////

static void *load_audio(res_type const type, char const *const str)
{
    char path [1024] = ASSETS_DIR "/";

    strncat(path, str, sizeof(path)-1);

    void *ret = NULL;

    switch (type)
    {
        case ResTypeSound:
            ret = Mix_LoadWAV(path);
         break;
        case ResTypeMusic:
            ret = Mix_LoadMUS(path);
        break;
        default:
            ASSERT_DBG(0);
    }

    ASSERT_MESSAGE_DBG(NULL != ret, "%s", Mix_GetError());

    return ret;
}

//////////////////////////////////////////////////

#ifdef DEBUG
static void debug_check_res_table(res_id const id)
{
    ASSERT_MESSAGE_DBG(id < RES_TABLE_LEN,
                       "invalid index of 'resource_table[]' "              \
                       "is accessed, id: %d, max: %ld", id, RES_TABLE_LEN);

    for (res_id i = 0u; i < RES_TABLE_LEN; i++)
    {
        if (id == i || !resource_table[i].str )
        {
            continue;
        }

        if (resource_table[id].type == resource_table[i].type)
        {
            if (!strncmp (resource_table[id].str, resource_table[i].str, 100))
            {
                STOP("duplicate resource id of 'resource_table[]':" \
                     "id '%s'=='%s', they share '%s' ('%s'),"       \
                     " must correct it.",
                     get_res_id_str(i),
                     get_res_id_str(id),
                     resource_table[i].str, get_res_type_str(i));
            }
        }
    }
}
#else
__attribute__((unused)) static void debug_check_res_table(res_id const id)
{
    (void) id;
}
#endif

#ifdef SOME_DAY
//////////////////////////////////////////////////
static void init_sdl_ttf_font(void)
{
    if (!TTF_WasInit())
    {
        if (TTF_Init () < 0)
        {
            STOP("(SDL_ttf could not initialize!,error: %s",
                 TTF_GetError());
        }
        MESSAGE_DBG("%s", "init_sdl_ttf_font");
    }
}

//////////////////////////////////////////////////

static void deinit_sdl_ttf_font(void)
{
    if (TTF_WasInit ())
    {
        MESSAGE_DBG("%s", "deinit_sdl_ttf_font");
        TTF_Quit();
    }
    else
    {
        WARNING_DBG("%s", "deinit_sdl_ttf_font when not TTF_WasInit");
    }
}

//////////////////////////////////////////////////

static TTF_Font *load_sdl_ttf_font(char const *const name, uint32_t size)
{
    char path [1024] = ASSETS_DIR "/";

    strncat(path, name, sizeof(path)-1);

    TTF_Font *font = TTF_OpenFont(path, size);

    if (!font)
    {
        WARNING("failed to load font, error: %s", TTF_GetError());

    }
    return font;
}
#endif


