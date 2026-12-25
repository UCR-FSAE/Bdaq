#pragma once

#include <elapsedMillis.h>

// thermistor things
#define THERM_1_PIN 2
#define THERM_2_PIN 3

namespace thermistors {
    void begin();
    void update(elapsedMillis&);
}
