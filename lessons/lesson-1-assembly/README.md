# Lesson 1 — Basic Robot Car Assembly

**Official page:** <https://osoyoo.com/2020/05/22/osoyoo-model-3-v2-0-robot-car-lesson-1-basic-robot-car-assembly/>

## Goal

Assemble the OSOYOO Model-3 chassis and verify that all motors, the motor shield, the board, and the battery box work together correctly.

Expected test sequence after upload: **forward → backward → left turn → right turn → stop**.

## Components

| Item | Qty |
|------|-----|
| OSOYOO Basic Board (Arduino UNO R3 compatible) | 1 |
| OSOYOO Motor Shield V1.1/V1.2 | 1 |
| Voltage Meter | 1 |
| Car Chassis | 1 |
| Motor with wires | 4 |
| Wheels | 4 |
| Universal Wheel | 1 |
| 9V Battery Box | 1 |
| 9V Battery | 1 |
| Phillips Screwdriver | 1 |
| Hex Screwdriver | 1 |
| 20-pin Female-to-Female Cable (15 cm) | 1 |
| 3-pin Female-to-Female Cable (15 cm) | 1 |

## Assembly steps

1. Remove the protective film from the chassis.
2. Install the 4 motors underneath the chassis using M3 hex screws and nuts.
3. Install the universal wheel with M3 screws and copper pillars.
4. Secure the universal wheel to the chassis base.
5. Mount the OSOYOO UNO board using M3 plastic screws, pillars, and nuts.
6. Attach the battery box with M3 Phillips screws and nuts.
7. Stack the Motor Shield onto the UNO board.
8. Install the voltage meter using M3 plastic screws, pillars, and nuts.
9. Mount the wheels on the motor shafts.

## Wiring

- Motor leads → Motor Shield motor ports
- Battery box → Motor Shield power terminals
- Voltage meter → Motor Shield via 3-pin cable

## Pin mapping (Motor Shield default jumper configuration)

| Pin | Function |
|-----|----------|
| D5  | ENA — speed control for motors K1/K2 (PWM) |
| D6  | ENB — speed control for motors K3/K4 (PWM) |
| D7  | IN1 — direction control K1/K2 |
| D8  | IN2 — direction control K1/K2 |
| D9  | IN3 — direction control K3/K4 |
| D10 | IN4 — direction control K3/K4 |

## Motor control logic

| IN1 | IN2 | Motors K1/K2 |
|-----|-----|--------------|
| HIGH | LOW | Forward |
| LOW | HIGH | Backward |

| IN3 | IN4 | Motors K3/K4 |
|-----|-----|--------------|
| HIGH | LOW | Forward |
| LOW | HIGH | Backward |

PWM values on ENA/ENB (0–255) regulate speed.

## Software

- Arduino IDE 1.1.16 or later
- Sketch: `../../code/lesson1/lesson1.ino`
  - Source: <https://osoyoo.com/picture/2WD_Car_V2.0/code/lesson-1.zip>
  - Note: the sketch uses `delay(1000)` (1 s per move), not 2 s as stated in the tutorial text.

## Test procedure

1. Make sure the Motor Shield power switch is **OFF**.
2. Install the 9V battery — **check polarity** (reversed polarity can damage the board).
3. Place the car on the ground.
4. Turn the Motor Shield switch **ON**.
5. The car should execute: forward → backward → left → right → stop.

## Important notes

- Battery must supply at least **7.2 V** for correct operation — check the voltage meter.
- **Disconnect the battery or USB power before uploading code.**
- The six jumper caps on the Motor Shield connect the default pins; they can be repositioned for custom configurations.
- Motor Shield reference: <https://osoyoo.com/2023/01/16/introduction-of-osoyoo-motor-shield-v1-1-v1-2/>

## Our notes

<!-- Add your observations here -->

## What we learned

<!-- Fill in after completing the lesson -->

## Issues & solutions

<!-- Document any problems you hit and how you fixed them -->
