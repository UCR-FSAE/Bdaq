#include <Arduino.h>
#include <elapsedMillis.h>
#include "inputs.h"

#include "adc.h"
#include "thermistors.h"
#include "wheel_speed.h"
#include "flow_meter.h"

#include "can_manager.h"
#include "fans.h"

elapsedMillis current_time_ms;
can_manager can_mgr;
fan_driver fans;

void setup() {
    // serial debugging
    Serial.begin(115200);

    // sensor reading
    adc::begin();
    thermistors::begin();
    wheel_speed::begin();
    flow_meter::begin();

    // can reading/writing
    can_mgr.begin();

    // fan writing/adaptive cooling
    fans.begin();

    current_time_ms = 0;
}

void loop() {
    // collect data (see include/data_input.h "data types" section for full list of data/variables)
    can_mgr.update(current_time_ms);
    adc::update(current_time_ms);
    thermistors::update(current_time_ms);
    wheel_speed::update(current_time_ms);
    flow_meter::update(current_time_ms);

    // drive fans, see include/cooling_curve.h for cooling curve implementation
    fans.update(current_time_ms);

    // write collected data to CAN
    can_mgr.broadcastIfNew(COOLING_ADDR,        coolingInput);
    can_mgr.broadcastIfNew(WHEEL_SPEED_ADDR,    wheelSpeedInput);
    can_mgr.broadcastIfNew(SHOCK_POTS_ADDR,     shockPotInput);
    can_mgr.broadcastIfNew(IR_TEMPS_ADDR,       brakeTempInput);
}