#include <windows.h>
#include "digit.h"



//////////////////////////////////////////////////////
//  Digit Class
//////////////////////////////////////////////////////
Digit::Digit() {
	posX = 0;	//position relative to top left of clock frame
	posY = 0;	//position relative to top left of clock frame
	offsetX = 0;
	offsetY = 0;
	value = 0;
}

Digit::Digit(int x, int y) {
	posX = x;
	posY = y;
	value = 0;
}

void Digit::Draw(HDC &hDC){

	//SetBkColor(hDC, RGB(0, 0, 0));
	SetTextColor(hDC, RGB(50, 255, 50));
	SetBkMode(hDC,TRANSPARENT);

    char c[1];
	itoa(value,c,10);
	TextOut(hDC, posX + offsetX, posY + offsetY, c, strlen(c));

}
