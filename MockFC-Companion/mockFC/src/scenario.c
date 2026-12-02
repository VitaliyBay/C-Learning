#include "scenario.h"
#include "sensors.h"
#include "clock.h"
#include <stddef.h>

typedef struct {
    uint32_t time_ms;
    uint8_t value;
}  GPS_MOCK;

static const GPS_MOCK gps_mock_arr[] =
{
    {35000, 12},
    {35500, 10},
    {36000, 8},
    {36500, 6},
    {37000, 4},
    {37500, 3}
};

#define GPS_SCHEDULE_LEN (sizeof(gps_mock_arr) / sizeof(gps_mock_arr[0]))

static void apply_gps_schedule(uint32_t now_ms, GpsData *gps_data) {
    for(size_t i = GPS_SCHEDULE_LEN; i-- > 0; ) {
        if(now_ms >= gps_mock_arr[i].time_ms) {
            gps_data->satelites = gps_mock_arr[i].value;
            break;
        }
    }

    if(now_ms >= 37500) {
        gps_data->fix_type = GPS_FIX_NONE;
    }
}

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

    apply_gps_schedule(clock_state->now_ms, &sensor_data->gps_data);

    if(clock_state->now_ms >= 45000) {
        uint32_t elapsed_ms = clock_state->now_ms - 45000;
        uint32_t drops = 1 + (elapsed_ms / 1000);

        sensor_data->battery_data.voltage_v = BATTERY_START_V - (0.2f * drops);
    }
}