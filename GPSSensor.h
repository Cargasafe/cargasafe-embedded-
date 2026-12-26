#ifndef GPS_SENSOR_H
#define GPS_SENSOR_H

#include "Sensor.h"
#include <TinyGPS++.h>

class GpsSensor : public Sensor {
public:
    static const int GPS_FIX_EVENT_ID = 10;
    static const Event GPS_FIX_EVENT;

private:
    HardwareSerial* serial;
    TinyGPSPlus gps;
    
    double latitude = 0.0;
    double longitude = 0.0;
    double altitude = 0.0;
    double speed = 0.0;

public:
    GpsSensor(int rxPin, int txPin, EventHandler* eventHandler = nullptr);

    void update() override;

    double getLatitude();
    double getLongitude();
    double getSpeed();
    double getAltitude();

};

#endif
