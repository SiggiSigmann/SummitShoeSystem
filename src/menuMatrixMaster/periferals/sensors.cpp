#include "sensors.h"

BME280 bmeL = BME280(new Adafruit_BME280());
BME280 bmeR = BME280(new Adafruit_BME280());
BME280 bmeC = BME280(new Adafruit_BME280(7, 6, 5,  4));

void updateSensors(){
  bmeL.updateData();
  bmeR.updateData();
  bmeC.updateData();
}

RTC_DS3231 rtc = RTC_DS3231();