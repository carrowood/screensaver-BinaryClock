
class TSaverSettings{ 

public:

// Constructors and Destructors
	TSaverSettings();
	//Track(Float_t mass, Float_t energy =0.);
	~TSaverSettings();
	bool  bShowConfig;     // do we want to show ss info on screen as it runs?
	bool  bShowCheat;      // display digital time as well as binary
	bool  bShowFrame;		//show frame around the clock?
	int	  iSpeed;
	void ReadConfigRegistry(char szRegPath[]);
	void WriteConfigRegistry(char szRegPath[]);


};