#include "fan.h"
#include <Arduino.h>

void updateFanState(){
    Serial.print("Fan L: ");
    Serial.print(runFanL ? "ON" : "OFF");
    Serial.print(" | Fan R: ");
    Serial.println(runFanR ? "ON" : "OFF");
    digitalWrite(FANR, runFanL);
    digitalWrite(FANL, runFanR);
}

bool runFanL = false;
bool runFanR = false;