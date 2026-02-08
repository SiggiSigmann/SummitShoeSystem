#include "FanControl.h"
#include <Arduino.h>

FanControl* fanControl = new FanControl();

void FanControl::updateFanState(){
    
    digitalWrite(FANR, this->getR());
    digitalWrite(FANL, this->getL());

}

bool FanControl::getR(){
    if(this->usePrio){
        return this->prioFanR;
    }else{
        return this->runFanR;
    }
}
bool FanControl::getL(){
    if(this->usePrio){
        return this->prioFanL;
    }else{
        return this->runFanL;
    }
}
void FanControl::setR(bool active){
    this->runFanR = active;
}
void FanControl::setL(bool active){
    this->runFanL = active;
}
void FanControl::setPrioR(bool active){
    this->prioFanR = active;
}
void FanControl::setPrioL(bool active){
    this->prioFanL = active;
}
void FanControl::activatePrio(bool active){
    this->usePrio = active;
}