/*
    MineSweeperCalc Minesweeper calculator demo.
    Copyright (C) 2026

    This program is free software: you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation, either version 3 of the License, or
    (at your option) any later version.

    This program is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.

    You should have received a copy of the GNU General Public License
    along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#ifndef MSC_MEMORY_H
#define MSC_MEMORY_H

#include <windows.h>

#define MS_MIN_HEIGHT 9
#define MS_MAX_WIDTH 32	// Rows are split every 32
// We don't care about the height, since we're not
// using the entierty of the smallest possible grid.

#define ADDR_BASE			0x01000000
#define ADDR_GRID			(ADDR_BASE + 0x5361) //
#define ADDR_COUNTER1 (ADDR_BASE + 0x5194) // 4B, signed, displays -99 - 999
#define ADDR_COUNTER2 (ADDR_BASE + 0x579c) // 4B, signed, displays weird with signs.
#define ADDR_MOUSE		(ADDR_BASE + 0x5118) // vec3i, tileindex x, y, pressed

#define NUM_BASE 10

enum {
	TILE_BUTTON		= 0x0F, // "Covered"
	TILE_PRESSED	= 0x40, // "Uncovered"
	TILE_NOSPREAD	= 0x8F, // Covered bomb, prevents the click of a covered
	// tile from spreading, without being visible con: can stop the game.
	// Alternatives: 0x0E (flag).
	TILE_DRAW			= 0x0D,
	TILE_CROSSED	= 0x0B,
	TILE_RED			= 0x0C,

	TILE_9				= 0x09, // Question mark, close enough.
	TILE_8				= 0x08,
	TILE_7				= 0x07,
	TILE_6				= 0x06,
	TILE_5				= 0x05,
	TILE_4				= 0x04,
	TILE_3				= 0x03,
	TILE_2				= 0x02,
	TILE_1				= 0x01,
	TILE_0				= 0x0A, // Bomb, close enough.
};

// Meta
enum { // Exit codes.
	ERR_NONE		= 0,
	ERR_NO_PROC		= 1,
	ERR_OPEN_FAIL	= 2,
	ERR_NO_MEM		= 4
};

// TODO: Document me.
int MSCWinGetProcHandle(const char *winName, HWND *winBuffer, HANDLE *procBuffer);

#endif

