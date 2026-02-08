#include "sensors.h"

BME280 bmeL = BME280(Adafruit_BME280());
BME280 bmeR = BME280(Adafruit_BME280());
BME280 bmeC = BME280(Adafruit_BME280(7, 6, 5,  4));

void updateSensors(){
  bmeL.updateData();
  bmeR.updateData();
  bmeC.updateData();
}