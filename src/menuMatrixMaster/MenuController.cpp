#include "MenuController.h"

MenuController::MenuController(Window* startWindow){
	pinMode(OKBUTTON, INPUT);
	pinMode(DOWNBUTTON, INPUT);
	pinMode(UPBUTTON, INPUT);

	this->sc = new StackController();

	this->sc->push(startWindow);
	this->activeWindow = startWindow;
}

void MenuController::run(){
	this->processButton();
	this->draw();
	this->trackFPS();
}

void MenuController::draw(){
	short timeSinceLastUpdate = millis()-lastUpdateTime;
	lastUpdateTime = millis();

	String clock = String(rtc.now().second());

	display.fillRect(0,0,128,16,BLACK);
	display.setCursor(0,0);
	display.print(activeWindow->getHeadline());
	display.print(":");
	display.print(clock);
	display.print(activeWindow->getExtraInfromation());
	display.setCursor(100,0);
	display.print(String(fps));
	display.print("|");
	display.print(String(this->sc->getSize()));

	this->activeWindow->draw();

	toastManager->drawToast();
	display.display();	
}

void MenuController::buttonPrev(){
	this->activeWindow->buttonPrev();
}

void MenuController::buttonNext(){
	this->activeWindow->buttonNext();
}
void MenuController::buttonUp(){
	this->activeWindow->buttonUp();
}
void MenuController::buttonDown(){
	this->activeWindow->buttonDown();
}

void MenuController::processButton(){
	if(digitalRead(OKBUTTON)){
		if(!next){
			pressedNext = millis();
			this->buttonNext();
			next = true;
		}else{
			if(longnext){
				if(FREQUENZE<millis()-pressedNext){
					pressedNext = millis();
					this->buttonPrev();
				}
			}else{
				if(LONGEPRESS<millis()-pressedNext){
					pressedNext = millis();
					longnext=true;
					this->buttonNext();
				}
			}
		}
	}else{
		next = false;
		longnext=false;
	}

	if(digitalRead(DOWNBUTTON)){
		if(!down){
			pressedDown = millis();
			this->buttonDown();
			down = true;
		}else{
			if(longdown){
				if(FREQUENZE<millis()-pressedDown){
					pressedDown = millis();
					this->buttonDown();
				}
			}else{
				if(LONGEPRESS<millis()-pressedDown){
					pressedDown = millis();
					longdown=true;
					this->buttonDown();
				}
			}
		}
	}else{
		down = false;
		longdown = false;
	}

	if(digitalRead(UPBUTTON)){
		if(!up){
			pressedUp = millis();
			this->buttonUp();
			up = true;
		}else{
			if(longup){
				if(FREQUENZE<millis()-pressedUp){
					pressedUp = millis();
					this->buttonUp();
				}
			}else{
				if(LONGEPRESS<millis()-pressedUp){
					pressedUp = millis();
					longup=true;
					this->buttonUp();
				}
			}
		}
	}else{
		up = false;
		longup = false;
	}
}

void MenuController::setActiveWindow(Window* newWindow){
	newWindow->preActions();
	display.clearDisplay();
 	this->sc->push(this->activeWindow);
	this->activeWindow = newWindow;
}

//todo ts do i need delete?
void MenuController::windowBack(){
	Window* lastWindow = this->sc->pop();
	if(lastWindow == NULL) return;
	this->activeWindow->postActions();
	display.clearDisplay();
	this->activeWindow = lastWindow;
}

void MenuController::oneWindowBack(){
	if(this->sc->getSize()>1){
		display.clearDisplay();
		this->activeWindow->postActions();
		Window* old = this->sc->pop();
		this->activeWindow = old;
	}
}

void MenuController::trackFPS(){
  frames++;
  if(millis() - lastTime >= 1000){
    fps = frames;
    frames = 0;
    lastTime = millis();
  }
}