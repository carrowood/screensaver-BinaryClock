#include <windows.h>
#include "led.h"



//////////////////////////////////////////////////////
//  Led Class
//////////////////////////////////////////////////////

Led::Led() {
	rimSize = 4;
	totalDiameter = 30;
}

void Led::Draw(HDC &hDC, 
			   COLORREF &ledOnColor,
			   COLORREF &ledOffColor,
			   COLORREF &ledRimColor ){

	HBRUSH hbrLEDOff;
	HBRUSH hbrLEDOn;
	HBRUSH hbrLEDOffRim;
	HBRUSH hbrLEDOnRim;
	HRGN hrgnOutter = CreateEllipticRgn(posX + offsetX, 
		posY + offsetY, 
		posX + offsetX + totalDiameter, 
		posY + offsetY + totalDiameter);

	HRGN hrgnInner = CreateEllipticRgn(posX + offsetX +rimSize, 
		posY + offsetY + rimSize, 
		posX + offsetX + totalDiameter-rimSize, 
		posY + offsetY + totalDiameter-rimSize);

	hbrLEDOn = CreateSolidBrush(ledOnColor);
	hbrLEDOnRim = CreateSolidBrush(ledRimColor);
	hbrLEDOff = CreateSolidBrush(ledOffColor);
	hbrLEDOffRim = CreateSolidBrush(RGB(0,0,0));

	//hbrLEDOn = CreateSolidBrush(RGB(9,235,247));
	//hbrLEDOnRim = CreateSolidBrush(RGB(0,90,115));
	//hbrLEDOff = CreateSolidBrush(RGB(0,30,35));
	//hbrLEDOffRim = CreateSolidBrush(RGB(0,0,0));

	if(isOn){
		FillRgn(hDC,hrgnOutter, hbrLEDOnRim);
		FillRgn(hDC,hrgnInner, hbrLEDOn);
	}else{;
		FillRgn(hDC,hrgnOutter, hbrLEDOffRim);
		FillRgn(hDC,hrgnInner, hbrLEDOff);
	}


	DeleteObject(hrgnInner);
	DeleteObject(hbrLEDOff);
	DeleteObject(hrgnOutter);
	DeleteObject(hbrLEDOn);
	DeleteObject(hbrLEDOffRim);
	DeleteObject(hbrLEDOnRim);

}
