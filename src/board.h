/* Copyright © 2024 Daniel T. Borelli <danieltborelli@gmail.com>
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 */
#pragma once

#include <stdint.h>

//////////////////////////////////////////////////

enum {
	StateBoardPlay,
	StateBoardIntro,
	StateBoardMenu,
	StateBoardPause,
	StateBoardMax
};

enum {
	TextBoardPause,
	TextBoardMax,
};

//////////////////////////////////////////////////

void board_init(void);
void board_deinit(void);
void board_wait(uint32_t const ticks);

