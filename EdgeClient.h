#ifndef EDGE_CLIENT_H
#define EDGE_CLIENT_H

#include <HTTPClient.h>
#include "WiFiConfig.h"

class EdgeClient {
private:
    WiFiConfig* wifi;
    const char* url;

    String getISOTime();
    void postJson(const String& json);

public:
    EdgeClient(WiFiConfig* wifi, const char* url);
    void begin();
    void sendMonitoringData(double lat, double lng, double temp, double hum);
};

#endif
