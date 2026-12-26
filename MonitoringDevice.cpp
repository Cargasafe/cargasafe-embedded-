#include "MonitoringDevice.h"
#include <Arduino.h>

MonitoringDevice::MonitoringDevice(int gpsRxPin, int gpsTxPin, int dhtPin, int ledPin)
    : gps(gpsRxPin, gpsTxPin, this),
      dht(dhtPin, this),
      led(ledPin, false, this)
{
}

void MonitoringDevice::on(Event event)
{
    if (event == GpsSensor::GPS_FIX_EVENT)
    {
        lastLat = gps.getLatitude();
        lastLng = gps.getLongitude();
        lastAlt = gps.getAltitude();
        lastSpeed = gps.getSpeed();
        gpsHasFix = true;
    }

    if (event == TempHumiditySensor::TEMP_HUM_EVENT)
    {
        lastTemp = dht.getTemperature();
        lastHum = dht.getHumidity();
        dhtHasData = true;

         bool wasOn = led.getState();  

        if (lastTemp > 25.0) {
            led.setState(true);
        } else {
            led.setState(false);
        }

        bool isOn = led.getState();  

        if (wasOn != isOn) {
            if (isOn) {
                Serial.println("HIGH TEMPERATURE");
            } else {
                Serial.println("LOW TEMPERATURE");
            }
        }
    }
}

void MonitoringDevice::handle(Command command)
{
    if (command == Led::TOGGLE_LED_COMMAND ||
        command == Led::TURN_ON_COMMAND ||
        command == Led::TURN_OFF_COMMAND)
    {
        led.handle(command);
        return;
    }
}

void MonitoringDevice::printStatus()
{
    Serial.println("=== DHT ===");
    if (dhtHasData)
        Serial.printf("Temp: %.1f°C  Hum: %.1f%%\n", lastTemp, lastHum);
    else
        Serial.println("No data yet");

    Serial.println("=== GPS ===");
    if (gpsHasFix)
        Serial.printf("Lat: %.6f  Lng: %.6f  Alt: %.2f  Speed: %.2f\n",
            lastLat, lastLng, lastAlt, lastSpeed);
    else
        Serial.println("No GPS fix yet");
    Serial.printf("State: %s\n", led.getState() ? "HIGH TEMPERATURE" : "LOW TEMPERATURE");
}

GpsSensor& MonitoringDevice::getGps() { return gps; }
TempHumiditySensor& MonitoringDevice::getDht() { return dht; }
Led& MonitoringDevice::getLed() { return led;}
