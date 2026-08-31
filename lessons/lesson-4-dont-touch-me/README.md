# Lesson 4 — Don't Touch Me

**Official page:** <https://osoyoo.com/2020/05/22/osoyoo-model-3-robot-learning-kit-lesson-4-dont-touch-me/>

## Goal

Give the robot a "sense of personal space": an ultrasonic sensor watches for objects in front, the robot backs away when something gets too close, sounds a buzzer while backing away, and otherwise creeps forward to keep a roughly constant distance.

## Components

| Item | Qty |
|------|-----|
| Everything from previous lessons | 1 |
| HC-SR04 ultrasonic sensor | 1 |
| SG90 servo motor (pans the sensor) | 1 |
| Ultrasonic sensor mount/holder | 1 |
| Buzzer module | 1 |
| M1.4×8 screws and nuts | as needed |
| 20-pin female-to-female cable (15cm) | 1 |

## Wiring

1. Mount the ultrasonic sensor on its holder/bracket, attached to the servo horn.
2. Connect the servo to the Motor Shield's servo port.
3. Connect the HC-SR04 VCC/GND to 5V/GND, and its Trig/Echo pins to the Arduino.
4. Connect the buzzer module's signal pin to the Arduino.
5. **Do not remove any wiring from Lesson 1** — the motor connections stay as they are.

## Software

- Arduino IDE 1.1.16 or later
- Requires the `Servo` library (bundled with the Arduino IDE)
- Program: `../../code/lesson4/lesson4.ino`
  - Source: <https://osoyoo.com/picture/2WD_Car_V2.0/code/lesson4.zip>
- Stabilized variant with remote on/off: `../../code/lesson4_stable/lesson4_stable.ino` (see Issues & solutions below) — also requires the **IRremote** library (v4.3.1+) and the Lesson 2 IR receiver wired on D12

## Pin mapping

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
| IR receiver signal (`lesson4_stable.ino` only) | D12 |

## How it works

On boot, the servo centers the ultrasonic sensor (writes 90°) and holds for 2 seconds — **the sensor must be facing straight forward when this happens**, otherwise obstacle detection will be off-axis for the whole run. `watch()` then repeatedly pulses Trig and times the Echo pulse to compute distance in cm (`pulseIn(...) * 0.01657`).

Each loop, based on the measured `dist` against `distancelimit` (8 cm):
- `dist < 8`: too close — buzzer sounds (active-low: `LOW` = on) and the robot backs away (`go_Back()`).
- `8 <= dist < 100`: buzzer off, robot creeps forward (`go_Advance()`).
- `dist >= 100`: nothing detected in range — robot stops (`stop_Stop()`).

Distance readings are printed to Serial for debugging.

## Test procedure

1. Upload `lesson4.ino`.
2. Power on and wait for the initial 2-second servo centering — make sure the sensor is pointed straight ahead during this step.
3. Hold a hand or object in front of the sensor: move it closer than ~8cm and the robot should back away with the buzzer sounding; hold it between 8cm and 100cm and the robot should creep forward; move it out of range and the robot should stop.

## Our notes

<!-- Add your observations here -->

## What we learned

<!-- Fill in after completing the lesson -->

## Issues & solutions

- **Continuous forward/backward oscillation.** The original sketch drives forward the instant distance is above 8cm, so it keeps overshooting past that limit, backs off, then immediately drives forward again — a permanent back-and-forth right at the limit.
  - Fix: `../../code/lesson4_stable/lesson4_stable.ino` replaces this with a 3-zone state machine with hysteresis:
    - `dist < 8cm` (`distanceBack`) → **BACKING**: back away, beep fast.
    - `8–15cm`: → **STOPPED**: hold still (reached either by backing off from below 8cm, or by an obstacle approaching from far away).
    - `dist > 15cm` (`distanceAdvance`): → **ADVANCING**: creep forward.
    
    The key point is that STOPPED only switches back to ADVANCING once the obstacle has clearly cleared past 15cm, not the instant it's no longer under 8cm — so the robot reacts, settles in the neutral zone, and only resumes once the obstacle has genuinely moved out of the way (or been pushed back), instead of oscillating forever against a fixed obstacle like a wall. Same wiring and pin mapping as above, just a different sketch.
- **No reaction to an approaching-but-still-far obstacle.** With only distance thresholds, the robot ignores an obstacle that's actively closing in until it hits the hard 8cm limit — it would rather wait passively than ease off early.
  - Fix: `lesson4_stable.ino` also compares each reading to the previous one. Outside the BACKING zone, if distance drops by more than 2cm since the last reading (more than the HC-SR04's usual ±1cm measurement noise), the robot considers the obstacle to be closing in and eases back gently (`SPEED_SLOW`, half the normal speed) instead of holding its current state. The hard 8cm limit still triggers a full-speed emergency back-off as before.
- **Flat, monotone buzzer.** The original sketch just turns the buzzer fully on or off — no variation in how "urgent" it sounds regardless of how close the object is.
  - Fix: `lesson4_stable.ino` also replaces this with a proximity beeper — beeps get faster as the object gets closer (like a car parking sensor), staying silent beyond `distanceMax` (100cm). Since the kit's buzzer is an active module (fixed pitch, on/off only, driven by `digitalWrite`), only the beep *rhythm* can be varied, not the tone/pitch.
- **`pulseIn` returning 0 when nothing is in range.** `pulseIn()` returns 0 if the echo pulse never arrives (no obstacle within the sensor's range), and `0 * 0.01657 = 0` — the code then reads this as "object at 0cm" and backs away forever instead of driving forward with nothing around.
  - Fix: `lesson4_stable.ino`'s `watch()` uses `pulseIn(Echo_PIN, HIGH, 30000UL)` (30ms timeout) and explicitly treats a 0 reading as "nothing in range" (`distanceMax`), not "very close".
- **No way to turn it off.** The original sketch starts driving as soon as it's powered on — inconvenient when you just want to plug it in on a bench.
  - Fix: `lesson4_stable.ino` also wires up the Lesson 2 IR receiver (signal on **D12**, same wiring as Lesson 2, requires the `IRremote` library) and starts with the behavior OFF. Press **OK** on the remote to toggle it on/off — pressing OK while active stops the motors and silences the buzzer immediately.
