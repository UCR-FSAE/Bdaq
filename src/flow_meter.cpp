#include <Arduino.h>
#include "flow_meter.h"
#include "inputs.h"

namespace flow_meter {

static volatile uint32_t pulse_count   = 0;
static volatile uint32_t last_pulse_us = 0;
static uint32_t last_update_ms = 0;

static void flow_isr() {
    uint32_t t = micros();
    if (t - last_pulse_us > FLOW_DEBOUNCE_US) {
        pulse_count++;
        last_pulse_us = t;
    }
}

void begin() {
    pinMode(FLOW_IN_PIN, INPUT_PULLUP);
    attachInterrupt(digitalPinToInterrupt(FLOW_IN_PIN), flow_isr, FALLING);
    last_update_ms = 0;   // main resets current_time_ms to 0 after setup
}

void update(elapsedMillis& current_time_ms) {
    uint32_t now_ms     = current_time_ms;
    uint32_t elapsed_ms = now_ms - last_update_ms;
    if (elapsed_ms < FLOW_INTERVAL_MS) return;   // not time yet

    noInterrupts();
    uint32_t count = pulse_count;
    pulse_count = 0;
    interrupts();

    float pulse_hz = (count * 1000.0f) / (float)elapsed_ms;

    coolingInput.data.flowLpm = pulse_hz * FLOW_K_FACTOR;
    coolingInput.timestampMs  = now_ms;
    coolingInput.updated      = true;

    last_update_ms = now_ms;
}

}