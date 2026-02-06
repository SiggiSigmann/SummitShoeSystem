#include "FanControl.h"
#include "../../menuMatrixMaster/periferals/fan.h"

FanControl::FanControl():Menu("Fan Control"){
	this->addEntry(MenuEntry{"Fan L: ",0,0});
	this->addEntry(MenuEntry{"Fan R: ",0,1});
	this->updateAll();
}

//actions before and after
void FanControl::preActions(){};
void FanControl::postActions(){};

void FanControl::buttonAction(byte id){
	switch (id)
	{
		case 0:
			runFanL = !runFanL;
			break;
		case 1:
			runFanR = !runFanR;
			break;
		default:
			break;
	}

	updateFanState();
};

void FanControl::menuDraw(){
	this->updateAll();
}


String FanControl::updateEntry(byte id){
	switch (id){
	case 1:
		return "FAN R: "+String(runFanR ? "ON" : "OFF");
		break;
	
	default:
		return "FAN L: "+String(runFanL ? "ON" : "OFF");
		break;
	}
}