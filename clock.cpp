#include "clock.h"

#define MASK 0x01
#define HORIZSPACE 55
#define VERTSPACE 50

/****************************************************************************

    CLASS: Clock

    PURPOSE:  Holds LED data, draws clock, etc

****************************************************************************/

Clock::Clock(){

	for(int i=0; i<6; i++){
		for(int j=0; j<4; j++){
			Led *l = new Led(i*HORIZSPACE, j*VERTSPACE);
			leds[i][j]  = l;
		}
		Digit *digit = new Digit(i * HORIZSPACE,VERTSPACE * 4);
		digits[i]  = digit;
	}
}

void Clock::Draw(HWND hWnd, bool showDigitalTime){
	HDC hDC = GetDC(hWnd); // Get the DC for the window

	//Erase(hDC);
	UpdateTime();

	for(int i=0; i<6; i++){
		for(int j=0; j<4; j++){
			Led *l = leds[i][j];
			l->Draw(hDC);
		}
		if(showDigitalTime){
			Digit *digit = digits[i];
			digit->Draw(hDC);
		}
	}     
    
	DeleteDC(hDC);

}

void Clock::Erase(HDC hDC){
	for(int i=0; i<6; i++){
		for(int j=0; j<4; j++){
			Led *l = leds[i][j];
			l->Erase(hDC);
		}
		//Digit *digit = digits[i];
		//digit->Draw(hDC);
	}  
}

void Clock::UpdateTime(){
	SYSTEMTIME st;

    GetLocalTime(&st);       // gets current time
	for(int i=0; i<6; i++){
		int value = GetDigitValue(st,i);
		UpdateDigit(i,value);

		Digit *digit = digits[i];
		digit->value = (char) value;
	}     
}

void Clock::UpdateDigit(int digit, int value){

	for(int j=0; j<4; j++){
		int y = ((j-3)*-1);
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


/*
void Clock::EraseScreen(HWND hWnd){
	RECT rc;
	GetClientRect(hWnd, &rc);
	HDC hDC = GetDC(hWnd); // Get the DC for the window
	FillRect(hDC, &rc, (HBRUSH)GetStockObject(BLACK_BRUSH));
	DeleteDC(hDC);
}*/