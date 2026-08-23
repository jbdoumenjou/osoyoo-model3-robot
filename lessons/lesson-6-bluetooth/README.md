# Lesson 6 — Bluetooth Smartphone Control

## Goal

Control the robot car from a smartphone using the Bluetooth module and the OSOYOO driving simulator app.

## Components used

- Bluetooth module (HC-05 or equivalent, included in kit)
- Smartphone with the OSOYOO app installed
- Everything from previous lessons

## Steps

1. Connect the Bluetooth module to the Arduino UART pins (TX→RX, RX→TX, VCC, GND).
2. Upload the Bluetooth control sketch from `../../code/lesson6_bluetooth/`.
3. Pair the smartphone with the Bluetooth module (default PIN: usually `1234` or `0000`).
4. Open the OSOYOO driving app and connect to the module.
5. Test all directional controls from the app.

## Notes

<!-- Add your observations here -->

## Pin mapping

| Component        | Arduino Pin |
|------------------|------------|
| BT TX            | RX (0)     |
| BT RX            | TX (1)     |

## App info

- App name: <!-- e.g. "OSOYOO Robot Car" -->
- Platform: <!-- Android / iOS -->
- Download link: <!-- add link -->

## What we learned

<!-- Fill in after completing the lesson -->

## Issues & solutions

<!-- Document any problems you hit and how you fixed them -->
