/* Copyright © 2024 Daniel T. Borelli <danieltborelli@gmail.com>
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */
#include <SDL2/SDL.h>

#include "main.h"
#define RESOURCE_IMPLEMENTATION
#include "resource.h"
#include "assets_dir.h"
#include "config.h"
#include "macro.h"
#include "board.h"
#include "state.h"
#include "audio.h"
#include "Tilengine.h"

engine_t g_engine;

//////////////////////////////////////////////////

// Ir sumando los layers para Tilengine.
enum {
    LayerMax  = TextBoardMax,
   // SpriteMax = ??
};

//////////////////////////////////////////////////

static void frame_callback(int const frame)
{
    g_engine.frames = frame;
    state_update();
}

//////////////////////////////////////////////////

int main (void)
{
    MESSAGE_DBG("%s", PACKAGE_STRING " - debug build");

#ifndef DEBUG
    MESSAGE("%s", PACKAGE_STRING " - release build");
#endif

#ifdef DEVEL
    WARNING("mode developer: %s", ASSETS_DIR);
#endif

    TLN_Init(WIN_W, WIN_H, LayerMax, 0, 0);

#ifdef DEBUG
    TLN_SetLogLevel(TLN_LOG_ERRORS);
#endif

    TLN_CreateWindow(NULL, CWF_S2);

    //~ Opciones: TLN_CRT_APERTURE, TLN_CRT_SHADOW
    TLN_ConfigCRTEffect(TLN_CRT_SHADOW, false);

    TLN_SetLoadPath(ASSETS_DIR);

    TLN_SetFrameCallback(frame_callback);

    audio_init();
    board_init();

    g_engine = (engine_t){.playing = true};

    while (g_engine.playing)
    {
        g_engine.playing = TLN_ProcessWindow();

        TLN_DrawFrame (0);
    }

    res_unload_all();
    board_deinit();
    audio_deinit();

    TLN_DeleteWindow();

    TLN_Deinit();

    MESSAGE("%s","game end");

    exit(EXIT_SUCCESS);
}

