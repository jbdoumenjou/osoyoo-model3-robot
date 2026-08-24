# Lesson 2 — Infrared Remote Control

**Official page:** <https://osoyoo.com/2020/05/22/osoyoo-model-3-v2-0-robot-car-lesson-2-ir-remote-controlled/>

## Goal

Drive the robot car (forward, backward, left, right, stop) with an infrared remote instead of a fixed sequence.

## Components

| Item | Qty |
|------|-----|
| Everything from Lesson 1 | 1 |
| IR receiver module | 1 |
| IR remote control | 1 |

## Wiring

The IR receiver plugs directly into the dedicated 3-pin header on the Motor Shield V1.1/V1.2 (signal / VCC / GND) — no loose jumper wires needed. The signal pin is wired to Arduino **D12**.

## Software

- Arduino IDE 1.1.16 or later
- Required library: **IRremote** (v4.3.1 or later) — install via Sketch → Include Library → Manage Libraries, search "IRremote"
- Program: `../../code/lesson2/lesson2.ino`
  - Source: <https://osoyoo.com/picture/2WD_Car_V2.0/code/lesson2.zip>
- Troubleshooting sketch: `../../code/lesson2_irdemo/irdemo2.ino` (kept in its own sketch folder — the Arduino IDE won't compile two sketches with `setup()`/`loop()` in the same folder)
  - Source: <https://osoyoo.com/wp-content/uploads/samplecode/irdemo2.ino>

## Button mapping

The codes below are hard-coded in `lesson2.ino` and match the remote bundled with this kit. If your remote isn't detected, see **Troubleshooting**.

| Button | Command | Code (decimal) |
|--------|---------|-----------------|
| ▲ | Forward | 24 |
| ▼ | Backward | 82 |
| ◄ | Turn left | 8 |
| ► | Turn right | 90 |
| OK | Stop | 28 |
| # | Small left turn | 13 |

## Test procedure

1. Make sure the Motor Shield switch is **OFF** before uploading.
2. Upload `lesson2.ino` (unplug the battery/USB conflict as in Lesson 1).
3. Power on and press each remote button — the car should move only while a direction is held, and stop shortly after release.

## Troubleshooting

If pressing buttons does nothing, your remote likely sends different codes than the ones hard-coded above:

1. Upload `irdemo2.ino` instead.
2. Open the Serial Monitor (9600 baud).
3. Press each remote button and note the printed decimal code.
4. Replace the `IR_ADVANCE`, `IR_BACK`, `IR_LEFT`, `IR_RIGHT`, `IR_STOP`, `IR_turnsmallleft` values in `lesson2.ino` with the codes you observed, then re-upload.

## Our notes

<!-- Add your observations here -->

## What we learned

<!-- Fill in after completing the lesson -->

## Issues & solutions

<!-- Document any problems you hit and how you fixed them -->
