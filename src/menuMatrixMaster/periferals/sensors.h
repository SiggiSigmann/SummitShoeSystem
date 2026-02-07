#ifndef SENSORS_H
#define SENSORS_H

#include <Adafruit_BME280.h>

extern float tempR;
extern float pressureR;
extern float humidityR;

extern float tempL;
extern float pressureL;
extern float humidityL;

extern float tempC;
extern float pressureC;
extern float humidityC;

extern Adafruit_BME280 bmpR;
extern Adafruit_BME280 bmpL;
extern Adafruit_BME280 bmpC;

extern void getData();

#endif