#pragma once
#include <elapsedMillis.h>
#include "data_input.h"

extern elapsedMillis current_time_ms;

extern data_input<CoolingData> coolingInput;
extern data_input<WheelSpeedData> wheelSpeedInput;
extern data_input<ShockPotData> shockPotInput;
extern data_input<BrakeTempData> brakeTempInput;
// ... //