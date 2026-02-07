#ifndef SensorView_H
#define SensorView_H

#include "../../../menuMatrixMaster/ui/Menu.h"
#include "../../../menuMatrixMaster/ui/MenuEntry.h"

class SensorView : public Menu{
	public:
		SensorView();

		//actions before and after
		void preActions();
		void postActions();

		void buttonAction(byte);

		void menuDraw();

		String updateEntry(byte);
};

#endif