#include <SPI.h>
#include <Wire.h>
#include <WiFi.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "menuMatrixMaster/MenuFramework.h"
#include "menu/MainMenu.h"

#include "menuMatrixMaster/periferals/FanControl.h"
#include "menuMatrixMaster/periferals/sensors.h"
#include "menuMatrixMaster/periferals/display.h"
#include "backgroundTastk/DryController.h"

#define I2C_SDA 8
#define I2C_SCL 9



/*
  todo ts:
  - animation cointroller
    - value smothing
    - "progress bars"
    - measuer of pause humidity
    - active controll
    - sleep functionality
    - animation speed control
    - settings menu
    - min max values
    - graphs
    - show time
*/
MenuController* menuController;
void setup() {
  Serial.begin(115200);

  menuController = new MenuController(new MainMenu());

  while (!Wire.begin(I2C_SDA, I2C_SCL)) {
    Serial.println("Retry starting Wire2");
    delay(2000);
  }

  while (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)){
    Serial.println(F("SSD1306 allocation failed"));
    delay(2000);
  }
  display.clearDisplay();
  display.setTextColor(WHITE);
  display.setTextSize(1);
  display.setCursor(0,0);
  display.printf("chip: %.2fC\n", temperatureRead());
  display.display();
  delay(50);
  display.println("OLED OK");
  display.display();
  delay(50);
  
  while (!bmeR.get()->begin(0x76)) {
    Serial.println("Retry connecting 0x76");
    delay(2000);
  }
  display.println("right BME 0x76 OK");
  display.display();
  delay(50);

  while (!bmeL.get()->begin(0x77)) {
    Serial.println("Retry connecting 0x77");
    delay(2000);
  }
  display.println("left BME 0x77 OK");
  display.display();
  delay(50);

  while (!bmeC.get()->begin()) {
    Serial.println("Retry connecting spi");
    delay(2000);
  }
  display.println("center SPI BME OK");
  display.display();
  delay(50);
  pinMode(FANR, OUTPUT);
  pinMode(FANL, OUTPUT);
  display.println("GPIO Setup");
  display.display();
  delay(50);

  // initializing the rtc
  while(!rtc.begin()) {
    Serial.println("Retry connecting rtc");
    delay(2000);
  }

  if(rtc.lostPower()) {
    toastManager->addToast(new Toast("RTC lost Power", 2000));
  }
  rtc.disable32K();
  display.println("RTC Setup");
  display.display();  
  delay(50);

  for(byte i = 0;i < 4; i++){
    display.setTextSize(2);
    display.setCursor(10,50);
    display.fillRect(0, 49, SCREEN_WIDTH, 20, BLACK);
    display.setTextColor(BLACK, WHITE);
    display.fillRect(0, 49, SCREEN_WIDTH, 20, WHITE );
    display.println("start app");
    display.setTextColor(WHITE, BLACK);
    display.display();
    delay(300);

    display.setCursor(10,50);
    display.fillRect(0, 49, SCREEN_WIDTH, 20, WHITE);
    display.setTextColor(WHITE, BLACK);
    display.fillRect(0, 49, SCREEN_WIDTH, 20, BLACK );
    display.println("start app");
    display.setTextColor(BLACK, WHITE);
    display.display();
    delay(300);
  }
  display.setTextColor(WHITE, BLACK);

  display.clearDisplay();
	display.setTextSize(0);
	display.setTextColor(WHITE);
	display.display();

  toastManager->addToast(new Toast("Welcome", 2000));
}
/*



void drawMain(){
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0,0);
  display.println("1. Main:");
  display.setCursor(50,10);
  display.println(humidityC, 1);
  
  drawUnitState();
}



void drawSettings1(){
  display.clearDisplay();
  display.setCursor(0,0);
  display.setTextSize(1);
  display.println("4. Settings(1/2):");
  display.println();
  display.println("animation speed:");
  display.println("display sleep:");
  display.println("h measure time:");
  display.println("h duration:");
  display.println("h max diff%");
  display.println("show fps:");
}

void drawSettings2(){
  display.clearDisplay();
  display.setCursor(0,0);
  display.setTextSize(1);
  display.println("5. Settings(2/2):");
  display.println();
  display.println("keep animation in sync:");
}

*/

void loop() {
  menuController->run();		//draw and handel Buttons
  updateSensors();
  display.clearDisplay();
  dryControl.process();
  fanControl->updateFanState();
}