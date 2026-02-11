#ifndef SENSORS_H
#define SENSORS_H

#include <Adafruit_BME280.h>
#include <RTClib.h>
#include "sensor/Sensor.h"
#include "sensor/impl/BME280.h"

extern BME280 bmeR;
extern BME280 bmeL;
extern BME280 bmeC;

extern RTC_DS3231 rtc;

extern void updateSensors();

#endif