#include "FLOW.h"

static volatile uint32_t _pulse_count   = 0;
static volatile uint32_t _last_pulse_us = 0;
#define DEBOUNCE_US 500

static void _flow_isr() {
  uint32_t t = micros();
  if (t - _last_pulse_us > DEBOUNCE_US) {
    _pulse_count++;
    _last_pulse_us = t;
  }
}

FLOW::FLOW(uint8_t pin) : _pin(pin), _last_time_ms(0), _pulse_hz(0.0f) {}

void FLOW::begin() {
  pinMode(_pin, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(_pin), _flow_isr, FALLING);
  _last_time_ms = millis();
}

float FLOW::read_pulse_hz() {
  uint32_t now_ms = millis();
  uint32_t elapsed_ms = now_ms - _last_time_ms;

  if (elapsed_ms == 0) return _pulse_hz;

  noInterrupts();
  uint32_t count = _pulse_count;
  _pulse_count = 0;
  interrupts();

  _last_time_ms = now_ms;
  _pulse_hz = (count * 1000.0f) / (float)elapsed_ms;
  return _pulse_hz;
}
