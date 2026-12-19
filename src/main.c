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

#include "memory.h"
#include "button.h"
#include <windows.h>
#include <stdint.h>

int main() {
	HANDLE msHandle = NULL;
	HWND msWinHandle = NULL;
	int errCode = MSCWinGetProcHandle("Minesweeper", &msWinHandle, &msHandle);
	if (errCode != ERR_NONE) { return errCode; }

	uint8_t grid[MS_MIN_HEIGHT][MS_MAX_WIDTH] = {0};

	uint8_t calcGrid[MS_MIN_HEIGHT][MS_MAX_WIDTH];
	MSCSetButtonGrid(calcGrid);

	int32_t avIndex = 0;
	uint8_t activeValue[NUM_BASE] = {TILE_0, TILE_1, TILE_2, TILE_3, TILE_4, TILE_5, TILE_6, TILE_7, TILE_8, TILE_9};

	int32_t out[2] = {0};
	int32_t resLeft		= 0;
	int32_t resRight	= 0;

	MSCButton *pressedBttn = NULL;

	while(IsWindow(msWinHandle)) {
		ReadProcessMemory(
				msHandle,
				(const void *)ADDR_GRID,
				&grid,
				sizeof(grid),
				NULL
		);

		pressedBttn = MSCGetPressedButton(grid);
		if (pressedBttn == NULL) { goto show_grid; }

		if (pressedBttn->isOp) {
			lastOp = pressedBttn;
			out[1] = out[0];
			out[0] = 0;
		} else {
			pressedBttn->func(&out[0], &out[1], &avIndex);
		}

		show_grid:
		calcGrid[0][1] = activeValue[avIndex];

		out[0] = out[0]%100000;
		resLeft = (int)(out[0]/1000);
		resRight = (out[0]<0?-out[0]:out[0]) % 1000;

		WriteProcessMemory(
				msHandle,
				(void *)ADDR_GRID,
				&calcGrid,
				sizeof(calcGrid),
				NULL
		);

		WriteProcessMemory(
			msHandle,
			(void *)ADDR_COUNTER1,
			&resLeft,
			sizeof(resLeft),
			NULL
		);
		
		WriteProcessMemory(
			msHandle,
			(void *)ADDR_COUNTER2,
			&resRight,
			sizeof(resRight),
			NULL
		);

		// Force re-draw.
		InvalidateRect(msWinHandle, NULL, FALSE);
	}

	CloseHandle(msHandle);
	return ERR_NONE;
}

