#pragma once

#include <elapsedMillis.h>

// flow meter things
#define FLOW_IN_PIN 14
#define FLOW_K_FACTOR     0.328f
#define FLOW_INTERVAL_MS  1000
#define FLOW_DEBOUNCE_US  500

namespace flow_meter {
    void begin();
    void update(elapsedMillis&);
}
