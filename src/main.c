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
#include <string.h>

#define MAX_BUTTONS 9

/**
 * @brief Gets the handle of a process by a window name.
 * ! THE HANDLE MUST BE CLOSED WITH 'CloseHandle()' !
 * @param winName Name of the handle.
 * @param winBuffer Buffer to return the window handle to.
 * @param procBuffer Buffer to return the handle to.
 * @return Exit code.
 */
int MSCWinGetProcHandle(const char *winName, HWND *winBuffer, HANDLE *procBuffer);

enum { // operation
	OP_NONE = 0,
	OP_ADD	= 1,
	OP_SUB	= 2,
	OP_MUL	= 3
};

int main() {
	HANDLE msHandle = NULL;
	HWND msWinHandle = NULL;
	int errCode = MSCWinGetProcHandle("Minesweeper", &msWinHandle, &msHandle);
	if (errCode != ERR_NONE) { return errCode; }

	uint8_t grid[MS_MIN_HEIGHT][MS_MAX_WIDTH] = {0};

	uint8_t calcGrid[MS_MIN_HEIGHT][MS_MAX_WIDTH];
	memset(calcGrid, TILE_BUTTON, sizeof(calcGrid));
	memset(calcGrid[2], TILE_NOSPREAD, sizeof(calcGrid[2]));
	memset(calcGrid[6], TILE_NOSPREAD, sizeof(calcGrid[6]));
	for (int i = 0; i < MS_MIN_HEIGHT; i++) {
		calcGrid[i][3] = TILE_NOSPREAD;
		calcGrid[i][7] = TILE_NOSPREAD;
	}
	calcGrid[1][0] = TILE_NOSPREAD;
	calcGrid[1][2] = TILE_NOSPREAD;

	// Num selector
	calcGrid[0][0] = TILE_DRAW;
	calcGrid[0][2] = TILE_DRAW;
	calcGrid[1][1] = TILE_DRAW;

	// Add
	calcGrid[3][1] = TILE_DRAW;
	calcGrid[4][0] = TILE_DRAW;
	calcGrid[4][1] = TILE_DRAW;
	calcGrid[4][2] = TILE_DRAW;
	calcGrid[5][1] = TILE_DRAW;

	// Sub
	calcGrid[7][0] = TILE_DRAW;
	calcGrid[7][1] = TILE_DRAW;
	calcGrid[7][2] = TILE_DRAW;

	// Mul
	calcGrid[3][4] = TILE_DRAW;
	calcGrid[3][6] = TILE_DRAW;
	calcGrid[4][5] = TILE_DRAW;
	calcGrid[5][4] = TILE_DRAW;
	calcGrid[5][6] = TILE_DRAW;

	// Res
	calcGrid[7][4] = TILE_DRAW;
	calcGrid[7][6] = TILE_DRAW;
	calcGrid[8][4] = TILE_DRAW;
	calcGrid[8][6] = TILE_DRAW;

	// Del
	calcGrid[0][5] = TILE_DRAW;
	calcGrid[1][5] = TILE_CROSSED;

	// Clear
	calcGrid[0][8] = TILE_DRAW;
	calcGrid[1][8] = TILE_RED;

	MSCRect bttnDecVal 	= (MSCRect){0, 0, 0, 0};
	MSCRect bttnSendVal = (MSCRect){1, 1, 0, 0};
	MSCRect bttnIncVal	= (MSCRect){2, 0, 0, 0};

	MSCRect bttnDelete	= (MSCRect){4, 0, 3, 2};
	MSCRect bttnClear		= (MSCRect){8, 0, 0, 2};

	MSCRect bttnAdd	= (MSCRect){0, 3, 3, 3};
	MSCRect bttnMul	= (MSCRect){4, 3, 3, 3};
	MSCRect bttnSub	= (MSCRect){0, 7, 3, 2};
	MSCRect bttnRes	= (MSCRect){4, 7, 3, 2};

	MSCRect *buttons[MAX_BUTTONS] = {
		&bttnDecVal, &bttnIncVal, &bttnSendVal, &bttnDelete,
		&bttnClear, &bttnAdd, &bttnMul, &bttnSub, &bttnRes
	};

	int32_t avIndex = 0;
	uint8_t activeValue[NUM_BASE] = {TILE_0, TILE_1, TILE_2, TILE_3, TILE_4, TILE_5, TILE_6, TILE_7, TILE_8, TILE_9};

	uint8_t operation = OP_NONE;
	int32_t out[2] = {0};
	int32_t resLeft		= 0;
	int32_t resRight	= 0;

	MSCRect *pressedBttn = NULL;

	while(1) {
		ReadProcessMemory(
				msHandle,
				(const void *)ADDR_GRID,
				&grid,
				sizeof(grid),
				NULL
		);

		int i = 0;
		for (i; i < MAX_BUTTONS; i++) {
			if ( MSCExists(grid, buttons[i], TILE_PRESSED) ) { break; }
		}
		pressedBttn = buttons[i];

		if (pressedBttn == &bttnDecVal) {
			avIndex--;
			if (avIndex < 0) { avIndex = NUM_BASE; }
			goto send_grid;
		}

		if (pressedBttn == &bttnIncVal) {
			avIndex++;
			if (avIndex >= NUM_BASE) { avIndex = 0; }
			goto send_grid;
		}

		if (pressedBttn == &bttnSendVal) {
			out[0] *= 10;
			out[0] += avIndex;
			goto send_grid;
		}

		if (pressedBttn == &bttnDelete) {
			out[0] = (int)(out[0]/10);
			goto send_grid;
		}

		if (pressedBttn == &bttnClear) {
			out[0] = 0;
			out[1] = 0;
			operation = OP_NONE;
			goto send_grid;
		}

		if (pressedBttn == &bttnAdd) {
			operation = OP_ADD;
			goto sent_op;
		}
		
		if (pressedBttn == &bttnSub) {
			operation = OP_SUB;
			goto sent_op;
		}
		
		if (pressedBttn == &bttnMul) {
			operation = OP_MUL;
			goto sent_op;
		}

		if (pressedBttn == &bttnRes) {
			switch (operation) {
				case OP_ADD:
					out[0] = out[1] + out[0];
				goto send_grid;

				case OP_SUB:
					out[0] = out[1] - out[0];
				goto send_grid;

				case OP_MUL:
					out[0] = out[1] * out[0];
				goto send_grid;
			}

			goto send_grid;
		}

		goto send_grid;
		sent_op:
		out[1] = out[0];
		out[0] = 0;

		send_grid:
		calcGrid[0][1] = activeValue[avIndex];

		out[0] = out[0]%100000;

		resLeft = (int)(out[0]/1000);
		resRight = (out[0]<out[0]?-out[0]:out[0]) % 1000;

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

int MSCWinGetProcHandle(const char *winName, HWND *winBuffer, HANDLE *procBuffer) {
	HWND winHandle = FindWindowA(winName, NULL);
	if (!winHandle) { return ERR_NO_PROC; }

	DWORD pid = 0;
	GetWindowThreadProcessId(winHandle, &pid);
	if (pid == 0) { return ERR_NO_PROC; } // What are the chances?

	HANDLE procHandle = OpenProcess(
			PROCESS_VM_READ | PROCESS_VM_WRITE | PROCESS_VM_OPERATION,
			FALSE,
			pid
	);
	if (!procHandle) { return ERR_OPEN_FAIL; }

	*winBuffer = winHandle;
	*procBuffer = procHandle;
	return ERR_NONE;
}

