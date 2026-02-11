#include "BME280.h"

BME280::BME280(Adafruit_BME280* bme){
    this->bme = bme;
}
void BME280::updateData(){
    this->humidity = bme->readHumidity();
    this->temp = bme->readTemperature();
    this->pressure = bme->readPressure() / 100.0F;
}

float BME280::getTemp(){return temp;};
float BME280::getPressure(){return pressure;};
float BME280::getHumidity(){return humidity;};
Adafruit_BME280* BME280::get(){return bme;}; 