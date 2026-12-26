#include "ModestIoT.h"
#include "MonitoringDevice.h"
#include "WiFiConfig.h"
#include "EdgeClient.h"

WiFiConfig wifi("DOMD", "14mad@2A837D*Fca");
EdgeClient edge(&wifi, "https://iot-solutions-development-cargasafe-edge.onrender.com/api/v1/telemetry-monitoring/data-records");

MonitoringDevice device;
unsigned long lastPrint = 0;
unsigned long lastSend = 0;

void setup() {
    Serial.begin(115200);
    delay(1000);

    wifi.begin();    
    edge.begin();

    Serial.println("Initial State:");
}

void loop() {
    unsigned long now = millis();

    device.getGps().update();
    device.getDht().update();

    if (now - lastPrint >= 5000) {
        lastPrint = now;
        device.printStatus();
    }

    if (now - lastSend >= 5000) {
        lastSend = now;

        edge.sendMonitoringData(
            device.getGps().getLatitude(),
            device.getGps().getLongitude(),
            device.getDht().getTemperature(),
            device.getDht().getHumidity()
        );
    }
}







