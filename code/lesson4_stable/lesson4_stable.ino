/*
 * Lesson 4 "Don't Touch Me" - stabilized variant.
 * Version: 1.3.0 (bump this and the SKETCH_VERSION string below on every change)
 *
 * Behavior: a 3-zone state machine with hysteresis, so the robot reacts to
 * an obstacle, settles, and only resumes once the obstacle has clearly
 * cleared out of the way:
 *   - closer than distanceBack (8cm)    -> BACKING: back away fast, beep fast
 *   - between distanceBack and          -> STOPPED: hold still, silent
 *     distanceAdvance (8-15cm)
 *   - farther than distanceAdvance      -> ADVANCING: creep forward
 *     (15cm) ... but only entered from
 *     STOPPED once distance clears 15cm
 *
 * The key is that STOPPED only transitions back to ADVANCING once distance
 * is clearly above distanceAdvance, not the moment it crosses distanceBack.
 * (The original OSOYOO sketch in ../lesson4/lesson4.ino instead drives
 * forward the instant distance is above 8cm, so it constantly overshoots
 * back under 8cm and oscillates forward/backward with no settling.)
 *
 * On top of that, outside the BACKING zone the robot also compares each
 * reading to the previous one: if the obstacle is closing in (distance
 * dropped by more than approachMargin since the last reading), it eases
 * back slowly instead of waiting to hit the hard 8cm limit. If distance is
 * steady or increasing, it behaves normally (advance/stop per the zone).
 *
 * The buzzer only sounds while an obstacle is within distanceMax, beeping
 * faster the closer it gets, and stays silent otherwise.
 *
 * This version also adds remote control from the Lesson 2 IR remote: the OK
 * button toggles the whole behavior on/off, so the robot doesn't immediately
 * start driving as soon as it's powered on. Requires the same IR receiver
 * wiring as Lesson 2 (signal on D12) and the IRremote library.
 */
#include <Servo.h>
#include "IRremote.hpp"
#define SKETCH_VERSION "1.3.0" // printed to Serial on boot so you can confirm what's flashed
#define SERVO_PIN   11	//servo to D11
#define BUZZ_PIN	13	//buzzer to D13
#define IR_RECEIVE_PIN 12 //IR receiver Signal pin connect to Arduino pin D12

#define IR_STOP 28 //code from IR controller "OK" button, toggles the behavior on/off

#define IN1  7    //Right motor(K1/K2) direction Pin 7
#define IN2  8    //Right motor(K1/K2) direction Pin 8
#define IN3  9    //Left motor(K3/K4) direction Pin 9
#define IN4  10   //Left motor(K3/K4) direction Pin 10
#define ENA  5    //D5 connect to ENA PWM speed pin for Right motor(K1/K2)
#define ENB  6    //D6 connect to ENB PWM speed pin for Left motor(K3/K4)

#define Echo_PIN    2 	// Ultrasonic Echo pin connect to D2
#define Trig_PIN    3  	// Ultrasonic Trig pin connect to D3

#define SPEED      120   // normal creep-forward / emergency-backing speed
#define SPEED_SLOW  60   // gentle backing speed when the obstacle is just closing in

// 3-zone hysteresis: below distanceBack -> back away; above distanceAdvance
// -> (re)advance; in between -> hold in whichever state we already reached.
// distanceMax is only used to decide when the buzzer goes silent.
const int distanceBack = 8;       // too close: back away below this
const int distanceAdvance = 15;   // clearly clear: (re)advance above this
const int distanceMax = 100;      // beyond this: no obstacle in range, buzzer off

// Outside the BACKING zone, if distance drops by more than this between two
// readings, the obstacle is considered to be closing in (as opposed to
// normal +/-1cm HC-SR04 measurement noise), triggering a gentle back-off.
const int approachMargin = 2;

enum RobotState { ADVANCING, STOPPED, BACKING };
RobotState state = ADVANCING;

bool easingBack = false; // gentle back-off in progress (obstacle closing in, still outside the 8cm zone)
int previousDist = -1;   // last reading, used to detect an approaching obstacle; -1 = no reading yet

// Updates `state` from the measured distance, using hysteresis so STOPPED
// only resumes ADVANCING once distance clearly passes distanceAdvance —
// not the instant it crosses distanceBack — which is what prevents the
// forward/backward oscillation right at the limit.
void updateState(int dist) {
  if (dist < distanceBack) {
    state = BACKING;
  } else if (dist > distanceAdvance) {
    state = ADVANCING;
  } else {
    // between the two thresholds: BACKING settles into STOPPED, everything
    // else (including ADVANCING that just reached the zone) holds as STOPPED
    state = STOPPED;
  }
}

// Detects whether the obstacle is closing in since the last reading, outside
// the emergency BACKING zone (which already backs off at full speed).
void updateEasingBack(int dist) {
  if (state == BACKING) {
    easingBack = false; // emergency backing already covers this
  } else {
    easingBack = (previousDist != -1) && (dist < previousDist - approachMargin);
  }
  previousDist = dist;
}

// Proximity beeper: beep rate is inversely proportional to distance, i.e. the
// closer the object, the faster the beeps (like a parking-sensor). The
// buzzer is active (fixed pitch), so only the rhythm can be varied.
const unsigned int beepPeriodFar = 600;   // ms between beeps at distanceMax (slowest)
const unsigned int beepPeriodNear = 60;   // ms between beeps at 0cm (fastest)
const unsigned int beepOnTime = 30;       // ms the buzzer stays on for each beep

bool buzzerOn = false;
unsigned long lastBeepTime = 0;

bool active = false; // "don't touch me" behavior starts OFF, toggled by the IR remote's OK button

Servo head;

// Checks for an IR remote press and toggles `active` on the OK button.
// Repeat frames (sent continuously while the button is held down) are
// ignored so that a single press toggles once, regardless of how long the
// button stays pressed.
void updateRemoteToggle() {
  if (IrReceiver.decode()) {
    bool isRepeat = IrReceiver.decodedIRData.flags & IRDATA_FLAGS_IS_REPEAT;
    if (!isRepeat && IrReceiver.decodedIRData.command == IR_STOP) {
      active = !active;
      if (!active) {
        stop_Stop();
        silenceBuzzer();
      }
    }
    IrReceiver.resume();
  }
}

// Maps distance (0..distanceMax) to a beep period (beepPeriodNear..beepPeriodFar),
// closer objects producing shorter periods (faster beeps).
unsigned int beepPeriodForDistance(int dist) {
  int clamped = constrain(dist, 0, distanceMax);
  return map(clamped, 0, distanceMax, beepPeriodNear, beepPeriodFar);
}

// Non-blocking beeper: call every loop while an object is in range.
void updateProximityBeep(int dist) {
  unsigned long now = millis();
  unsigned int period = beepPeriodForDistance(dist);

  if (buzzerOn) {
    if (now - lastBeepTime >= beepOnTime) {
      digitalWrite(BUZZ_PIN, HIGH); // active-low buzzer: HIGH = off
      buzzerOn = false;
    }
  } else {
    if (now - lastBeepTime >= period) {
      digitalWrite(BUZZ_PIN, LOW); // active-low buzzer: LOW = on
      buzzerOn = true;
      lastBeepTime = now;
    }
  }
}

void silenceBuzzer() {
  digitalWrite(BUZZ_PIN, HIGH);
  buzzerOn = false;
}

void go_Advance()  //motor rotate clockwise -->robot go ahead
{
  digitalWrite(IN4,HIGH);
  digitalWrite(IN3,LOW);
  digitalWrite(IN2,HIGH );
  digitalWrite(IN1,LOW);
  set_Motorspeed(SPEED,SPEED);
}
void go_Back(int speed = SPEED) //motor rotate counterclockwise -->robot go back
{
  digitalWrite(IN4,LOW);
  digitalWrite(IN3,HIGH);
  digitalWrite(IN2,LOW);
  digitalWrite(IN1,HIGH);
  set_Motorspeed(speed,speed);
}
void stop_Stop() //motor brake -->robot stop
{
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4,LOW);
  set_Motorspeed(0,0);
}

/*set motor speed */
void set_Motorspeed(int lspeed,int rspeed) //change motor speed
{
  analogWrite(ENB,lspeed);//lspeed:0-255
  analogWrite(ENA,rspeed);//rspeed:0-255
}

int watch(){
  long echo_distance;
  digitalWrite(Trig_PIN,LOW);
  delayMicroseconds(5);
  digitalWrite(Trig_PIN,HIGH);
  delayMicroseconds(15);
  digitalWrite(Trig_PIN,LOW);
  // 30ms timeout (~5m range) instead of pulseIn's 1s default: pulseIn returns
  // 0 when the echo never arrives (nothing in range), which would otherwise
  // be mistaken for "object at 0cm" and make the robot back away forever.
  echo_distance=pulseIn(Echo_PIN,HIGH,30000UL);
  if (echo_distance == 0) {
    return distanceMax; // no echo: treat as "nothing in range"
  }
  echo_distance=echo_distance*0.01657; //how far away is the object in cm

  return round(echo_distance);
}

void setup() {
  /******L298N******/
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);

  stop_Stop();//stop move
  /*init HC-SR04*/
  pinMode(Trig_PIN, OUTPUT);
  pinMode(Echo_PIN,INPUT);
  /*init buzzer*/
  pinMode(BUZZ_PIN, OUTPUT);
  digitalWrite(BUZZ_PIN, HIGH);

  digitalWrite(Trig_PIN,LOW);
  /*init servo*/
  head.attach(SERVO_PIN);
  head.write(90);
  delay(2000);
  Serial.begin(9600);
  Serial.print("lesson4_stable.ino version ");
  Serial.println(SKETCH_VERSION);

  /*init IR receiver*/
  IrReceiver.begin(IR_RECEIVE_PIN, DISABLE_LED_FEEDBACK);
}

void loop(){
  updateRemoteToggle();

  if (!active) {
    return; // behavior is off: ignore the sensor, motors and buzzer stay off
  }

  int dist = watch();
  Serial.println(dist);

  if (dist < distanceMax) {
    updateProximityBeep(dist); // faster beeps the closer the object is
  } else {
    silenceBuzzer(); // nothing in range: stay quiet
  }

  updateState(dist);
  updateEasingBack(dist);

  if (easingBack) {
    go_Back(SPEED_SLOW); // obstacle closing in, still outside the 8cm zone: ease back gently
  } else {
    switch (state) {
      case BACKING:   go_Back(SPEED); break; // emergency: full-speed back-off
      case STOPPED:   stop_Stop();    break;
      case ADVANCING: go_Advance();   break;
    }
  }
}
