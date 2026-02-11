#include "FanControl.h"
#include "../../menuMatrixMaster/periferals/FanControl.h"
#include "../design/Fan.h"

FanControlUi::FanControlUi():Menu("Fan Control"){
	this->addEntry(MenuEntry{"Fan L: ",0,0});
	this->addEntry(MenuEntry{"Fan R: ",0,1});
	this->updateAll();
}

//actions before and after
void FanControlUi::preActions(){
	fanControl->activatePrio(true);
};
void FanControlUi::postActions(){
	fanControl->activatePrio(false);
};

void FanControlUi::buttonAction(byte id){
	switch (id)
	{
		case 0:
			fanControl->setPrioL(!fanControl->getL());
			break;
		case 1:
			fanControl->setPrioR(!fanControl->getR());
			break;
		default:
			break;
	}

	fanControl->updateFanState();
};

void FanControlUi::menuDraw(){
	this->updateAll();
}


void FanControlUi::rotateAnimation(){
  if(lastAnimationUpdate+20 < millis()) {
    lastAnimationUpdate = millis();
    if(fanControl->getL()) angleL += 0.1;
    if (angleL > 2 * PI) angleL = 0;

    if(fanControl->getR()) angleR += 0.1;
    if (angleR > 2 * PI) angleR = 0;
  }
}

void FanControlUi::draw(){
	Menu::draw();
	rotateAnimation();
	Fan::drawFan(14, 50, angleL);
	Fan::drawFan(110, 50, angleR);
}

String FanControlUi::updateEntry(byte id){
	switch (id){
	case 1:
		return "FAN R: "+String(fanControl->getR() ? "ON" : "OFF");
		break;
	
	default:
		return "FAN L: "+String(fanControl->getL() ? "ON" : "OFF");
		break;
	}
}

