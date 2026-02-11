#include "DryMode.h"
#include "../design/Fan.h"
#include "../../menuMatrixMaster/periferals/FanControl.h"
#include "../../backgroundTastk/DryController.h"

DryMode::DryMode():Menu("DryMode"){
    this->addEntry(MenuEntry{"Active: " + String(dryControl.isRunning() ? "running" : "stop"), 0, 0});
    this->updateAll();
}

String DryMode::updateEntry(byte id){
  Serial.println(id);
    switch (id){
      default:
        return "Active: " +  String(dryControl.isRunning() ? "running" : "stop");
	}
}

void DryMode::draw(){
  this->updateAll();
	Menu::draw();
	rotateAnimation();
	Fan::drawFan(14, 50, angleL);
	Fan::drawFan(110, 50, angleR);
}

void DryMode::rotateAnimation(){
  if(lastAnimationUpdate+20 < millis()) {
    lastAnimationUpdate = millis();
    if(fanControl->getL()) angleL += 0.1;
    if (angleL > 2 * PI) angleL = 0;

    if(fanControl->getR()) angleR += 0.1;
    if (angleR > 2 * PI) angleR = 0;
  }
}

void DryMode::buttonAction(byte id){
  switch (id){
    default:
      if(dryControl.isRunning()){
        dryControl.stop();
      }else{
        Serial.println("start");
        dryControl.start();
    } 
    break;
  }
}