#include <windows.h>
#include <scrnsave.h>
#include <commctrl.h>

#include "doframe.h"



#define szAppName	"Binary Clock 0.2"
#define szAuthor	"Written by Chris Arrowood, © 2003"
#define szPreview	"Binary Clock"


// Draw my screensaver to the screen here
void DrawFrame(HWND hWnd, TSaverSettings &ss, Clock &clock)
{
	InitCommonControls();

	HDC hDC = GetDC(hWnd); // Get the DC for the window

	if(ss.bShowConfig){
		SetBkColor(hDC, RGB(0, 0, 0));
		SetTextColor(hDC, RGB(120, 120, 120));
		TextOut(hDC, 0, GetSystemMetrics(SM_CYSCREEN) - 40, szAppName, strlen(szAppName));
		TextOut(hDC, 0, GetSystemMetrics(SM_CYSCREEN) - 25, szAuthor, strlen(szAuthor));
	}

	//update pos
	clock.Draw(hWnd, ss.bShowCheat);
	
	DeleteDC(hDC);

}     

