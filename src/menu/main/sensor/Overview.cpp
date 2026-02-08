#include "Overview.h"
#include "../../../menuMatrixMaster/periferals/FanControl.h"
#include "../../../menuMatrixMaster/periferals/sensors.h"

Overview::Overview():Menu("Overview"){}

void Overview::draw(){
	display.setCursor(0, 20);
	display.println("  left |center| right");
	display.println(" ------|------|------");
	display.printf("T%6.2f|%6.2f|%6.2f\n", bmeL.getTemp(), bmeC.getTemp(), bmeR.getTemp());
	display.printf("H%6.2f|%6.2f|%6.2f\n", bmeL.getHumidity(), bmeC.getHumidity(), bmeR.getHumidity());
	display.printf("P%6.2f|%6.2f|%6.2f\n", bmeL.getPressure(), bmeC.getPressure(), bmeR.getPressure());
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