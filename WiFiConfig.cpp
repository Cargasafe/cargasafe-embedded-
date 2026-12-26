#include "WiFiConfig.h"
#include <WiFi.h>

WiFiConfig::WiFiConfig(const char* ssid, const char* password)
    : ssid(ssid), password(password) {}

void WiFiConfig::begin() {
    Serial.println("[WiFi] Connecting");
    WiFi.begin(ssid, password);

    int attempts = 0;
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
        attempts++;

        if (attempts > 20) {
            Serial.println("\n[WiFi] Failed to connect");
            return;
        }
    }

    Serial.println("\n[WiFi] Connected");
    Serial.print("[WiFi] IP: ");
    Serial.println(WiFi.localIP());
}

bool WiFiConfig::isConnected() {
    return WiFi.status() == WL_CONNECTED;
}
