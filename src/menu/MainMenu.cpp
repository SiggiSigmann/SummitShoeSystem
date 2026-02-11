#include "MainMenu.h"
#include "main/FanControl.h"
#include "main/Sensor.h"
#include "main/ChipInfo.h"
#include "main/DryMode.h"

MainMenu::MainMenu() : Menu("Main"){
	this->addEntry(MenuEntry{"FanControl",0,0});
	this->addEntry(MenuEntry{"SensorView",0,1});
	this->addEntry(MenuEntry{"ChipInfo",0,2});
	this->addEntry(MenuEntry{"DryMode",0,3});

}

//actions before and after
void MainMenu::preActions(){

}

void MainMenu::postActions(){

}

void MainMenu::buttonAction(byte id){
	switch (id)
	{
		case 0:
			menuController->setActiveWindow(new FanControlUi());
			break;
		case 1:
			menuController->setActiveWindow(new Sensor());
			break;
		case 2:
			menuController->setActiveWindow(new ChipInfo());
			break;
		case 3:
			menuController->setActiveWindow(new DryMode());
			break;	
		
		default:
			break;
	}
}