# MockFC-Companion

**Status: completed.** All further logic and testing happens on a real drone, see [Drone-Lab](../Drone-Lab/) and [ESP32-MSP](../ESP32-MSP/).

## What was built

- A framed binary protocol with a byte-by-byte parser ([docs/protocol.md](docs/protocol.md))
- Little-endian encoding and the attitude codec
- Validation of sensor values
- A simulated flight controller with a clock, sensors and a timed scenario
- Assert-based tests on the PC

## Run the tests

```
make -C tests all
make -C mockFC/tests all
```

## Known limitations

These are left as they are:

- The battery voltage in the scenario is 0.2 V too low after 45 s.
- `encode_attitude` does not reject out-of-range values.
- Some items in [TASKS.md](TASKS.md) are marked done but are only partly done (Tasks 05, 06, 08, 09, 11, 13). Task 15 is open.
- The request/response exchange between the companion and the mock FC is not implemented.
