#pragma once

#include <elapsedMillis.h>

// flow meter things
#define FLOW_IN_PIN 14

namespace flow_meter {
    void begin();
    void update(elapsedMillis&);
}
