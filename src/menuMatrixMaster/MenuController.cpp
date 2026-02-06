#include "MenuController.h"
#include "menuMatrixMaster/periferals/display.h"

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
}

void MenuController::draw(){
	short timeSinceLastUpdate = millis()-lastUpdateTime;
	lastUpdateTime = millis();

	display.fillRect(0,0,128,16,BLACK);
	display.setCursor(0,0);
	display.print(activeWindow->getHeadline());
	display.print(":");
	display.print(activeWindow->getExtraInfromation());
	display.print("|");
	display.print(String(timeSinceLastUpdate));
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

void MenuController::processButton() {
    // Check each button using a shared logic handler
    handleButtonLogic(OKBUTTON, next, longnext, pressedNext, [this]() { this->buttonNext(); }, [this]() { this->buttonPrev(); });
    handleButtonLogic(DOWNBUTTON, down, longdown, pressedDown, [this]() { this->buttonDown(); }, [this]() { this->buttonDown(); });
    handleButtonLogic(UPBUTTON, up, longup, pressedUp, [this]() { this->buttonUp(); }, [this]() { this->buttonUp(); });
}

// Helper method to keep things clean
void MenuController::handleButtonLogic(int pin, bool &isPressedState, bool &isLongPress, unsigned long &lastTime, 
                                       std::function<void()> shortAction, std::function<void()> longAction) {
    
    bool physicalPress = digitalRead(pin);

    if (physicalPress) {
        if (!isPressedState) {
            // Start the timer on initial press
            lastTime = millis();
            isPressedState = true;
            isLongPress = false; 
        } else {
            unsigned long duration = millis() - lastTime;

            // Check if we just crossed into Long Press territory
            if (!isLongPress && duration > LONGEPRESS) {
                isLongPress = true;
                lastTime = millis(); // Reset timer for frequency repeat
                longAction();        // First Long Press trigger
            } 
            // Handle repeating Long Press
            else if (isLongPress && duration > FREQUENZE) {
                lastTime = millis();
                longAction();
            }
        }
    } else {
        // --- BUTTON RELEASED ---
        if (isPressedState) {
            unsigned long duration = millis() - lastTime;

            // Only trigger short action if we never reached Long Press state
            if (!isLongPress) {
                shortAction();
            }
            
            isPressedState = false;
            isLongPress = false;
        }
    }
}

void MenuController::setActiveWindow(Window* newWindow){
	newWindow->preActions();
	display.clearDisplay();
 	this->sc->push(this->activeWindow);
	this->activeWindow = newWindow;
}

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