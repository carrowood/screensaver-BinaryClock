#include <windows.h>

class Digit{

public:
	Digit();
	Digit(int x, int y);
	//~Digit();

	bool isOn;
	int posX;
	int posY;
	int offsetX;
	int offsetY;
	char value;
	void Draw(HDC &hDC, COLORREF color);
};