# Drone-Lab

Logic that is written and tested on a real 7" drone running Betaflight.

The MSP connection itself lives in [ESP32-MSP](../ESP32-MSP/). This folder is for what is built on top of the data it reads.

## Layout

Folders are added when there is code for them:

- `src/`, `include/` - logic with no hardware calls, so it can be tested on the PC
- `tests/` - PC tests for that logic

## Bench safety

- Remove the propellers before connecting the battery.
- Start with read-only MSP requests. Do not send control or motor commands.
- ESP32 TX goes to FC RX, ESP32 RX to FC TX, with a common ground (3.3 V signals).

## First goals

- [ ] Read battery voltage and compare it with Betaflight Configurator
- [ ] Read attitude while tilting the drone by hand
- [ ] Detect a lost connection with a timeout
