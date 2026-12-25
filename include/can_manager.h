#pragma once

#include <elapsedMillis.h>

// can things
// #define

class can_manager {
  public:
    void begin();
    void update(elapsedMillis&);

    template <typename T>
    void broadcastIfNew(ADDR, data_input<T>);
};