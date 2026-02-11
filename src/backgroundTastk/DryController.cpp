#include "DryController.h"
#include "strategy/DryAndStop.h"
#include <Arduino.h>

DryControl::DryControl(Strategy* strategy){
    this->strategy = strategy;
}

void DryControl::process(){
    if(this->active) this->strategy->process();
}
void DryControl::start(){
    this->active = true;
    this->strategy->restart();
    this->startTime = millis();
}
void DryControl::stop(){this->active = false;}
bool DryControl::isRunning(){return this->active;}
DryControl dryControl = DryControl(new DryAndStop());