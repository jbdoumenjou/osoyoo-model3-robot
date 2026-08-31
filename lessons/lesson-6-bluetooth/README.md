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
2. **Move the two jumper caps to the D11/D4 position before uploading.** They ship set to D1/D0, which puts the module on the same pins as the USB/hardware UART — with the caps left there, sketch upload fails (`avrdude: ... not in sync: resp=0x00`, or the port becomes unreachable) because the HC-02 is interfering with the upload line. Move both caps to D11/D4 first, then upload.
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

- First upload attempt failed with the jumper caps still on D1/D0 (see Issues & solutions) — moving them to D11/D4 fixed the sync errors.
- After that, uploads kept intermittently failing with the port disappearing entirely (`/dev/ttyACM0: No such file or directory`), cycling connect/disconnect. Turned out we were powering the robot from the computer's USB port alone, with the robot battery disconnected. Plugging in the robot battery (motors + HC-02 drawing power from it instead of USB) made the port stable and uploads/testing worked normally.
- Once both fixes were in place, pairing and driving from the OSOYOO app worked as expected — all four turn directions and both gears responded.

## What we learned

- **A USB port alone often can't power the whole robot.** The Arduino's logic is fine on USB, but once motors (and a Bluetooth module) are in the picture, current draw spikes can exceed what the host's USB port supplies, causing the board to brown out and disconnect/reconnect in a loop. Keep the robot's own battery connected (shield switched on) whenever motors might run — during upload it's fine to leave it off, but for driving/testing, power the motors from the battery, not the PC's USB port.
- **A failed upload can have two very different causes that look similar** at first glance: a wiring issue (jumper caps in the wrong position, blocking the UART) gives sync errors while the port still exists; a power issue (board browning out) makes the port disappear/reappear entirely. Checking whether `/dev/ttyACM0` (or equivalent) exists at all is a quick way to tell them apart.

## Issues & solutions

- **Steering angle checks are always true.** `get_status()`'s `cs.angle` comparisons in the official sketch use `=` instead of `==` (e.g. `if(cs.angle=1)`), which *assigns* rather than compares — the condition is always truthy, so the first matching branch inside each turn case always fires regardless of the actual wheel angle. Left as-is here to match the official/stock sketch; worth fixing to `==` if you want the two-speed turn sharpness to actually work.
- **Upload fails with `avrdude: ... not in sync: resp=0x00`.** Jumper caps were still on D1/D0 instead of D11/D4 (see Wiring above) — the HC-02 was sitting on the same pins as the USB upload line and interfering with it. Fix: move both caps to D11/D4.
- **Upload fails with the port vanishing entirely** (`OS error: cannot open port /dev/ttyACM0: No such file or directory`, connect/disconnect looping in the OS). Not a sketch or jumper issue — the robot was powered only from the computer's USB port, and the combined current draw of the Arduino + motors + HC-02 browned out the port, causing the board to keep resetting. Fix: connect the robot's own battery (shield power switch on) so motors/module draw from it instead of USB; USB then only needs to power the Arduino's logic.
