#include <windows.h>
#include "led.h"



//////////////////////////////////////////////////////
//  Led Class
//////////////////////////////////////////////////////

Led::Led() {
	rimSize = 4;
	totalDiameter = 30;
}

void Led::Draw(HDC &hDC){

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
