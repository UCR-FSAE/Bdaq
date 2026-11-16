#ifndef FLOW_H
#define FLOW_H

#include <Arduino.h>

// Calibration build: outputs raw pulses/second to determine K-factor.
// No K-factor conversion — use the printed Hz values against a known
// flow rate to calculate pulses/L.
class FLOW {
 private:
  uint8_t _pin;
  uint32_t _last_time_ms;
  float _pulse_hz;

 public:
  FLOW(uint8_t pin);
  void begin();
  float read_pulse_hz();
};

#endif // FLOW_H
