/* Copyright © 2024 Daniel T. Borelli <danieltborelli@gmail.com>
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */
#include "audio.h"
#include "macro.h"

//////////////////////////////////////////////////

enum {
    Freq    = 22050,    //calidad radiofónica
    Format  = MIX_DEFAULT_FORMAT,
    Channel = 2,
    Chunk   = 2048,     // probar con 4096 si existe "lag"
};

//////////////////////////////////////////////////

void audio_init(void)
{
    if (Mix_OpenAudio(Freq, Format, Channel, Chunk) < 0)
    {
      STOP("Could not initialize Mix_OpenAudio:%s", Mix_GetError());
    }
}

//////////////////////////////////////////////////

void audio_deinit(void)
{
    Mix_CloseAudio();
    Mix_Quit();
}

