#ifndef BME280_H
#define BME280_H

#include "../Sensor.h"
#include <Adafruit_BME280.h>

class BME280:SensorI{
    private:
        Adafruit_BME280* bme;

        float temp = 0;
        float pressure = 0;
        float humidity = 0;
        //todo ts auto update if values are older than xxx. seconds; smothing too?
        //todo ts smoothing

    public:
        BME280(Adafruit_BME280*);
        void updateData();

        float getTemp();
        float getPressure();
        float getHumidity();

        Adafruit_BME280* get(); 
};

#endif