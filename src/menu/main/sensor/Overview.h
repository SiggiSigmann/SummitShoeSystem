#ifndef Overview_H
#define Overview_H

#include "../../../menuMatrixMaster/ui/Menu.h"
#include "../../../menuMatrixMaster/ui/MenuEntry.h"

class Overview : public Menu{
	public:
		Overview();
		void draw();

		//actions before and after
		void preActions();
		void postActions();

		void buttonAction(byte);

		String updateEntry(byte);
};

#endif