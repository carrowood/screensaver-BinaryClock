#include <windows.h>
#include "digit.h"



//////////////////////////////////////////////////////
//  Digit Class
//////////////////////////////////////////////////////
Digit::Digit() {
	posX = 0;
	posY = 0;
	value = 0;
}

Digit::Digit(int x, int y) {
	posX = x;
	posY = y;
	value = 0;
}

void Digit::Draw(HDC &hDC){

	SetBkColor(hDC, RGB(0, 0, 0));
	SetTextColor(hDC, RGB(50, 255, 50));

    char c[1];
	itoa(value,c,10);
	TextOut(hDC, posX, posY, c, strlen(c));

}
