#pragma once

#include <elapsedMillis.h>

// can things
#define FAN_PWM_PIN 22

class fan_driver {
  public:
    void begin();
    void update(elapsedMillis&);
};