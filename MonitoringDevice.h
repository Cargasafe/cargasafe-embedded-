#ifndef MONITORING_DEVICE_H
#define MONITORING_DEVICE_H

#include "Device.h"
#include "GpsSensor.h"
#include "TempHumiditySensor.h"
#include "Led.h"

class MonitoringDevice : public Device {
private:
    GpsSensor gps;
    TempHumiditySensor dht;
    Led led;

    double lastLat = 0, lastLng = 0, lastAlt = 0, lastSpeed = 0;
    double lastTemp = 0, lastHum = 0;

    bool gpsHasFix = false;
    bool dhtHasData = false;

public:
    static const int GPS_RX_PIN = 16;
    static const int GPS_TX_PIN = 17;
    static const int DHT_PIN = 25;
    static const int LED_PIN = 12;

    MonitoringDevice(int gpsRxPin = GPS_RX_PIN,
                     int gpsTxPin = GPS_TX_PIN,
                     int dhtPin    = DHT_PIN,
                     int ledpin = LED_PIN);

    void on(Event event) override;
    void handle(Command command) override;

    void printStatus();

    GpsSensor& getGps();
    TempHumiditySensor& getDht();
    Led& getLed();
};

#endif
