#pragma once
#include <elapsedMillis.h>

// wheel_speed things
#define HALL_RIGHT_PIN 6
#define HALL_LEFT_PIN 7

namespace wheel_speed {
    enum Wheel : uint8_t {
        RR = 0,
        RL,
        COUNT
    };

    void begin();
    void update(elapsedMillis&);
}
