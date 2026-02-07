#ifndef Sensor_H
#define Sensor_H

#include "../../menuMatrixMaster/ui/Menu.h"
#include <Arduino.h>

class Sensor: public Menu{
	private:

	public:
		Sensor();
		
		//actions before and after
		void preActions();
		void postActions();

		void buttonAction(byte);
};



#endif