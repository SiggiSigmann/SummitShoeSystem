#include "Overview.h"
#include "../../../menuMatrixMaster/periferals/fan.h"
#include "../../../menuMatrixMaster/periferals/sensors.h"

Overview::Overview():Menu("Overview"){}

void Overview::draw(){
	display.setCursor(0, 10);
	display.println("  left |center| right");
	display.println(" ------|------|------");
	display.printf("T%6.2f|%6.2f|%6.2f\n", tempL, tempC, tempR);
	display.printf("H%6.2f|%6.2f|%6.2f\n", humidityL, humidityC, humidityR);
	display.printf("P%6.2f|%6.2f|%6.2f\n", pressureL, pressureC, pressureR);
}

void Overview::preActions(){
}

void Overview::postActions(){
}
void Overview::buttonAction(byte){
}

String Overview::updateEntry(byte){
	return "";
}