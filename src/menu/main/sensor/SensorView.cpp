#include "SensorView.h"
#include "../../../menuMatrixMaster/periferals/fan.h"
#include "../../../menuMatrixMaster/periferals/sensors.h"

SensorView::SensorView():Menu("BME View"){	
	this->addEntry(MenuEntry{"",1,0});
	this->addEntry(MenuEntry{"",1,1});
	this->addEntry(MenuEntry{"",1,2});

	this->addEntry(MenuEntry{"",1,3});
	this->addEntry(MenuEntry{"",1,4});
	this->addEntry(MenuEntry{"",1,5});


	this->addEntry(MenuEntry{"",1,6});
	this->addEntry(MenuEntry{"",1,7});
	this->addEntry(MenuEntry{"",1,8});


	this->updateAll();
}

//actions before and after
void SensorView::preActions(){};
void SensorView::postActions(){};

void SensorView::buttonAction(byte id){
	

};

void SensorView::menuDraw(){
	this->updateAll();
}


String SensorView::updateEntry(byte id){
	switch (id){
	case 0:
		return "R HUM: "+String(humidityR)+"%";
		break;
	case 1:
		return "R TEMP: "+String(tempR)+"C";
		break;
	case 2:
		return "R PRES: "+String(pressureR)+"hPa";
		break;

	case 3:
		return "C TEMP: "+String(tempC)+"C";
		break;
	case 4:
		return "C PRES: "+String(pressureC)+"hPa";
		break;
	case 5:
		return "C HUM: "+String(humidityC)+"%";
		break;


	case 6:
		return "L TEMP: "+String(tempL)+"C";
		break;
	case 7:
		return "L PRES: "+String(pressureL)+"hPa";
		break;
	default:
		return "L HUM: "+String(humidityL)+"%";
		break;
	}
}