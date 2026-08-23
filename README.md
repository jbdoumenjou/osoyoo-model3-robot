# OSOYOO Model-3 Robot Car Kit — Experiments & Notes

A bilingual (English/French) learning journal for father-and-son experiments with the [OSOYOO Model-3 V2.0 Robot Learning Kit](https://osoyoo.com/2020/05/22/osoyoo-model-3-v2-0-robot-learning-kit/).

**Goal:** Assemble, program, and extend the robot car while documenting every step so we can look back, share what we learned, and help others.

---

## Kit overview

The OSOYOO Model-3 is an Arduino-compatible robot car platform that covers:

- Arduino programming basics
- Motor control (DC motors via motor shield)
- Servo control
- Sensor integration (ultrasonic, IR, line-tracking)
- Wireless remote control (infrared)
- Autonomous behaviours (obstacle avoidance, line following)

Official introduction page: <https://osoyoo.com/2020/05/22/osoyoo-model-3-v2-0-robot-learning-kit/>

---

## Repository structure

```
osoyoo-model3-robot/
├── lessons/
│   ├── lesson-1-assembly/           # Assembly & first motor test
│   ├── lesson-2-ir-remote/          # Infrared remote control
│   ├── lesson-3-line-tracking/      # Line-tracking mode
│   ├── lesson-4-dont-touch-me/      # Ultrasonic "don't touch me" alert
│   ├── lesson-5-obstacle-avoidance/ # Autonomous obstacle avoidance
│   └── lesson-6-bluetooth/          # Smartphone Bluetooth control
├── code/                            # Arduino sketches (.ino)
├── notes/                           # General notes, tips, troubleshooting
└── assets/
    └── images/                      # Photos, diagrams, wiring schematics
```

Each lesson folder contains:
- `README.md` — English notes
- `README.fr.md` — French notes / notes en français

---

## Progress

| Lesson | Topic | Status |
|--------|-------|--------|
| 1 | Assembly & motor test | Not started |
| 2 | Infrared remote control | Not started |
| 3 | Line tracking | Not started |
| 4 | Don't touch me (ultrasonic alert) | Not started |
| 5 | Obstacle avoidance | Not started |
| 6 | Bluetooth smartphone control | Not started |

---

## How to use this repo

1. Clone the repo and open a lesson folder.
2. Read the English (`README.md`) or French (`README.fr.md`) notes.
3. Upload the corresponding sketch from `code/` to your Arduino.
4. Have fun — and take notes when something surprising happens!

---

*This project is a personal learning journal, not an official OSOYOO resource.*
