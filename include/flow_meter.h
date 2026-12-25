#pragma once

#include <elapsedMillis.h>

// flow meter things
// #define

namespace flow_meter {
    void begin();
    void update(elapsedMillis&);
}
