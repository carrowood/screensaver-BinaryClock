
#include "TSaverSettings.h"
#include <windows.h>

/****************************************************************************

    CLASS: TSaverSettings()

    PURPOSE:  Reads/Writes/holds ss config vars

****************************************************************************/



TSaverSettings::TSaverSettings() {
	SetDefaults();
}

void TSaverSettings::ReadConfigRegistry(char szRegPath[]){ 

	LONG res; HKEY skey; DWORD valtype, valsize, val;
	res=RegOpenKeyEx(HKEY_CURRENT_USER,szRegPath,0,KEY_ALL_ACCESS,&skey);
	if (res!=ERROR_SUCCESS) return;
	valsize=sizeof(val); 

	res=RegQueryValueEx(skey,"Cheat",0,&valtype,(LPBYTE)&val,&valsize);   
	if (res==ERROR_SUCCESS) bShowCheat=(val==1);

	res=RegQueryValueEx(skey,"Show Info",0,&valtype,(LPBYTE)&val,&valsize);   
	if (res==ERROR_SUCCESS) bShowInfo=(val==1);

	res=RegQueryValueEx(skey,"Frame",0,&valtype,(LPBYTE)&val,&valsize);   
	if (res==ERROR_SUCCESS) bShowFrame=(val==1);
	
	res=RegQueryValueEx(skey,"Speed",0,&valtype,(LPBYTE)&val,&valsize);   
	if (res==ERROR_SUCCESS) iSpeed=val;

	res=RegQueryValueEx(skey,"FrameColor",0,&valtype,(LPBYTE)&val,&valsize);   
	if (res==ERROR_SUCCESS) FrameColor=val;

	res=RegQueryValueEx(skey,"LEDOnColor",0,&valtype,(LPBYTE)&val,&valsize);   
	if (res==ERROR_SUCCESS) LEDOnColor=val;

	res=RegQueryValueEx(skey,"LEDOffColor",0,&valtype,(LPBYTE)&val,&valsize);   
	if (res==ERROR_SUCCESS) LEDOffColor=val;

	res=RegQueryValueEx(skey,"LEDRimColor",0,&valtype,(LPBYTE)&val,&valsize);   
	if (res==ERROR_SUCCESS) LEDRimColor=val;

	res=RegQueryValueEx(skey,"BackgroundColor",0,&valtype,(LPBYTE)&val,&valsize);   
	if (res==ERROR_SUCCESS) BackgroundColor=val;

	res=RegQueryValueEx(skey,"CheatColor",0,&valtype,(LPBYTE)&val,&valsize);   
	if (res==ERROR_SUCCESS) CheatColor=val;

	RegCloseKey(skey);

}  

void TSaverSettings::WriteConfigRegistry(char szRegPath[]){ 
	LONG res; HKEY skey; DWORD val, disp;
	res=RegCreateKeyEx(HKEY_CURRENT_USER,szRegPath,0,NULL,REG_OPTION_NON_VOLATILE,KEY_ALL_ACCESS,NULL,&skey,&disp);
	if (res!=ERROR_SUCCESS) return;

	val=bShowInfo; RegSetValueEx(skey,"Show Info",0,REG_DWORD,(CONST BYTE*)&val,sizeof(val));
	val=iSpeed; RegSetValueEx(skey,"Speed",0,REG_DWORD,(CONST BYTE*)&val,sizeof(val));
	val=bShowCheat; RegSetValueEx(skey,"Cheat",0,REG_DWORD,(CONST BYTE*)&val,sizeof(val));
	val=bShowFrame; RegSetValueEx(skey,"Frame",0,REG_DWORD,(CONST BYTE*)&val,sizeof(val));
	val=FrameColor; RegSetValueEx(skey,"FrameColor",0,REG_DWORD,(CONST BYTE*)&val,sizeof(val));
	val=LEDOnColor; RegSetValueEx(skey,"LEDOnColor",0,REG_DWORD,(CONST BYTE*)&val,sizeof(val));
	val=LEDOffColor; RegSetValueEx(skey,"LEDOffColor",0,REG_DWORD,(CONST BYTE*)&val,sizeof(val));
	val=LEDRimColor; RegSetValueEx(skey,"LEDRimColor",0,REG_DWORD,(CONST BYTE*)&val,sizeof(val));
	val=BackgroundColor; RegSetValueEx(skey,"BackgroundColor",0,REG_DWORD,(CONST BYTE*)&val,sizeof(val));
	val=CheatColor; RegSetValueEx(skey,"CheatColor",0,REG_DWORD,(CONST BYTE*)&val,sizeof(val));

	RegCloseKey(skey);
}

void TSaverSettings::SetDefaults(){
	//defaults
	FrameColor = RGB(64,64,64);
	LEDOnColor = RGB(9,235,247);
	LEDRimColor = RGB(0,30,35);
	LEDOffColor=RGB(0,30,35);

	CheatColor=RGB(50, 255, 50);
	BackgroundColor = RGB(0,0,0);
	bShowFrame = true;
	bShowCheat = false;
	bShowInfo = true;
}
