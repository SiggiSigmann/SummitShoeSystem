#ifndef FanControlui_H
#define FanControlui_H

#include "../../menuMatrixMaster/ui/Menu.h"
#include "../../menuMatrixMaster/ui/MenuEntry.h"

class FanControlUi : public Menu{
	public:
		FanControlUi();
		void draw();

		//actions before and after
		void preActions() override;
		void postActions() override;

		void buttonAction(byte);

		void menuDraw();

		String updateEntry(byte);
	private:
		unsigned long lastAnimationUpdate = 0;
		float angleL = 0;
		float angleR = 0;

		void rotateAnimation();
};

#endif