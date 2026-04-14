/*
 * Copyright 2025-2026 Great Scott Gadgets <info@greatscottgadgets.com>
 *
 * This file is part of HackRF.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2, or (at your option)
 * any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; see the file COPYING.  If not, write to
 * the Free Software Foundation, Inc., 51 Franklin Street,
 * Boston, MA 02110-1301, USA.
 */

#include "board.h"

#include "impl_max2831.h"
#include "impl_max2837.h"
#include "impl_max2839.h"


// - platform_detect ----------------------------------------------------------

#if defined(UNIVERSAL)
#define PRALINE 1
#define HACKRF_ONE 1
#endif

typedef enum {
	BOARD_ID_PRALINE,
	BOARD_ID_HACKRF_ONE_R9,
	BOARD_ID_HACKRF_ONE_OG,
} board_id_t;

#if defined(HACKRF_ONE)
board_id_t board_id = BOARD_ID_HACKRF_ONE_R9;
#elif defined(PRALINE)
board_id_t board_id = BOARD_ID_PRALINE;
#endif


// - global impl instances - unused gets stripped out by linker --------------

static impl_max2831_t instance_max2831;
static impl_max2837_t instance_max2837;
static impl_max2839_t instance_max2839;


static board_t board;

board_t* board_init() {
	// max283x
	switch (board_id) {
#if defined(PRALINE)
	case BOARD_ID_PRALINE:
	board.dyn_max283x = impl_max2831_new(&instance_max2831);
		break;
#endif
#if defined(HACKRF_ONE)
	case BOARD_ID_HACKRF_ONE_OG:
		board.dyn_max283x = impl_max2837_new(&instance_max2837);
		break;
	case BOARD_ID_HACKRF_ONE_R9:
		board.dyn_max283x = impl_max2839_new(&instance_max2839);
		break;
#endif
	default:
		break;
	}

	// mixer
	// ...

	return &board;
}
