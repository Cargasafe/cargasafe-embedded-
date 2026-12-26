#ifndef TEMP_HUMIDITY_SENSOR_H
#define TEMP_HUMIDITY_SENSOR_H

#include "Sensor.h"
#include <DHT.h>

class TempHumiditySensor : public Sensor {
public:
    static const int TEMP_HUM_EVENT_ID = 20;
    static const Event TEMP_HUM_EVENT;

private:
    float temperature;
    float humidity;
    DHT dht;

public:
    TempHumiditySensor(int dhtPin, EventHandler* eventHandler = nullptr);

    void update() override;

    float getTemperature() const { return temperature; }
    float getHumidity() const { return humidity; }

};

#endif
