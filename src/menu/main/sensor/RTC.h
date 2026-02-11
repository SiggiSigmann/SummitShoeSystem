#ifndef RTCUI_H
#define RTCUI_H

#include "../../../menuMatrixMaster/ui/Menu.h"
#include "../../../menuMatrixMaster/ui/MenuEntry.h"

class RTC : public Menu{
	public:
		RTC();

		//actions before and after
		void preActions();
		void postActions();

		void buttonAction(byte);

		void menuDraw();

		String updateEntry(byte);
};

#endif
