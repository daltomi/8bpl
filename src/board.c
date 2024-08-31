/* Copyright © 2024 Daniel T. Borelli <danieltborelli@gmail.com>
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */
#include <wchar.h>
#include "board.h"
#include "state.h"
#include "text.h"
#include "resource.h"
#include "audio.h"
#include "macro.h"
#include "main.h"
#include "Tilengine.h"

//////////////////////////////////////////////////

static void play_enter(void *data);
static void play_run(void *data);
static void play_exit(void *data);

static void pause_enter(void *data);
static void pause_run(void *data);
static void pause_exit(void *data);

static void intro_enter(void *data);
static void intro_run(void *data);
static void intro_exit(void *data);

static void menu_enter(void *data);
static void menu_run(void *data);
static void menu_exit(void *data);

//////////////////////////////////////////////////

void board_init(void)
{
    text_create(TextBoardMax);

    text_set_tileset_resource(TextBoardPause, WIN_H / 8, WIN_W / 8,
                              ResTilesetFont0);

    TLN_SetLayerPalette(TextBoardPause, res_get(ResPaletteFont0));

    text_draw_format(TextBoardPause, WIN_H / 22,  WIN_W / 16 - 5,
                     L"\xAE %ls \xAF", L"PAUSA");

    text_draw_format(TextBoardPause, WIN_H / 22 + 4  ,  WIN_W / 16 - 14,
                     L"%ls", L"Alt+Enter = fullscreen");

    text_draw_format(TextBoardPause, WIN_H / 22 + 5  ,  WIN_W / 16 - 14,
                     L"%ls", L"Backspace = toogle crt effect");
    text_hide(TextBoardPause);

    state_create(StateBoardMax);

    state_set_callback(StateBoardPlay,
                       play_enter,
                       play_run,
                       play_exit,
                       NULL);

    state_set_callback(StateBoardIntro,
                       intro_enter,
                       intro_run,
                       intro_exit,
                       NULL);

    state_set_callback(StateBoardMenu,
                       menu_enter,
                       menu_run,
                       menu_exit,
                       NULL);

    state_set_callback(StateBoardPause,
                       pause_enter,
                       pause_run,
                       pause_exit,
                       NULL);

    state_set_current(StateBoardPlay);
}

//////////////////////////////////////////////////

void board_deinit(void)
{
    text_destroy();
    state_destroy();
}

//////////////////////////////////////////////////

void board_wait(uint32_t const ticks)
{
    uint32_t const start = TLN_GetTicks();

    while ((TLN_GetTicks() - start)  < ticks)
    {
        TLN_ProcessWindow();
    }
}

//////////////////////////////////////////////////

static void play_enter(void *data)
{
    (void)data;
}

//////////////////////////////////////////////////

static void play_run(void *data)
{
    (void)data;

    if (!TLN_WindowHaveFocus())
    {
        state_set_current(StateBoardPause);
    }
}

//////////////////////////////////////////////////

static void play_exit(void *data)
{
    (void)data;
}

//////////////////////////////////////////////////

static void pause_enter(void *data)
{
    (void)data;

    text_show(TextBoardPause);

    int const r = Mix_PlayChannel(-1, res_get(ResSoundPause), 0);

    ASSERT_MESSAGE_DBG(r != -1, "couldn't play audio:%s", Mix_GetError());
}

//////////////////////////////////////////////////

static void pause_run(void *data)
{
    (void)data;

    if (TLN_WindowHaveFocus())
    {
        state_set_current (StateBoardPlay);
    }

    if (g_engine.frames % 60 == 0)
    {

        text_draw_format(TextBoardPause, WIN_H / 22,  WIN_W / 16 - 5,
                         L"\xAE %ls \xAF", L"PAUSA");
    }
    else if (g_engine.frames % 30 == 0)
    {

        text_draw_format(TextBoardPause, WIN_H / 22,  WIN_W / 16 - 5,
                         L"\xAE %ls \xAF", L"-----");
    } else {}
}

//////////////////////////////////////////////////

static void pause_exit(void *data)
{
    (void)data;

    text_hide(TextBoardPause);

    res_unload(ResSoundPause);
}

//////////////////////////////////////////////////

static void intro_enter(void *data)
{
    (void)data;
}

//////////////////////////////////////////////////

static void intro_run(void *data)
{
    (void)data;
}

//////////////////////////////////////////////////

static void intro_exit(void *data)
{
    (void)data;
}

//////////////////////////////////////////////////

static void menu_enter(void *data)
{
    (void)data;
}

//////////////////////////////////////////////////

static void menu_run(void *data)
{
    (void)data;
}

//////////////////////////////////////////////////

static void menu_exit(void *data)
{
    (void)data;
}

