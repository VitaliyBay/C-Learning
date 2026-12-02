#include "clock.h"
#include "scenario.h"
#include <assert.h>
#include <stdio.h>
#include <math.h>

void test_scenario_updates_set_altitude_to_10_when_now_ms_time_is_15000() {
    ClockState clock_state;
    SensorData sensor_data;

    clock_init(&clock_state);
    sensors_init(&sensor_data);

    while (clock_state.now_ms < 15000)
    {
        clock_advance_time(&clock_state);
    }

    scenario_updates(&clock_state, &sensor_data);


    assert(clock_state.now_ms >= 15000);
    assert(sensor_data.gps_data.altitude_m == 10);
}

void test_scenario_updates_altitude_rise_by_0_1_every_100_ms_up_to_15000_ms() {
    ClockState clock_state;
    SensorData sensor_data;

    clock_init(&clock_state);
    sensors_init(&sensor_data);

    while (clock_state.now_ms < 15000)
    {
        clock_advance_time(&clock_state);

        scenario_updates(&clock_state, &sensor_data);

        if(clock_state.now_ms == 5000) {
            assert(sensor_data.gps_data.altitude_m == 0);
        }

        if(clock_state.now_ms == 10000) {
            assert(sensor_data.gps_data.altitude_m == 5.0);
        }

        if(clock_state.now_ms == 14900) {
            assert(fabsf(sensor_data.gps_data.altitude_m - 9.9) < 0.01f);
        }
    }

    assert(clock_state.now_ms >= 15000);
    assert(sensor_data.gps_data.altitude_m == 10);
}

void test_scenario_updates_attitude_roll_deg_rise_by_2_degree_every_100_ms_from_25000_ms_to_26000_ms() {
    ClockState clock_state;
    SensorData sensor_data;

    clock_init(&clock_state);
    sensors_init(&sensor_data);

    while (clock_state.now_ms < 26000)
    {
        clock_advance_time(&clock_state);

        scenario_updates(&clock_state, &sensor_data);

        if(clock_state.now_ms == 25000) {
            assert(sensor_data.attitude.roll_deg == 0);
        }

        if(clock_state.now_ms == 25500) {
            assert(sensor_data.attitude.roll_deg == 10);
        }

        if(clock_state.now_ms == 25800) {
            assert(sensor_data.attitude.roll_deg == 16);
        }
    }

    assert(clock_state.now_ms >= 26000);
    assert(sensor_data.attitude.roll_deg == 20);
}

void test_scenario_updates_attitude_roll_deg_is_20_degree_from_26000_ms_to_29000() {
    ClockState clock_state;
    SensorData sensor_data;

    clock_init(&clock_state);
    sensors_init(&sensor_data);

    while (clock_state.now_ms < 29000)
    {
        clock_advance_time(&clock_state);

        scenario_updates(&clock_state, &sensor_data);

        if(clock_state.now_ms == 26100) {
            assert(sensor_data.attitude.roll_deg == 20);
        }

        if(clock_state.now_ms == 26500) {
            assert(sensor_data.attitude.roll_deg == 20);
        }

        if(clock_state.now_ms == 26800) {
            assert(sensor_data.attitude.roll_deg == 20);
        }
    }

    assert(clock_state.now_ms >= 29000);
    assert(sensor_data.attitude.roll_deg == 20);
}

void test_scenario_updates_attitude_roll_deg_decrease_by_2_degree_every_100_ms_from_29000_ms_to_30000_ms_and_after_is_0() {
    ClockState clock_state;
    SensorData sensor_data;

    clock_init(&clock_state);
    sensors_init(&sensor_data);

    while (clock_state.now_ms < 31000)
    {
        clock_advance_time(&clock_state);

        scenario_updates(&clock_state, &sensor_data);

        if(clock_state.now_ms == 29000) {
            assert(sensor_data.attitude.roll_deg == 20);
        }

        if(clock_state.now_ms == 29500) {
            assert(sensor_data.attitude.roll_deg == 10);
        }

        if(clock_state.now_ms == 29800) {
            assert(sensor_data.attitude.roll_deg == 4);
        }
    }

    assert(clock_state.now_ms >= 31000);
    assert(sensor_data.attitude.roll_deg == 0);
}

void test_scenario_updates_gps_data() {
    ClockState clock_state;
    SensorData sensor_data;

    clock_init(&clock_state);
    sensors_init(&sensor_data);

    while (clock_state.now_ms < 37550)
    {
        clock_advance_time(&clock_state);

        scenario_updates(&clock_state, &sensor_data);

        if(clock_state.now_ms == 35000) {
            assert(sensor_data.gps_data.satelites == 12);
            assert(sensor_data.gps_data.fix_type == GPS_FIX_3D);
        }
        if(clock_state.now_ms == 35500) {
            assert(sensor_data.gps_data.satelites == 10);
            assert(sensor_data.gps_data.fix_type == GPS_FIX_3D);
        }
        if(clock_state.now_ms == 36000) {
            assert(sensor_data.gps_data.satelites == 8);
            assert(sensor_data.gps_data.fix_type == GPS_FIX_3D);
        }
        if(clock_state.now_ms == 36500) {
            assert(sensor_data.gps_data.satelites == 6);
            assert(sensor_data.gps_data.fix_type == GPS_FIX_3D);
        }
        if(clock_state.now_ms == 37000) {
            assert(sensor_data.gps_data.satelites == 4);
            assert(sensor_data.gps_data.fix_type == GPS_FIX_3D);
        }
        if(clock_state.now_ms == 37500) {
            assert(sensor_data.gps_data.satelites == 3);
        }
    }

    assert(clock_state.now_ms >= 37500);
    assert(sensor_data.gps_data.satelites == 3);
    assert(sensor_data.gps_data.fix_type == GPS_FIX_NONE);
}

int main() {
    test_scenario_updates_set_altitude_to_10_when_now_ms_time_is_15000();
    test_scenario_updates_altitude_rise_by_0_1_every_100_ms_up_to_15000_ms();

    test_scenario_updates_attitude_roll_deg_rise_by_2_degree_every_100_ms_from_25000_ms_to_26000_ms();
    test_scenario_updates_attitude_roll_deg_is_20_degree_from_26000_ms_to_29000();
    test_scenario_updates_attitude_roll_deg_decrease_by_2_degree_every_100_ms_from_29000_ms_to_30000_ms_and_after_is_0();

    test_scenario_updates_gps_data();

    printf("[TEST SCENARIO] All tests passed!");

    return 0;
}