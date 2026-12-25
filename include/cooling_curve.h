#pragma once
#include <stdint.h>

// 2048 = 100% duty
// 1536 = 75%
// 1024 = 50%
// 0512 = 25%
uint32_t degC_TO_PWM(float temperature) {
    if (temperature > 45) {
        return 2048;                // 100%
    } else if (temperature > 40) {
        return 1536;                // 75%
    } else if (temperature > 35) {
        return 1024;                // 50%
    }
    return 512;                     // 25%
}
