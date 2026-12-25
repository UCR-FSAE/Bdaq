#include "fans.h"
#include "driver/ledc.h"
#include "cooling_curve.h"
#include "inputs.h"

void fan_driver::begin() {
    ledc_timer_config_t ledc_timer = {
    .speed_mode       = LEDC_LOW_SPEED_MODE,
    .duty_resolution  = LEDC_TIMER_11_BIT,  // at 11 bits, 100% is 2048, 50% is 1024, etc. 
    .timer_num        = LEDC_TIMER_0,
    .freq_hz          = (25000), // 25khz
    .clk_cfg          = LEDC_AUTO_CLK
    };
    ESP_ERROR_CHECK(ledc_timer_config(&ledc_timer));

    ledc_channel_config_t ledc_channel = {
    .gpio_num   = FAN_PWM_PIN,
    .speed_mode = LEDC_LOW_SPEED_MODE,
    .channel    = LEDC_CHANNEL_0,
    .timer_sel  = LEDC_TIMER_0,
    .duty       = 0,
    .hpoint     = 0
    };
    ESP_ERROR_CHECK(ledc_channel_config(&ledc_channel));

    // gotta set duty cycle (kinda like queuing it), then update it for the change to take effect
    ESP_ERROR_CHECK(ledc_set_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0, 0));
    ESP_ERROR_CHECK(ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0));
}

void fan_driver::update(elapsedMillis& board_time) {
    // check timer
    if((board_time - poll_start_time) >= (1000 / FAN_UPDATE_FREQUENCY_HZ)) {
        ESP_ERROR_CHECK(ledc_set_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0, degC_TO_PWM(coolingInput.data.tempC[0])));
        ESP_ERROR_CHECK(ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0));

        poll_start_time = board_time;
    }
}
