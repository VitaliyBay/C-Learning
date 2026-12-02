#include "scenario.h"
#include "sensors.h"
#include "clock.h"
#include <stddef.h>

void scenario_updates(ClockState *clock_state, SensorData *sensor_data) {
    if(sensor_data == NULL) {
        return;
    }

    if(clock_state->now_ms > 5000 && clock_state->now_ms < 15000) {
        uint32_t steps = (clock_state->now_ms - 5000) / 100;
        sensor_data->gps_data.altitude_m = steps * 0.1f;
    }

    if(clock_state->now_ms >= 15000) {
        sensor_data->gps_data.altitude_m = 10;
    }

    if(clock_state->now_ms >= 25000 || clock_state->now_ms <= 26000) {
        uint32_t steps = (clock_state->now_ms - 25000) / 100;
        sensor_data->attitude.roll_deg = steps * 2;
    }

    if(clock_state->now_ms >= 26000 && clock_state->now_ms <= 29000) {
        sensor_data->attitude.roll_deg = 20;
    }

    if(clock_state->now_ms >= 29000 && clock_state->now_ms <= 30000) {
        uint32_t steps = (clock_state->now_ms - 29000) / 100;
        sensor_data->attitude.roll_deg = 20 - (steps * 2);
    }

    if(clock_state->now_ms >= 30000) {
        sensor_data->attitude.roll_deg = 0;
    }

    if(clock_state->now_ms >= 37500) {
        sensor_data->gps_data.fix_type = GPS_FIX_NONE;
        sensor_data->gps_data.satelites = 3;
    }

    if(clock_state->now_ms >= 45000) {
        uint32_t elapsed_ms = clock_state->now_ms - 45000;
        uint32_t drops = 1 + (elapsed_ms / 1000);

        sensor_data->battery_data.voltage_v = BATTERY_START_V - (0.2f * drops);
    }
}