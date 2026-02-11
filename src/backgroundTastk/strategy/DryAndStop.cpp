#include "DryAndStop.h"
#include "../../menuMatrixMaster/periferals/sensors.h"
#include "../../menuMatrixMaster/periferals/FanControl.h"
#include "../DryController.h"

void DryAndStop::process(){
    bool doneR = bmeR.getHumidity() < bmeC.getHumidity();
    bool doneL = bmeL.getHumidity() < bmeC.getHumidity();
    if(doneR) fanControl->setR(false);
    if(doneL) fanControl->setL(false);
    if(doneR && doneL) dryControl.stop();
}

void DryAndStop::restart(){
    Serial.println("restart");
    fanControl->setR(true);
    fanControl->setL(true);
};
