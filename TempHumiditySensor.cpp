#include "TempHumiditySensor.h"
#include <Arduino.h>

const Event TempHumiditySensor::TEMP_HUM_EVENT = Event(TEMP_HUM_EVENT_ID);

TempHumiditySensor::TempHumiditySensor(int dhtPin, EventHandler* eventHandler)
    : Sensor(dhtPin, eventHandler),
      dht(dhtPin, DHT11),
      temperature(0),
      humidity(0)
{
    dht.begin();
}

void TempHumiditySensor::update()
{
    float t = dht.readTemperature();
    float h = dht.readHumidity();

    if (!isnan(t) && !isnan(h))
    {
        temperature = t;
        humidity = h;
        trigger(TEMP_HUM_EVENT);
    }
}
