#include <windows.h>

class Led{

public:
	Led();
	//~Led();

	bool isOn;
	int posX;
	int posY;
	int offsetX;
	int offsetY;
	void Draw(HDC &hDC, COLORREF &ledOnColor,COLORREF &ledOffColor, COLORREF &ledRimColor );
	int totalDiameter;
	int rimSize;
};