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
#include <windows.h>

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

