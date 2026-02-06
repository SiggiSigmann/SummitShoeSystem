#ifndef MAINMENU_H
#define MAINMENU_H

#include "../menuMatrixMaster/ui/Menu.h"
#include <Arduino.h>

class MainMenu: public Menu{
	private:

	public:
		MainMenu();
		
		//actions before and after
		void preActions();
		void postActions();

		void buttonAction(byte);
};



#endif