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

#ifndef MSC_BUTTON_H
#define MSC_BUTTON_H
#include "memory.h"
#include <stdint.h>
#include <stdbool.h>

typedef struct MSCRect {
	uint8_t x;
	uint8_t y;
	uint8_t w;
	uint8_t h;
} MSCRect;

/**
 * @brief Checks whether a byte appears in a grid.
 * @param grid Grid to check.
 * @param bounds Bounds to check within grid.
 * @param state Byte to search for.
 * @return true if found, false if not found.
 */
bool MSCExists(uint8_t grid[MS_MIN_HEIGHT][MS_MAX_WIDTH], MSCRect *bounds, uint8_t state);

#endif

