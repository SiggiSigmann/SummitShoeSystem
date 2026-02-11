#include "RTC.h"
#include "../../../menuMatrixMaster/periferals/sensors.h"

RTC::RTC():Menu("BME View"){	
	this->addEntry(MenuEntry{"",1,0});
	this->addEntry(MenuEntry{"",1,1});
	this->addEntry(MenuEntry{"",1,2});
	this->addEntry(MenuEntry{"",1,3});
	this->addEntry(MenuEntry{"",1,4});
	this->addEntry(MenuEntry{"",1,5});
	this->addEntry(MenuEntry{"",1,6});
	this->addEntry(MenuEntry{"",1,7});
	this->addEntry(MenuEntry{"",1,8});
	this->addEntry(MenuEntry{"",1,9});
	this->addEntry(MenuEntry{"",1,10});
	this->addEntry(MenuEntry{"",1,11});
	this->addEntry(MenuEntry{"",1,12});

	this->updateAll();
}

//actions before and after
void RTC::preActions(){};
void RTC::postActions(){};

void RTC::buttonAction(byte id){
	

};

void RTC::menuDraw(){
	this->updateAll();
}


String RTC::updateEntry(byte id){
	switch (id){
	case 0:
		return "Temp: "+String(rtc.getTemperature())+"C";
		break;
	case 1:
		return "lost Power: "+String(rtc.lostPower());
		break;
	case 2:
		return "year "+String(rtc.now().year());
		break;
	case 3:
		return "month "+String(rtc.now().month());
		break;
	case 4:
		return "day "+String(rtc.now().day());
		break;
	case 5:
		return "hour "+String(rtc.now().hour());
		break;
	case 6:
		return "twelveHour "+String(rtc.now().twelveHour());
		break;
	case 7:
		return "isPM "+String(rtc.now().isPM());
		break;
	case 8:
		return "minute "+String(rtc.now().minute());
		break;
	case 9:
		return "seconds "+String(rtc.now().second());
		break;
	case 10:
		return "dayOfTheWeek "+String(rtc.now().dayOfTheWeek());
		break;
	case 11:
		return "secondstime "+String(rtc.now().secondstime());
		break;		
	default:
		return "unixtime "+String(rtc.now().unixtime());
		break;
	}
}