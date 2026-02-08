#ifndef ChipInfo_H
#define ChipInfo_H

#include "../../menuMatrixMaster/ui/Menu.h"
#include "../../menuMatrixMaster/ui/MenuEntry.h"

class ChipInfo : public Menu{
	public:
		ChipInfo();

		//actions before and after
		void preActions(){};
		void postActions(){};

		void buttonAction(byte){};

		void menuDraw(){};

		String updateEntry(byte);
};

#endif