#pragma once

#include <elapsedMillis.h>
#include "data_input.h"

// can things
#define VEH_RX_PIN 18
#define VEH_TX_PIN 19
#define IR_RX_PIN 20
#define IR_TX_PIN 21

class can_manager {
  public:
    void begin();
    void update(elapsedMillis&);

    template <typename T>
    void broadcastIfNew(ADDR, data_input<T>&);
};