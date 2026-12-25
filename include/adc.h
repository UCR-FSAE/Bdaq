#pragma once

#include <elapsedMillis.h>

// adc things
#define SHOCK_LEFT_PIN 0
#define SHOCK_RIGHT_PIN 1

namespace adc {
    void begin();
    void update(elapsedMillis&);
}
