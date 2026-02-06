#include <SPI.h>
#include <Wire.h>
#include <WiFi.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BME280.h>

#include "menuMatrixMaster/MenuFramework.h"
#include "menuStruct/MainMenu.h"


#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

#define I2C_SDA 8
#define I2C_SCL 9
Adafruit_BME280 bmpR;
Adafruit_BME280 bmpL;
Adafruit_BME280 bmpC(7, 6, 5,  4);

#define fanR 3
#define fanL 10

/*
  todo ts:
    - value somothing
    - "progress bars"
    - measuer of pause humidity
    - gh menu fw
    - active controll
    - sleep functionality
    - animation speed control
    - settings menu
    - min max values
    - graphs
    - show time
    - update libraries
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
  
  while (!bmpR.begin(0x76)) {
    Serial.println("Retry connecting 0x76");
    delay(2000);
  }
  display.println("right BME 0x76 OK");
  display.display();
  delay(50);

  while (!bmpL.begin(0x77)) {
    Serial.println("Retry connecting 0x77");
    delay(2000);
  }
  display.println("left BME 0x77 OK");
  display.display();
  delay(50);

  while (!bmpC.begin()) {
    Serial.println("Retry connecting 0x74");
    delay(2000);
  }
  display.println("center SPI BME OK");
  display.display();
  delay(50);

  pinMode(fanR, OUTPUT);
  pinMode(fanL, OUTPUT);
  display.println("GPIO Setup");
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
}

/*
 * handle BME280 calibration data
*/
float tempR = 0;
float pressureR = 0;
float humidityR = 0;

float tempL = 0;
float pressureL = 0;
float humidityL = 0;

float tempC = 0;
float pressureC = 0;
float humidityC = 0;
void getData(){
  humidityR = bmpR.readHumidity();
  tempR = bmpR.readTemperature();
  pressureR = bmpR.readPressure() / 100.0F;

  humidityL = bmpL.readHumidity();
  tempL = bmpL.readTemperature();
  pressureL = bmpL.readPressure() / 100.0F;

  humidityC = bmpC.readHumidity();
  tempC = bmpC.readTemperature();
  pressureC = bmpC.readPressure() / 100.0F;
}

/*
* draw functions
*/
#define blades 4.0
#define radius 12
void drawFan(int centerX, int centerY, float rotation) {
  // Draw the fan circle
  display.fillCircle(centerX, centerY, 14, SSD1306_WHITE);
  display.fillCircle(centerX, centerY, 12, SSD1306_BLACK);

  // Draw the fan hub
  display.fillCircle(centerX, centerY, 2, SSD1306_WHITE);
  
  // Draw blades
  for (int i = 0; i < blades; i++) {
    float bladeAngle = -rotation + (i * 2.0 * PI / blades);
    
    int xTip = centerX + cos(bladeAngle) * radius;
    int yTip = centerY + sin(bladeAngle) * radius;
    int xSide1 = centerX + cos(bladeAngle + 0.4) * (radius/2);
    int ySide1 = centerY + sin(bladeAngle + 0.4) * (radius/2);
    int xSide2 = centerX + cos(bladeAngle - 0.4) * (radius/2);
    int ySide2 = centerY + sin(bladeAngle - 0.4) * (radius/2);

    display.fillTriangle(centerX, centerY, xSide1, ySide1, xTip, yTip, SSD1306_WHITE);
    display.fillTriangle(centerX, centerY, xSide2, ySide2, xTip, yTip, SSD1306_WHITE);
  }
}

float angleR = 0.0;
float angleL = 0.0;
void drawUnitState(){
  display.setTextSize(1);
  display.setCursor(4,54);
  display.println(humidityL, 1);
  display.setCursor(100,54);
  display.println(humidityR, 1);

  drawFan(14, 36, angleL);
  drawFan(110, 36, angleR);
}

bool runFanL = false;
bool runFanR = false;
unsigned long lastAnimationUpdate = 0;
void rotateAnimation(){
  if(lastAnimationUpdate+20 < millis()) {
    lastAnimationUpdate = millis();
    if(runFanL) angleL += 0.1;
    if (angleL > 2 * PI) angleL = 0;

    if(runFanR) angleR += 0.1;
    if (angleR > 2 * PI) angleR = 0;
  }
}

unsigned long lastTime = 0;
int frames = 0;
int lastFPS = 0;
void printFPS(){  
  frames++;
  if(millis() - lastTime >= 1000){
    lastFPS = frames;
    frames = 0;
    lastTime = millis();
  }
  display.setCursor(98,0);
  display.printf("FPS%d\n", lastFPS);
}

/*
  * controll functions
*/
#define screens 5
int screen = 1;
bool done0 = false;
bool done1 = false;
bool done2 = false;
bool action = false;
void handleButtons(){
  if(digitalRead(0) && !done0){
    screen++;
    if(screen > screens) screen = 0;
    done0 = true;
  }
  if(!digitalRead(0)){
    done0 = false;
  }

  if(digitalRead(1) && !done1){
    screen--;
    if(screen == -1) screen = screens;
    done1 = true;
  }
  if(!digitalRead(1)){
    done1 = false;
  }

  if(digitalRead(2) && !done2){
    action = true;
    done2 = true;
  }
  if(!digitalRead(2)){
    done2 = false;
  }
}

void controllOutput(){
  digitalWrite(fanL, runFanL);
  digitalWrite(fanR, runFanR);
}

void backgroundTasks(){
  // Placeholder for any background tasks
}
/*
  * screens
*/
void drawSensorOverview() {
  display.clearDisplay();
  display.setCursor(0, 0);
  display.setTextSize(1);
  display.println("0. Sensor: ");
  display.println();
  display.println("  left |center| right");
  display.println(" ------|------|------");
  display.printf("T%6.2f|%6.2f|%6.2f\n", tempL, tempC, tempR);
  display.printf("H%6.2f|%6.2f|%6.2f\n", humidityL, humidityC, humidityR);
  display.printf("P%6.2f|%6.2f|%6.2f\n", pressureL, pressureC, pressureR);
  display.printf("0:%d 1:%d 2:%d", digitalRead(0), digitalRead(1), digitalRead(2));
}

void drawMain(){
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0,0);
  display.println("1. Main:");
  display.setCursor(50,10);
  display.println(humidityC, 1);
  
  drawUnitState();
}

void displayChipInfo(){
  display.clearDisplay();
  display.setCursor(0,0);
  display.setTextSize(1);
  display.println("2. Chip Info:");
  display.println();
  display.printf("Chip: %.1f\n", temperatureRead());
  display.printf("Mac:%s\n", WiFi.macAddress().c_str());
  display.printf("Free Heap: %d\n", ESP.getFreeHeap());
  display.printf("Flash Chip: %d\n", ESP.getFlashChipSize());
  display.printf("Chip Revision: %d\n", ESP.getChipRevision());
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

byte control = 0;
void controllTest(){
  if(action){
    control++;
    if(control > 3) control = 0;
    switch (control)
    {
    case 0:
      runFanL = false;
      runFanR = false;
      break;
    case 1:
      runFanL = true;
      runFanR = false;
      break;
    case 2:
      runFanL = false;
      runFanR = true;
      break;  
    default:
      runFanL = true;
      runFanR = true;
      break;
    }
    action = false; 
  }

  display.clearDisplay();
  display.setCursor(0,0);
  display.setTextSize(1);
  display.print("3. Mode: ");
  display.println(control);
  drawUnitState();
}

unsigned long lastUpdate = millis();
int oldScreen = 0;
void loop() {
  
  getData();
  
  menuController->run();		//draw and handel Buttons
  /*rotateAnimation();
  controllOutput();
  backgroundTasks();
  
  if(oldScreen != screen){
    oldScreen = screen;
    action = false;
    display.clearDisplay();
  }

  switch (screen){
    case 1:
      drawMain();
      break;
    case 2:
      displayChipInfo();
      break;
    case 3:
      controllTest();
      break;
    case 4:
      drawSettings1();
      break;
    case 5:
      drawSettings2();
      break;   
    default:
      drawSensorOverview();
      break;
  }
  printFPS();
  display.display();*/
}