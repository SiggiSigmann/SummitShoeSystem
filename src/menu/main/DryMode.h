#ifndef DRYMODE_H
#define DRYMODE_H

#include "../../menuMatrixMaster/ui/Menu.h"
#include "../../menuMatrixMaster/ui/MenuEntry.h"

class DryMode : public Menu{
    private:
		unsigned long lastAnimationUpdate = 0;
		float angleL = 0;
		float angleR = 0;

		void rotateAnimation();

	public:
		DryMode();
		void draw();

		//actions before and after
		void preActions(){};
		void postActions(){};

		void buttonAction(byte);

		String updateEntry(byte);
};

#endif