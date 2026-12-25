#pragma once

#include <elapsedMillis.h>

// can things
// #define

class fan_driver {
  public:
    void begin();
    void update(elapsedMillis&);
};