#include <windows.h>

class TSaverSettings{ 

public:

// Constructors and Destructors
	TSaverSettings();
	//Track(Float_t mass, Float_t energy =0.);
	~TSaverSettings();
	bool  bShowInfo;     // do we want to show ss info on screen as it runs?
	bool  bShowCheat;      // display digital time as well as binary
	bool  bShowFrame;		//show frame around the clock?
	int	  iSpeed;
	COLORREF  FrameColor;
	COLORREF  LEDOnColor;
	COLORREF  LEDOffColor;
	COLORREF  LEDRimColor;
	COLORREF  BackgroundColor;
	COLORREF  CheatColor;

	void ReadConfigRegistry(char szRegPath[]);
	void WriteConfigRegistry(char szRegPath[]);
	void SetDefaults();
	

};