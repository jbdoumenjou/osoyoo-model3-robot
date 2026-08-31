# Lesson 6 — Bluetooth Smartphone Control

**Official page:** <https://osoyoo.com/2020/05/22/osoyoo-model-3-v2-0-robot-car-lesson-6-imitation-driving-with-bluetooth/>

## Goal

Drive the robot from a smartphone: a virtual steering wheel and forward/reverse gear in the OSOYOO app mimic a real car's controls, sent to the robot over Bluetooth.

## Components

Only one new part compared to Lesson 5.

| Item | Qty |
|------|-----|
| Everything from previous lessons | 1 |
| HC-02 Bluetooth module (included in kit) | 1 |
| Smartphone with the OSOYOO imitation-driving app | 1 |

## Wiring

1. Plug the HC-02 module into its dedicated slot on the Motor Shield.
2. **Move the two jumper caps to the D11/D4 position.** They ship set to D1/D0 — if left there, this sketch won't see any Bluetooth data. Move both caps to D11/D4 before uploading.
3. **Do not remove any wiring from Lesson 1** — the motor connections stay as they are.

The module talks to the Arduino over `SoftwareSerial` on D11 (RX, wired to the module's TX) and D4 (TX, wired to the module's RX) — separate from the hardware UART (D0/D1) used by `Serial`/USB, so uploading and Bluetooth control don't conflict.

## Software

- Arduino IDE 1.1.16 or later
- No extra library beyond the bundled `SoftwareSerial`
- Program: `../../code/lesson6/lesson6.ino`
  - Source: <https://osoyoo.com/driver/lesson6a.zip>
- App: **OSOYOO Imitation Driving**
  - Android: Google Play, or direct APK at <https://osoyoo.com/test/mockdrive.apk>
  - iOS: Apple App Store

## Pin mapping

| Component | Arduino Pin |
|-----------|------------|
| Bluetooth (SoftwareSerial RX, ← module TX) | D11 |
| Bluetooth (SoftwareSerial TX, → module RX) | D4 |
| Right motor direction IN1 | D7 |
| Right motor direction IN2 | D8 |
| Left motor direction IN3 | D9 |
| Left motor direction IN4 | D10 |
| Right motor speed (ENA) | D5 |
| Left motor speed (ENB) | D6 |

## How it works

`do_Uart_Tick()` (called every `loop()`) buffers bytes arriving on the `SoftwareSerial` line until ~100ms pass without new data, then parses the buffered packet with `get_status()`: byte 0 is a command letter, followed by a signed one-digit steering angle, a variable-length speed number, and a trailing direction digit, comma-separated.

The command letter selects a motor action:
- `M`: drive forward at `SPEED`.
- `B`: drive backward at `SPEED`.
- `L` / `R`: turn left/right, biasing wheel speed by how sharp the steering wheel angle is (`cs.angle` 1 or 2).
- `X` / `Y`: reverse while turning (back-left / back-right), same angle-based biasing.
- `E` / `J`: stop.

`SPEED` and `TURNSPEED` are derived from the app's speed slider (`cs.speed`) each tick, clamped to 250.

## Pairing & test procedure

1. Move the jumper caps to D11/D4, then upload `lesson6.ino`.
2. Install the OSOYOO imitation-driving app on your phone.
3. **Android**: pair with the `HC02` device in the phone's Bluetooth settings first (PIN `1234`), then open the app and tap **BT Search** to connect.
   **iOS**: open the app, tap Connect, and pick `HC02` from the list — no separate OS-level pairing step.
4. Turn on the in-app Engine toggle, then use the virtual steering wheel and forward/reverse gear to drive. Verify all four turn directions and both gears respond.

## Our notes

<!-- Add your observations here -->

## What we learned

<!-- Fill in after completing the lesson -->

## Issues & solutions

- **Steering angle checks are always true.** `get_status()`'s `cs.angle` comparisons in the official sketch use `=` instead of `==` (e.g. `if(cs.angle=1)`), which *assigns* rather than compares — the condition is always truthy, so the first matching branch inside each turn case always fires regardless of the actual wheel angle. Left as-is here to match the official/stock sketch; worth fixing to `==` if you want the two-speed turn sharpness to actually work.
