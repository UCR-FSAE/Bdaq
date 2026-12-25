#pragma once

#include <elapsedMillis.h>

// thermistor things
// #define

namespace thermistors {
    void begin();
    void update(elapsedMillis&);
}
