#pragma once
#include <Arduino.h>

// all sensors use one data_input object
// peripheral reading implementations fill in the object
// can broadcastIfNew only writes when an object is updated, then clears it
template <typename T>
struct data_input {
    uint32_t timestampMs = 0;
    T data{}; // broadcasted units (lpm, rpm, degC, etc.)
    volatile bool updated = false;
};

// CAN addresses MUST UPDATE
enum ADDR : uint32_t {
    COOLING_ADDR        = 0x01,
    WHEEL_SPEED_ADDR    = 0x02,
    SHOCK_POTS_ADDR     = 0x03,
    IR_TEMPS_ADDR       = 0x04,
    // ... //
};

// --------------- Data types --------------------------------
struct CoolingData { float flowLpm, tempC[2]; };
struct WheelSpeedData { float frequencyHz[2], speedRpm[2]; };
struct ShockPotData { float travelMm[2]; };
struct BrakeTempData { float tempC[2]; };

// an important note, any data which is collected on both wheels
// is split into 2, where index 0 = right and index 1 = left
// as seen from the top, with the nose facing North
