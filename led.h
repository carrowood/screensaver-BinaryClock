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
	void Draw(HDC &hDC);
	int totalDiameter;
	int rimSize;
};