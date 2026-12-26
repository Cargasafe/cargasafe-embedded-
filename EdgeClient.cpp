#include "EdgeClient.h"
#include <time.h>

EdgeClient::EdgeClient(WiFiConfig* wifi, const char* url)
    : wifi(wifi), url(url) {}

void EdgeClient::begin() {
    wifi->begin();
}

String EdgeClient::getISOTime() {
    struct tm timeinfo;

    if (!getLocalTime(&timeinfo)) {
        return "1970-01-01T00:00:00Z";
    }

    char buffer[30];
    strftime(buffer, sizeof(buffer), "%Y-%m-%dT%H:%M:%SZ", &timeinfo);
    return String(buffer);
}

void EdgeClient::postJson(const String& json) {
    if (!wifi->isConnected()) {
        Serial.println("[HTTP] WiFi disconnected.");
        return;
    }

    HTTPClient http;
    http.begin(url);
    http.addHeader("Content-Type", "application/json");

    int code = http.POST(json);

    Serial.printf("[HTTP] POST -> Code: %d\n", code);

    if (code > 0) {
        Serial.println("[HTTP] Response:");
        Serial.println(http.getString());
    }

    http.end();
}

void EdgeClient::sendMonitoringData(double lat, double lng, double temp, double hum)
{
    String json = "{";
    json += "\"device_id\":\"01\",";
    json += "\"latitude\":" + String(lat, 6) + ",";
    json += "\"longitude\":" + String(lng, 6) + ",";
    json += "\"temperature\":" + String(temp, 1) + ",";
    json += "\"humidity\":" + String(hum, 1) + ",";
    json += "\"created_at\":\"" + getISOTime() + "\"}";
    
    Serial.println("Sending JSON:");
    Serial.println(json);
    postJson(json);
}

