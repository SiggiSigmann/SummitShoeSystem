#include "sensors.h"

Adafruit_BME280 bmpR;
Adafruit_BME280 bmpL;
Adafruit_BME280 bmpC(7, 6, 5,  4);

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