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
#include <string.h>

MSCButton *MSCGetPressedButton(uint8_t grid[MS_MIN_HEIGHT][MS_MAX_WIDTH]) {
	MSCButton *currentButton = NULL;
	uint8_t x = 0;
	uint8_t y = 0;
	uint8_t w = 0;
	uint8_t h = 0;

	for (int iButton = 0; iButton < MAX_BUTTONS; iButton++) {
		currentButton = buttons[iButton];
		x = currentButton->x;
		y = currentButton->y;
		w = currentButton->w;
		h = currentButton->h;

		w += x;
		h += y;

		for (; y <= h; y++) {
			for (x = currentButton->x; x <= w; x++) {
				if ( (grid[y][x]&0xF0) == TILE_PRESSED ) { return currentButton; }
			}
		}
	}

	return NULL;
}

void MSCSetButtonGrid(uint8_t grid[MS_MIN_HEIGHT][MS_MAX_WIDTH]) {
	// FIXME: Hardcoded nospread tiles.

	memset(grid, TILE_BUTTON, sizeof(uint8_t)*MS_MIN_HEIGHT*MS_MAX_WIDTH);
	memset(grid[2], TILE_NOSPREAD, sizeof(grid[2]));
	memset(grid[6], TILE_NOSPREAD, sizeof(grid[6]));
	for (int i = 0; i < MS_MIN_HEIGHT; i++) {
		grid[i][3] = TILE_NOSPREAD;
		grid[i][7] = TILE_NOSPREAD;
	}
	grid[1][0] = TILE_NOSPREAD;
	grid[1][2] = TILE_NOSPREAD;

	// Num selector
	grid[0][0] = TILE_DRAW;
	grid[0][2] = TILE_DRAW;
	grid[1][1] = TILE_DRAW;

	// Add
	grid[3][1] = TILE_DRAW;
	grid[4][0] = TILE_DRAW;
	grid[4][1] = TILE_DRAW;
	grid[4][2] = TILE_DRAW;
	grid[5][1] = TILE_DRAW;

	// Sub
	grid[7][0] = TILE_DRAW;
	grid[7][1] = TILE_DRAW;
	grid[7][2] = TILE_DRAW;

	// Mul
	grid[3][4] = TILE_DRAW;
	grid[3][6] = TILE_DRAW;
	grid[4][5] = TILE_DRAW;
	grid[5][4] = TILE_DRAW;
	grid[5][6] = TILE_DRAW;

	// Res
	grid[7][4] = TILE_DRAW;
	grid[7][6] = TILE_DRAW;
	grid[8][4] = TILE_DRAW;
	grid[8][6] = TILE_DRAW;

	// Del
	grid[0][5] = TILE_DRAW;
	grid[1][5] = TILE_CROSSED;

	// Clear
	grid[0][8] = TILE_DRAW;
	grid[1][8] = TILE_RED;
}

static void bttnFunRes(int *x, int *y, int *extra) {
	if (lastOp == NULL) { return; }
	lastOp->func(x, y, extra);
}

static void bttnFunMul(int *x, int *y, int *extra) {
	(void)extra;
	*x = *y * *x;
}

static void bttnFunAdd(int *x, int *y, int *extra) {
	(void)extra;
	*x = *y + *x;
}

static void bttnFunSub(int *x, int *y, int *extra) {
	(void)extra;
	*x = *y - *x;
}

static void bttnFunPInc(int *x, int *y, int *pVal) {
	(void)x;
	(void)y;

	(*pVal)++;
	if (*pVal >= NUM_BASE) { *pVal = 0; }
}

static void bttnFunPDec(int *x, int *y, int *pVal) {
	(void)x;
	(void)y;

	(*pVal)--;
	if (*pVal < 0) { *pVal = NUM_BASE-1; }
}

static void bttnFunPSnd(int *x, int *y, int *pVal) {
	(void)y;

	*x *= 10;
	*x += *pVal;
}

static void bttnFunDelete(int *x, int *y, int *extra) {
	(void)y;
	(void)extra;

	*x = (int)(*x/10);
}

static void bttnFunClear(int *x, int *y, int *extra) {
	(void)extra;
	*x = 0;
	*y = 0;
	lastOp = NULL;
}


MSCButton bttnRes		= (MSCButton){&bttnFunRes,	4, 7, 3, 2, false};

MSCButton bttnMul		= (MSCButton){&bttnFunMul,	4, 3, 3, 3, true};
MSCButton bttnAdd		= (MSCButton){&bttnFunAdd,	0, 3, 3, 3, true};
MSCButton bttnSub		= (MSCButton){&bttnFunSub,	0, 7, 3, 2, true};

MSCButton bttnPtrSnd	= (MSCButton){&bttnFunPSnd,	1, 1, 0, 0, false};
MSCButton bttnPtrInc	= (MSCButton){&bttnFunPInc,	2, 0, 0, 0, false};
MSCButton bttnPtrDec	= (MSCButton){&bttnFunPDec,	0, 0, 0, 0, false};

MSCButton bttnDelete	= (MSCButton){&bttnFunDelete,	4, 0, 3, 2, false};
MSCButton bttnClear		= (MSCButton){&bttnFunClear,	8, 0, 1, 2, false};

MSCButton *lastOp = NULL;

MSCButton *buttons[MAX_BUTTONS] = {&bttnRes, &bttnMul, &bttnAdd, &bttnSub, &bttnPtrSnd, &bttnPtrInc, &bttnPtrDec, &bttnDelete, &bttnClear};

