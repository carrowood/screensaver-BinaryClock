#include "led.h"
#include "digit.h"
#include <windows.h>

class Clock{
	Led *leds[6][4];
	Digit *digits[6];
	void UpdateTime();
	void UpdateDigit(int digit, int value);
	int GetDigitValue(SYSTEMTIME &st, int digit);
	void Erase(HDC hDC);

public:	
	Clock();
	/*
	http://inspira.by.ru/ironwork/msvcppsix.html

	The VC++6.0 ompiler does not support in-place initialization of static const 
	integral member data as specified in the C++ standard (section 9.2)
	BUG: C2258 and C2252 on in Place Initialization of Static Const Members, 
	See: Knowledge base ID: Q241569

	const int horizSpace = 0;
	const int verticalSpace = 0;

	error C2252: 'horizSpace' : pure specifier can only be specified for functions
	error C2252: 'verticalSpace' : pure specifier can only be specified for functions
	*/

	void Draw(HWND hWnd, bool showDigitalTime);

};