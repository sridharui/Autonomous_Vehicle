#include <Servo.h>

// =========================
// Pin configuration
// =========================
// Motor driver (dual H-bridge, left and right side)
const int ENA = 5;   // PWM left motors
const int IN1 = 2;
const int IN2 = 3;
const int ENB = 6;   // PWM right motors
const int IN3 = 4;
const int IN4 = 7;

// Sensors and actuators
const int SERVO_PIN = 9;
const int BUZZER_PIN = 10;
const int TRIG_PIN = 12;
const int ECHO_PIN = 11;

// 4 IR sensors
const int IR_LEFT_OUTER  = A0;
const int IR_LEFT_INNER  = A1;
const int IR_RIGHT_INNER = A2;
const int IR_RIGHT_OUTER = A3;

// =========================
// Behavior tuning
// =========================
const bool IR_ACTIVE_LOW = true;     // most line-tracker modules are LOW on detection
const int BASE_SPEED = 160;
const int TURN_SPEED = 150;
const int SEARCH_SPEED = 120;
const int REVERSE_SPEED = 140;
const int OBSTACLE_STOP_CM = 22;
const int OBSTACLE_CLEAR_CM = 28;
const unsigned long SERVO_SETTLE_MS = 260;
const unsigned long REVERSE_MS = 350;
const unsigned long TURN_MS = 420;
const unsigned long BEEP_MS = 90;

Servo scanner;

// =========================
// Helper functions
// =========================
int normalizeIrReading(int pin) {
  int raw = digitalRead(pin);
  if (IR_ACTIVE_LOW) {
    return raw == LOW ? 1 : 0;
  }
  return raw == HIGH ? 1 : 0;
}

void setMotorRaw(int leftSpeed, int rightSpeed) {
  // Left side
  if (leftSpeed >= 0) {
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
  } else {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);
    leftSpeed = -leftSpeed;
  }

  // Right side
  if (rightSpeed >= 0) {
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);
  } else {
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, HIGH);
    rightSpeed = -rightSpeed;
  }

  analogWrite(ENA, constrain(leftSpeed, 0, 255));
  analogWrite(ENB, constrain(rightSpeed, 0, 255));
}

void stopMotors() {
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

void moveForward(int speedValue) {
  setMotorRaw(speedValue, speedValue);
}

void moveBackward(int speedValue) {
  setMotorRaw(-speedValue, -speedValue);
}

void turnLeft(int speedValue) {
  setMotorRaw(-speedValue, speedValue);
}

void turnRight(int speedValue) {
  setMotorRaw(speedValue, -speedValue);
}

void beep(unsigned int durationMs) {
  tone(BUZZER_PIN, 2200, durationMs);
  delay(durationMs + 15);
  noTone(BUZZER_PIN);
}

long readDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration = pulseIn(ECHO_PIN, HIGH, 30000UL);
  if (duration == 0) {
    return 0;
  }

  return (long)(duration * 0.0343 / 2.0);
}

long scanAtAngle(int angleDeg) {
  scanner.write(angleDeg);
  delay(SERVO_SETTLE_MS);
  long d = readDistanceCm();
  return d;
}

long scanLeft() {
  return scanAtAngle(150);
}

long scanCenter() {
  return scanAtAngle(90);
}

long scanRight() {
  return scanAtAngle(30);
}

int readLineError() {
  // Weighted position: left is negative, right is positive.
  const int weights[4] = {-3, -1, 1, 3};
  const int pins[4] = {IR_LEFT_OUTER, IR_LEFT_INNER, IR_RIGHT_INNER, IR_RIGHT_OUTER};

  int total = 0;
  int count = 0;

  for (int i = 0; i < 4; i++) {
    int v = normalizeIrReading(pins[i]);
    if (v == 1) {
      total += weights[i];
      count++;
    }
  }

  if (count == 0) {
    return 999; // no line detected
  }

  return total / count;
}

void followLine() {
  int error = readLineError();

  if (error == 999) {
    // No line seen: cruise slowly until the line is found again.
    moveForward(SEARCH_SPEED);
    return;
  }

  if (error <= -2) {
    turnLeft(TURN_SPEED);
  } else if (error >= 2) {
    turnRight(TURN_SPEED);
  } else {
    moveForward(BASE_SPEED);
  }
}

void avoidObstacle() {
  stopMotors();
  beep(BEEP_MS);

  // Back up a little to create space before scanning.
  moveBackward(REVERSE_SPEED);
  delay(REVERSE_MS);
  stopMotors();
  delay(80);

  long leftDist = scanLeft();
  long centerDist = scanCenter();
  long rightDist = scanRight();

  Serial.print(F("Scan L/C/R = "));
  Serial.print(leftDist);
  Serial.print(F(" / "));
  Serial.print(centerDist);
  Serial.print(F(" / "));
  Serial.println(rightDist);

  scanner.write(90);
  delay(120);

  if (leftDist == 0 && rightDist == 0) {
    // Sensor may not have seen anything; do a gentle turn to keep moving.
    turnLeft(TURN_SPEED);
    delay(TURN_MS);
    stopMotors();
    return;
  }

  if (leftDist > rightDist) {
    turnLeft(TURN_SPEED);
    delay(TURN_MS);
  } else {
    turnRight(TURN_SPEED);
    delay(TURN_MS);
  }

  stopMotors();
}

void setup() {
  Serial.begin(115200);

  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  pinMode(IR_LEFT_OUTER, INPUT_PULLUP);
  pinMode(IR_LEFT_INNER, INPUT_PULLUP);
  pinMode(IR_RIGHT_INNER, INPUT_PULLUP);
  pinMode(IR_RIGHT_OUTER, INPUT_PULLUP);

  scanner.attach(SERVO_PIN);
  scanner.write(90);

  stopMotors();
  delay(1000);
  beep(120);
  scanner.write(90);

  Serial.println(F("Auto Vehicle ready"));
  Serial.println(F("Mode: obstacle avoidance + 4-sensor line following"));
}

void loop() {
  long centerDistance = scanCenter();
  Serial.print(F("Distance cm: "));
  Serial.println(centerDistance);

  if (centerDistance > 0 && centerDistance <= OBSTACLE_STOP_CM) {
    avoidObstacle();
    return;
  }

  // If obstacle is close but not yet critical, slow down.
  if (centerDistance > 0 && centerDistance <= OBSTACLE_CLEAR_CM) {
    moveForward(SEARCH_SPEED);
    delay(50);
    followLine();
    return;
  }

  followLine();
  delay(30);
}
