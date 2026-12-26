#include "GpsSensor.h"
#include <Arduino.h>

const Event GpsSensor::GPS_FIX_EVENT = Event(GPS_FIX_EVENT_ID);

GpsSensor::GpsSensor(int rxPin, int txPin, EventHandler* eventHandler)
    : Sensor(rxPin, eventHandler)
{
    serial = &Serial2;
    serial->begin(9600, SERIAL_8N1, rxPin, txPin);
}

void GpsSensor::update()
{
    static unsigned long lastFixEvent = 0;
    const unsigned long fixInterval = 5000; 
    while (serial->available())
    {
        gps.encode(serial->read());
    }

    if (!gps.location.isValid()) {
        return; 
    }

    latitude = gps.location.lat();
    longitude = gps.location.lng();
    altitude = gps.altitude.meters();
    speed = gps.speed.kmph();

    unsigned long now = millis();
    if (now - lastFixEvent >= fixInterval)
    {
        lastFixEvent = now;
        trigger(GPS_FIX_EVENT);
    }
}

double GpsSensor::getLatitude()   { return latitude; }
double GpsSensor::getLongitude()  { return longitude; }
double GpsSensor::getSpeed()      { return speed; }
double GpsSensor::getAltitude()   { return altitude; }
