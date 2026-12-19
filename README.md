# MineSweeperCalc
Turning Windows XP Minesweeper into a calculator via runtime memory manipulation.

## Environment & Building
Target OS: Windows XP Service Pack 3  
Compiler: TDM gcc 5.1.0  
`gcc -o msc.exe *.c`  

## Usage
Launch Windows XP Minesweeper (`winmine.exe`).  
Run `msc.exe`.  
![MSC User Guide](https://github.com/x2DA/MineSweeperCalc/blob/main/MSCUserGuide.png)

## Known bugs
The minesweeper game can be "lost" or "won" preventing usage of the calculator, fixable by clicking the smiley face.  
Clicking between the buttons leads to a "lost" state.  

The sign isn't displayed for negative values while the left display doesn't hold a number.  
  
The right-most digit of the right display flickers ocasionally.

