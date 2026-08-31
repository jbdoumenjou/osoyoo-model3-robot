# Lesson 5 — Obstacle Avoidance

**Official page:** <https://osoyoo.com/2020/05/22/osoyoo-model-3-v2-0-robot-car-lesson-5-obstacle-avoidance/>

## Goal

Turn the "sense of personal space" from Lesson 4 into real navigation: the robot drives forward, and whenever an obstacle gets too close it stops, scans left/right with the ultrasonic sensor on the servo, and picks a turn (or backs up) based on which directions are actually clear.

## Components

No new hardware — this lesson reuses the Lesson 4 build as-is.

| Item | Qty |
|------|-----|
| Everything from Lesson 4 (chassis, motors, HC-SR04, SG90 servo, buzzer) | 1 |

## Wiring

Same wiring as Lesson 4 — nothing to add or move. If the Lesson 4 build is already assembled, leave it exactly as it is.

## Software

- Arduino IDE 1.1.16 or later
- Requires the `Servo` library (bundled with the Arduino IDE)
- Program: `../../code/lesson5/lesson5.ino`
  - Source: <https://osoyoo.com/picture/2WD_Car_V2.0/code/lesson5.zip>

## Pin mapping

Identical to Lesson 4:

| Component | Arduino Pin |
|-----------|------------|
| Servo signal | D11 |
| Buzzer | D13 |
| Ultrasonic Echo | D2 |
| Ultrasonic Trig | D3 |
| Right motor IN1 | D7 |
| Right motor IN2 | D8 |
| Left motor IN3 | D9 |
| Left motor IN4 | D10 |
| Right motor speed (ENA) | D5 |
| Left motor speed (ENB) | D6 |

## How it works

On boot, the servo centers the sensor (writes 90°) and holds for 2 seconds — **the sensor must be facing straight forward when this happens**, same requirement as Lesson 4.

The main loop (`auto_avoidance()`) alternates between two modes:

- **Driving straight**: for `LPT` (2) loop iterations, the robot just drives forward at `SPEED`.
- **Scanning** (`watchsurrounding()`): every `LPT`-th iteration, the robot stops and sweeps the servo through 5 fixed angles — center (90°) → left-diagonal (120°) → left (170°) → center again (90°) → right-diagonal (40°) → right (0°) — measuring distance at each stop. Any reading under `distancelimit` (30cm, or `sidedistancelimit` for the two side angles) marks that direction as blocked, sounding the buzzer. The result is packed into a 5-bit string (`"LRCLR"`-style, one bit per direction) describing which of the 5 directions are obstructed.

`auto_avoidance()` then pattern-matches that 5-bit string against a table of cases: a single side blocked → speed up the opposite wheel to slip past ("SLIT right/left"); front-ish combinations → pivot right or left (`go_Right()`/`go_Left()` for `turntime` ms); most/all directions blocked → back up, veering toward whichever back corner is clearer. After acting, it re-centers the servo to 90° and resumes driving forward.

As a safety net, every cycle also takes one more forward-facing reading: if it's under `distancelimit`, the robot backs up immediately, and if that happens on 25 consecutive cycles it stops outright — this catches obstacles the periodic scan might miss between sweeps.

Distance readings and the chosen action are printed to Serial for debugging.

## Test procedure

1. Upload `lesson5.ino`.
2. Power on and wait for the initial 2-second servo centering — make sure the sensor is pointed straight ahead during this step. If it isn't, power-cycle and redo the alignment.
3. Place obstacles in front of and to the sides of the robot in an open area (a room with clutter on a table works well per the official tutorial). Verify the robot drives forward when clear, stops and scans when something is within ~30cm ahead, and turns or backs away appropriately depending on which side is blocked.

## Our notes

<!-- Add your observations here -->

## What we learned

<!-- Fill in after completing the lesson -->

## Issues & solutions

- **The robot only spun in place, never drove straight.** One wheel (left) simply wasn't turning while the other worked fine — classic symptom of an asymmetric drive. We wrote a small diagnostic sketch, `../../code/diagnostics/motor_test/motor_test.ino`, that drives each motor independently (right only, then left only, then both) so a dead/weak side is obvious at a glance.
  - Turned out to be nothing electrical at all: a tangle of hair had wound itself around the wheel's mechanism and was physically jamming it. Cleared it out and the wheel span freely again, no rewiring needed.
  - Good reminder before chasing wiring or code bugs: check that the wheels turn freely by hand first. A physical jam — hair, a stray zip-tie end, dust bunnies — can look exactly like a dead motor or a bad connection.
