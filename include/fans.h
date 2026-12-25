#pragma once

#include <elapsedMillis.h>

// fan things
#define FAN_PWM_PIN 22
#define FAN_UPDATE_FREQUENCY_HZ 1

extern uint32_t poll_start_time;

class fan_driver {
  public:
    void begin();
    void update(elapsedMillis&);
  private:
    uint32_t poll_start_time = 0;
};