#include <windows.h>
#include <scrnsave.h>
#include <commctrl.h>

#include "doframe.h"



#define szAppName	"Binary Clock 0.1"
#define szAuthor	"Written by Chris Arrowood, © 2003"
#define szPreview	"Binary Clock"


/* The following globals are defined in scrnsave.lib 
extern HINSTANCE hMainInstance;
extern HWND   hMainWindow;
extern BOOL   fChildPreview;
extern TCHAR  szName[TITLEBARNAMELEN];
extern TCHAR  szAppName[APPNAMEBUFFERLEN];
extern TCHAR  szIniFile[MAXFILELEN];
extern TCHAR  szScreenSaver[22];
extern TCHAR  szHelpFile[MAXFILELEN];
extern TCHAR  szNoHelpMemory[BUFFLEN];
extern UINT   MyHelpMessage;
*/

// A simple routine to draw something on the screen
void PrintError(HWND hWnd, char szErrText[])
{
	HDC hDC = GetDC(hWnd); // Get the DC for the window

	SetBkColor(hDC, RGB(0,0,0));
    SetTextColor(hDC, RGB(255,0,0));

	RECT rc;
	GetClientRect(hWnd, &rc);
	COLORREF g_rgbBackground = RGB(255, 255, 255);
	COLORREF g_rgbCustom[16] = {0};
	HFONT hf;
	long lfHeight;		
	lfHeight = -MulDiv(10, GetDeviceCaps(hDC, LOGPIXELSY), 72);
	hf = CreateFont(lfHeight, 0, 0, 0, 0, TRUE, 0, 0, 0, 0, 0, 0, 0, "Times New Roman");
	DrawText(hDC, szErrText, -1, &rc, DT_SINGLELINE | DT_CENTER | DT_VCENTER);
	DeleteDC(hDC);

}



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


