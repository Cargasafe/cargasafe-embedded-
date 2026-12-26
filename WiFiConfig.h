#ifndef WIFI_CONFIG_H
#define WIFI_CONFIG_H

class WiFiConfig {
private:
    const char* ssid;
    const char* password;

public:
    WiFiConfig(const char* ssid, const char* password);
    void begin();
    bool isConnected();
};

#endif
