/*
 * Motor diagnostic sketch.
 *
 * Tests each motor independently (one side at a time, the other side
 * held at speed 0) to isolate a dead/weak wheel from wiring, motor,
 * or shield channel problems. Same pin mapping as lessons 4/5.
 *
 * Wiring reminder:
 *   Right motor: IN1=D7, IN2=D8, ENA=D5
 *   Left motor:  IN3=D9, IN4=D10, ENB=D6
 *
 * Procedure:
 *   1. Upload this sketch, open Serial Monitor at 9600 baud, lift the
 *      robot so both wheels spin freely off the ground.
 *   2. Watch the wheels during each phase printed to Serial. Note which
 *      wheel(s) actually turn during each phase.
 *   3. If a wheel stays still during its own phase (e.g. right wheel
 *      doesn't move during "RIGHT motor only"), that side's wiring/motor
 *      /shield channel is the suspect.
 *   4. Swap that side's 2-wire motor connector with the working side's
 *      connector on the shield (same IN/EN screw terminals or plug).
 *      - If the fault follows the motor (now the other wheel fails):
 *        the motor itself (or its gearbox) is likely bad.
 *      - If the fault stays on the same shield channel (still the same
 *        physical side of the board fails, now driving the other
 *        wheel): the shield channel or its IN/EN wiring is the problem.
 */

#define IN1  7    // Right motor direction
#define IN2  8    // Right motor direction
#define IN3  9    // Left motor direction
#define IN4  10   // Left motor direction
#define ENA  5    // Right motor speed (PWM)
#define ENB  6    // Left motor speed (PWM)

#define TEST_SPEED 200  // 0-255
#define PHASE_MS   3000
#define PAUSE_MS   1500

void right_Forward() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  analogWrite(ENA, TEST_SPEED);
}
void left_Forward() {
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  analogWrite(ENB, TEST_SPEED);
}
void all_Stop() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
}

void runPhase(const char *label, void (*action)()) {
  Serial.println(label);
  all_Stop();
  delay(PAUSE_MS);
  action();
  delay(PHASE_MS);
  all_Stop();
}

void setup() {
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);
  all_Stop();
  Serial.begin(9600);
  Serial.println("Motor diagnostic starting. Lift the robot off the ground.");
  delay(2000);
}

void loop() {
  runPhase("RIGHT motor only (right wheel should spin, left stays still)", right_Forward);
  runPhase("LEFT motor only (left wheel should spin, right stays still)", left_Forward);
  runPhase("BOTH motors together (both wheels should spin at the same speed)", []() {
    right_Forward();
    left_Forward();
  });
  Serial.println("--- cycle done, repeating ---");
  delay(2000);
}
