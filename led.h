#include <windows.h>

class Led{
	int totalDiameter;
	int rimSize;


public:
	Led();
	Led(int x, int y);
	//~Led();

	bool isOn;
	int posX;
	int posY;
	int offsetX;
	int offsetY;
	void Draw(HDC &hDC);
	void Erase (HDC &hDC);
	int Width();
};