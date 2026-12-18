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

#include "button.h"
#include "memory.h"
#include <stdint.h>
#include <stdbool.h>

bool MSCExists(uint8_t grid[MS_MIN_HEIGHT][MS_MAX_WIDTH], MSCRect *bounds, uint8_t state) {
	uint8_t y = bounds->y;
	uint8_t x = bounds->x;
	uint8_t w = bounds->w;
	uint8_t h = bounds->h;
	w += x;
	h += y;

	for (y; y <= h; y++) {
		for (x; x <= w; x++) {
			if ( (grid[y][x]&0xF0) == state) { return true; }
		}
	}

	return false;
}

