#include <windows.h>
#include "led.h"



//////////////////////////////////////////////////////
//  Led Class
//////////////////////////////////////////////////////
Led::Led() {
	posX = 0;
	posY = 0;
}

Led::Led(int x, int y) {
	posX = x;
	posY = y;
}

void Led::Draw(HDC &hDC){
	int rimSize = 4;
	int totalSize = 30;

	HBRUSH hbrDark;
	HBRUSH hbrLight;
	HBRUSH hbrBlack;
	HRGN hrgnOutter = CreateEllipticRgn(posX, posY, posX + totalSize, posY + totalSize);
	HRGN hrgnInner = CreateEllipticRgn(posX+rimSize, posY+rimSize, posX + totalSize-rimSize, posY + totalSize-rimSize);

	hbrLight = CreateSolidBrush(RGB(9,235,247));
	hbrDark = CreateSolidBrush(RGB(0,90,115));
	hbrBlack = CreateSolidBrush(RGB(0,30,35));

	if(isOn){
		FillRgn(hDC,hrgnOutter, hbrDark);
		FillRgn(hDC,hrgnInner, hbrLight);
	}else{;
		FillRgn(hDC,hrgnOutter, hbrBlack);
	}


	DeleteObject(hrgnInner);
	DeleteObject(hbrDark);
	DeleteObject(hrgnOutter);
	DeleteObject(hbrLight);
	DeleteObject(hbrBlack);

}

void Led::Erase (HDC &hDC){
	HBRUSH hbr;
	HRGN hrgn = CreateEllipticRgn(posX, posY, posX + 25, posY + 25);

	hbr = CreateSolidBrush(RGB(00,00,00));

	FillRgn(
		  hDC,    // handle to device context
		  hrgn,  // handle to region to be filled
		  hbr  // handle to brush used to fill the region
		);

	DeleteObject(hrgn);
	DeleteObject(hbr);

}
