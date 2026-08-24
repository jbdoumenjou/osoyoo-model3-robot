# Lesson 3 — Line Tracking

**Official page:** <https://osoyoo.com/2020/05/22/osoyoo-model-3-v2-0-robot-car-lesson-3-line-tracking/>

## Goal

Make the robot autonomously follow a black line (20–30mm wide, bends no sharper than 90°) on a white surface using a 5-channel IR line-tracking sensor.

## Components

| Item | Qty |
|------|-----|
| Everything from previous lessons | 1 |
| 5-channel tracking sensor module | 1 |
| 7-pin 25cm female-to-female cable | 1 |
| M3×10 hex screws, M3×30+6 copper pillars, M3 nuts | as needed |
| Hex screwdriver | 1 |

## Wiring

1. Mount the tracking sensor board under the front of the chassis with the M3×10 screws and copper pillars.
2. Connect GND/VCC on the sensor to GND/5V on the Motor Shield.
3. Connect the 5 sensor signal pins (IR1–IR5, left to right) to Arduino **A0, A1, A2, A3, A4** via the 7-pin cable.

## Software

- Arduino IDE 1.1.16 or later
- No extra library needed — motor control is done with plain `digitalWrite`/`analogWrite`, same as Lesson 1
- Program: `../../code/lesson3/lesson3.ino`
  - Source: <https://osoyoo.com/picture/V2.0_Model_3_Robot/code/lesson3.zip>
  - Note: the file's header comment is copy-pasted from an unrelated OSOYOO WiFi tutorial — harmless, the actual code below it is the line-tracking logic.

## Sensor pin mapping

| Sensor (left → right) | Arduino Pin |
|------------------------|-------------|
| IR1 | A0 |
| IR2 | A1 |
| IR3 | A2 |
| IR4 | A3 |
| IR5 | A4 |

## How it works

Each loop, `read_sensor_values()` builds a 5-character string of 1s (black detected) and 0s (white), e.g. `"10000"` means only the leftmost sensor sees the line. `auto_tracking()` matches that pattern to decide: hard left/right turn, slight left/right steering correction, or full stop when all 5 sensors read black (`"11111"`, used as a stop line at the end of the track). Sensor readings are printed to Serial for debugging.

## Test procedure

1. Prepare a track: black tape (20–30mm wide) on a white/light surface, no bends sharper than 90°.
2. Upload `lesson3.ino`.
3. Place the car with the sensor centered over the line and power on — it should follow the line and stop when it reaches a full black stop line.

## Our notes

<!-- Add your observations here -->

## What we learned

<!-- Fill in after completing the lesson -->

## Issues & solutions

<!-- Document any problems you hit and how you fixed them -->
