#include <windows.h>
#include <scrnsave.h>
#include <commctrl.h>

#include "doframe.h"


// Draw my screensaver to the screen here
void DrawFrame(HWND hWnd, TSaverSettings &ss, Clock &clock)
{
	InitCommonControls();

	HDC hDC = GetDC(hWnd); // Get the DC for the window

	//update pos
	clock.Draw(hWnd);
	
	DeleteDC(hDC);

}     

