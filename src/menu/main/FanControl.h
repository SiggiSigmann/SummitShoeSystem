#ifndef DHTSettings_H
#define DHTSettings_H

#include "../../menuMatrixMaster/ui/Menu.h"
#include "../../menuMatrixMaster/ui/MenuEntry.h"

class FanControl : public Menu{
	public:
		FanControl();

		//actions before and after
		void preActions();
		void postActions();

		void buttonAction(byte);

		void menuDraw();

		String updateEntry(byte);
};

#endif