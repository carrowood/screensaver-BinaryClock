#include "clock.h"

#define MASK 0x01
#define LEDROWS 4
#define LEDCOLUMNS 6


#define szAppName	"Binary Clock 0.4"
#define szAuthor	"Written by Chris Arrowood, © 2003"
#define szPreview	"Binary Clock"


/****************************************************************************

    CLASS: Clock

    PURPOSE:  Holds LED data, draws clock, etc

****************************************************************************/

Clock::Clock(bool isPreviewModeArg, TSaverSettings &ssArg){

	posX =0;
	posY=0;
	deltaValue=1;
	deltaX=deltaValue;
	deltaY=deltaValue;
	isPreviewMode = isPreviewModeArg;
	ss = &ssArg;	

	if(isPreviewMode){
		horizSpace = LEDCOLUMNS *2;
		vertSpace = LEDROWS *2;	
	}else{
		horizSpace = LEDCOLUMNS * 10;
		vertSpace = LEDROWS * 12;	
	}

	frameLength = LEDCOLUMNS * horizSpace;

	if(ss->bShowCheat){
		frameHeight = (LEDROWS + 1) * vertSpace;
	}else{
		frameHeight = LEDROWS * vertSpace;
	}

	//create and position leds
	for(int i=0; i<LEDCOLUMNS; i++){

		for(int j=0; j<LEDROWS; j++){
			Led *l = new Led();
			if(isPreviewMode){
				l->totalDiameter=8;
				l->rimSize=2;	
			}
			l->posX = (i*horizSpace) + ((horizSpace/2)-(l->totalDiameter/2));
			l->posY = (j*vertSpace)  + ((vertSpace/2)-(l->totalDiameter/2));
			leds[i][j]  = l;
		}

		Led *l = leds[i][3];

		int digitPosX = (i*horizSpace) + ((horizSpace/2)-4);
		int digitPosY = (4*vertSpace) + ((vertSpace/2)-(l->totalDiameter/2));;
		Digit *digit = new Digit(digitPosX,digitPosY);
		digits[i]  = digit;
	}
}


void Clock::UpdatePosition(HWND hwnd) {
	RECT rc;
	GetClientRect(hwnd, &rc);

	posX += deltaX;
	posY += deltaY;

	if (posX < 0) {
		posX = 0;
		deltaX = deltaValue;
	} else if (posX + frameLength > rc.right) {
		posX = rc.right - frameLength;
		deltaX = -deltaValue;
	}

	if (posY < 0) {
		posY = 0;
		deltaY = deltaValue;
	} else if (posY + frameHeight > rc.bottom) {
		posY = rc.bottom - frameHeight;
		deltaY = -deltaValue;
	}
}

//////////////////////////////////////////////
// The code below that is not wrapped in <mycode> tags
// comes from the following website to reduce flicker
// http://msdn.microsoft.com/library/default.asp?url=/library/en-us/dngdi/html/msdn_flicker.asp
//////////////////////////////////////////////
void Clock::Draw(HWND hWnd){
	RECT rc;
    HDC hdcMem;
    HBITMAP hbmMem;
	HBITMAP hbmOld;
    HBRUSH hbrBkGnd;


	HDC hDC = GetDC(hWnd); // Get the DC for the window

	//Erase(hDC);
	UpdateTime();
	UpdatePosition(hWnd);



    //
    // Get the size of the client rectangle.
    //

    GetClientRect(hWnd, &rc);

    //
    // Create a compatible DC.
    //

    hdcMem = CreateCompatibleDC(hDC);

    //
    // Create a bitmap big enough for our client rectangle.
    //

    hbmMem = CreateCompatibleBitmap(hDC,
                                    rc.right-rc.left,
                                    rc.bottom-rc.top);

    //
    // Select the bitmap into the off-screen DC.
    //

    hbmOld = (HBITMAP) SelectObject(hdcMem, hbmMem);
	//SelectObject(hdcMem, hbmMem);

    //
    // Erase the background.
    //

    hbrBkGnd = CreateSolidBrush(ss->BackgroundColor);
    FillRect(hdcMem, &rc, hbrBkGnd);
    DeleteObject(hbrBkGnd);


///////////  <my code>

	if(ss->bShowFrame){
		DrawFrame(hdcMem);
	}

	for(int i=0; i<LEDCOLUMNS; i++){
		for(int j=0; j<LEDROWS; j++){
			Led *l = leds[i][j];
			l->offsetX = posX;
			l->offsetY = posY;
			l->Draw(hdcMem, ss->LEDOnColor, ss->LEDOffColor, ss->LEDRimColor);
		}
		if(ss->bShowCheat & !(isPreviewMode)){
			Digit *digit = digits[i];
			digit->offsetX = posX;
			digit->offsetY = posY;
			digit->Draw(hdcMem,ss->CheatColor);
		}
	}     

	if(ss->bShowInfo){
		SetBkMode(hDC,TRANSPARENT);
		SetBkColor(hdcMem, ss->BackgroundColor);
		SetTextColor(hdcMem, RGB(120, 120, 120));
		TextOut(hdcMem, 0, GetSystemMetrics(SM_CYSCREEN) - 40, szAppName, strlen(szAppName));
		TextOut(hdcMem, 0, GetSystemMetrics(SM_CYSCREEN) - 25, szAuthor, strlen(szAuthor));
	}
    
///////////   </my code>

	 //
    // Blt the changes to the screen DC.
    //

    BitBlt(hDC,
           rc.left, rc.top,
           rc.right-rc.left, rc.bottom-rc.top,
           hdcMem,
           0, 0,
           SRCCOPY);

    //
    // Done with off-screen bitmap and DC.
    //

    SelectObject(hdcMem, hbmOld);
    DeleteObject(hbmMem);
    DeleteDC(hdcMem);
	DeleteDC(hDC);

}

void Clock::DrawFrame(HDC hDC){
	RECT rc;
	HBRUSH hbr;

	rc.left = posX;
	rc.top = posY;
	rc.right = posX + frameLength;
	rc.bottom = posY + frameHeight;
	//hbr = CreateSolidBrush(RGB(185,185,185));
	hbr = CreateSolidBrush(ss->FrameColor);
	FillRect(hDC, &rc, hbr);
	DeleteObject(hbr);

}

void Clock::UpdateTime(){
	SYSTEMTIME st;

    GetLocalTime(&st);       // gets current time
	for(int i=0; i<LEDCOLUMNS; i++){
		int value = GetDigitValue(st,i);
		UpdateDigitValue(i,value);

		Digit *digit = digits[i];
		digit->value = (char) value;
	}     
}

void Clock::UpdateDigitValue(int digit, int value){

	for(int j=0; j<LEDROWS; j++){
		int y = ((j-(LEDROWS-1))*-1);
		Led *l = leds[digit][y];
		if ((value >> j) & MASK) {
			l->isOn = true;
		} else {
			l->isOn = false;
		}
		
	}
}

int Clock::GetDigitValue(SYSTEMTIME &st, int digitPosition){

	unsigned short value = 0;

	switch(digitPosition){
	case 0: 		
		if(st.wHour<10){
			return 0;
		}else{
			return st.wHour/10;
		}
		break;
	case 1: 
		if(st.wHour<10){
			return (char) st.wHour;
		}else{
			return st.wHour%10;
		}
		break;
	case 2: 
		if(st.wMinute<10){
			return 0;
		}else{
			return st.wMinute/10;
		}
		break;
	case 3: 
		if(st.wMinute<10){
			return (char) st.wMinute;
		}else{
			return st.wMinute%10;
		}
		break;	
	case 4: 
		if(st.wSecond<10){
			return 0;
		}else{
			return st.wSecond/10;
		}
		break;
	case 5: 
		if(st.wSecond<10){
			return (char) st.wSecond;
		}else{
			return st.wSecond%10;
		}
		break;	
	default:
		return 0;	//oops
	}
}

//sets the timer value
int Clock::SetRefreshFrequency(){
	int milliSecs;
	int iSpeed = (((ss->iSpeed+1)-5)) * (-5);
	

	if (isPreviewMode){
		milliSecs = iSpeed * 20;
	}else{
		milliSecs = iSpeed * 10;
	}

	return milliSecs;
}

