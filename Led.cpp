#include <windows.h>
#include "led.h"



//////////////////////////////////////////////////////
//  Led Class
//////////////////////////////////////////////////////
Led::Led() {
	posX = 0;	//position relative to top left of clock frame
	posY = 0;	//position relative to top left of clock frame
	offsetX = 0;
	offsetY = 0;
}

Led::Led(int x, int y) {
	posX = x;
	posY = y;
}

void Led::Draw(HDC &hDC){
	rimSize = 4;
	totalDiameter = 30;

	HBRUSH hbrDark;
	HBRUSH hbrLight;
	HBRUSH hbrBlack;
	HBRUSH hbrMed;
	HRGN hrgnOutter = CreateEllipticRgn(posX + offsetX, 
		posY + offsetY, 
		posX + offsetX + totalDiameter, 
		posY + offsetY + totalDiameter);

	HRGN hrgnInner = CreateEllipticRgn(posX + offsetX +rimSize, 
		posY + offsetY + rimSize, 
		posX + offsetX + totalDiameter-rimSize, 
		posY + offsetY + totalDiameter-rimSize);

	hbrLight = CreateSolidBrush(RGB(9,235,247));
	hbrMed = CreateSolidBrush(RGB(0,90,115));
	hbrDark = CreateSolidBrush(RGB(0,30,35));
	hbrBlack = CreateSolidBrush(RGB(0,0,0));

	if(isOn){
		FillRgn(hDC,hrgnOutter, hbrMed);
		FillRgn(hDC,hrgnInner, hbrLight);
	}else{;
		FillRgn(hDC,hrgnOutter, hbrBlack);
		FillRgn(hDC,hrgnInner, hbrDark);
	}


	DeleteObject(hrgnInner);
	DeleteObject(hbrDark);
	DeleteObject(hrgnOutter);
	DeleteObject(hbrLight);
	DeleteObject(hbrBlack);
	DeleteObject(hbrMed);

}

void Led::Erase (HDC &hDC){
	HBRUSH hbr;
	HRGN hrgn = CreateEllipticRgn(posX + offsetX, 
		posY + offsetY, 
		posX + offsetX + 25, 
		posY + offsetY + 25);

	hbr = CreateSolidBrush(RGB(00,00,00));

	FillRgn(
		  hDC,    // handle to device context
		  hrgn,  // handle to region to be filled
		  hbr  // handle to brush used to fill the region
		);

	DeleteObject(hrgn);
	DeleteObject(hbr);

}

int Led::Width(){
	return totalDiameter;
}
