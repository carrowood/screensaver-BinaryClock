#include <windows.h>

class Led{

public:
	Led();
	Led(int x, int y);
	//~Led();

	bool isOn;
	int posX;
	int posY;
	void Draw(HDC &hDC);
	void Erase (HDC &hDC);
};