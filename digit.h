#include <windows.h>

class Digit{

public:
	Digit();
	Digit(int x, int y);
	//~Digit();

	bool isOn;
	int posX;
	int posY;
	char value;
	void Draw(HDC &hDC);
};