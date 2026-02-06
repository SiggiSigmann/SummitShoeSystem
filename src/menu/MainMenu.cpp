#include "MainMenu.h"
#include "main/FanControl.h"

MainMenu::MainMenu() : Menu("Main"){
	this->addEntry(MenuEntry{"FanControl",0,0});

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
			menuController->setActiveWindow(new FanControl());
			break;
		case 1:
			/* code */
			break;
		case 2:
			
			break;
		
		default:
			break;
	}
}