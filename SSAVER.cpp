

/****************************************************************************

    PROGRAM: SSAVER.C     

    PURPOSE: A bare bones shell for a Win32 screen saver
 

****************************************************************************/

#include <windows.h>            /* required for all Windows applications */
#include <scrnsave.h>
//#include <stdlib.h>
#include <commctrl.h>

#include "resource.h"
#include "ssaver.h"
#include "doframe.h"


#define REGSTR_PATH_CONFIG  ("Software\\GPL\\BeforeDark\\Binary Clock Saver")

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


UINT wTimer = 0;    // Timer id
HWND hwndSpeed = 0;
TSaverSettings; TSaverSettings *ss=NULL;
Clock *clock = NULL;



/*
 * RegisterDialogClasses -- Entry point for registering window classes 
 *                          required by configuration dialog box.
 */
BOOL WINAPI RegisterDialogClasses(HANDLE hInst)
{
	return TRUE;
}

/*
 * ScreenSaverConfigureDialog -- Process the screen saver configuration
 *                               messages for the config dialog
 *
 */
BOOL WINAPI ScreenSaverConfigureDialog(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam)
{

    switch(Msg)
    {

		case WM_INITDIALOG :
			InitSS();

			//how many positions (counting from 0)
			SendDlgItemMessage(hWnd, IDC_SPEED, TBM_SETRANGE,(WPARAM) TRUE,(LPARAM) MAKELONG(0, 4));
			//Sets the initial position
			SendDlgItemMessage(hWnd, IDC_SPEED, TBM_SETPOS,(WPARAM) TRUE, (LPARAM) ss->iSpeed);

			CheckDlgButton ( hWnd, IDC_SHOWCHEAT, ss->bShowCheat ? BST_CHECKED : BST_UNCHECKED );
			CheckDlgButton ( hWnd, IDC_SHOWINFO, ss->bShowConfig ? BST_CHECKED : BST_UNCHECKED );	
			CheckDlgButton ( hWnd, IDC_SHOWFRAME, ss->bShowFrame ? BST_CHECKED : BST_UNCHECKED );


			return FALSE;
        case WM_COMMAND:
			switch(LOWORD(wParam))
            {
                case IDOK:  // Save and exit the dialog
					ss->iSpeed = SendDlgItemMessage ( hWnd, IDC_SPEED, TBM_GETPOS, 0, 0 );
					ss->bShowConfig = (BST_CHECKED == IsDlgButtonChecked ( hWnd, IDC_SHOWINFO ));
					ss->bShowCheat = (BST_CHECKED == IsDlgButtonChecked ( hWnd, IDC_SHOWCHEAT ));
					ss->bShowFrame = (BST_CHECKED == IsDlgButtonChecked ( hWnd, IDC_SHOWFRAME ));
					ss->WriteConfigRegistry(REGSTR_PATH_CONFIG);
				case IDCANCEL:  // Exit the dialog
                //case IDC_EXIT:
					EndDialog(hWnd, 42);
					break;
            }
        break;

        default:
		    return FALSE;
        break;
    }
    return TRUE;
}


				       
/****************************************************************************

    FUNCTION: ScreenSaverProc(HWND, UINT, WPARAM, LPARAM)

    PURPOSE:  Processes screen saver messages

****************************************************************************/

LRESULT CALLBACK ScreenSaverProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{                
	switch (msg) {

	case WM_CREATE:
		InitSS();

	case WM_TIMER:
        // Show a frame of our animation
		DrawFrame(hWnd, *ss, *clock);
		return 0;
	
    case WM_ERASEBKGND:        
		// Seed the random number generator
        srand(GetTickCount());
		
		// Tell windows to send us timer messages at 50ms intervals
        //wTimer = SetTimer(hWnd, 0, 0, NULL);  
		wTimer = SetTimer(hWnd, 0, clock->SetRefreshFrequency(), NULL);
		break;       

    case WM_DESTROY:            /* message: window being destroyed */
		if (wTimer) // Stop our timer if it was created
			KillTimer(hWnd, wTimer); 
		break;              
    }  
    
    return DefScreenSaverProc(hWnd, msg, wParam, lParam); 
}

void InitSS(){
	if(ss==NULL){
		ss=new TSaverSettings();
		ss->ReadConfigRegistry(REGSTR_PATH_CONFIG);
	}

	clock = new Clock(fChildPreview==1, *ss);
}