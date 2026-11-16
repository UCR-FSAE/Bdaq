#include <Arduino.h>
#include "FLOW.h"

// flow meter calibration: prints raw pulses/sec to determine K-factor
FLOW flow_meter(29);

void setup() {
  Serial.begin(115200);
  flow_meter.begin();
}

void loop() {
  static uint32_t last_print_ms = 0;
  uint32_t now = millis();
  if (now - last_print_ms >= 1000) {
    float hz = flow_meter.read_pulse_hz();
    Serial.print("Pulses/sec: ");
    Serial.println(hz, 2);
    last_print_ms = now;
  }
}
