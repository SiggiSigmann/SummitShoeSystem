#include "Sensor.h"
#include "sensor/SensorView.h"
#include "sensor/Overview.h"
#include "sensor/RTC.h"

Sensor::Sensor():Menu("Main"){
	this->addEntry(MenuEntry{"SingleView",0,0});
	this->addEntry(MenuEntry{"Overview",0,1});
	this->addEntry(MenuEntry{"RTC",0,2});
}

//actions before and after
void Sensor::preActions(){

}

void Sensor::postActions(){

}

void Sensor::buttonAction(byte id){
	switch (id)
	{
		case 0:
			menuController->setActiveWindow(new SensorView());
			break;
		case 1:
			menuController->setActiveWindow(new Overview());
			break;
		case 2:
			menuController->setActiveWindow(new RTC());
			break;
		
		default:
			break;
	}
}