#ifndef SENSOR_H
#define SENSOR_H

#include "EventHandler.h"

class Sensor : public EventHandler {
protected:
    int pin; 
    EventHandler* handler; 

    void trigger(Event event) {
        if (handler) handler->on(event);
    }

public:

    Sensor(int pin, EventHandler* eventHandler = nullptr);

    virtual void update() {};

    void on(Event event) override;
    void setHandler(EventHandler* eventHandler);
};

#endif // SENSOR_H