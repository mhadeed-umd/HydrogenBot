// Mecanum propulsion control for 4 DC motors.
// Coordinate convention for driveMecanum(x, y, rot):
//   x   : strafe right positive, left negative
//   y   : forward positive, backward negative
//   rot : clockwise positive, counterclockwise negative
// Input range for x/y/rot: -255..255
// Wheel order:
//   FL = front-left, FR = front-right, RL = rear-left, RR = rear-right
// Pin configuration (edit to match wiring).
const int FL_IN1 = 2;
const int FL_IN2 = 3;
const int FL_PWM = 5;

const int FR_IN1 = 4;
const int FR_IN2 = 7;
const int FR_PWM = 6;

const int RL_IN1 = 8;
const int RL_IN2 = 9;
const int RL_PWM = 10;

const int RR_IN1 = 13;
const int RR_IN2 = 12;
const int RR_PWM = 11;

// Set true for any wheel that spins opposite to expected direction.
const bool FL_INVERTED = false;
const bool FR_INVERTED = true;
const bool RL_INVERTED = false;
const bool RR_INVERTED = true;

const int DEADZONE = 10;

int clampTo255(int value) {
  if (value > 255) return 255;
  if (value < -255) return -255;
  return value;
}

int applyDeadzone(int value) {
  if (value >= -DEADZONE && value <= DEADZONE) return 0;
  return value;
}

void setMotorRaw(int in1Pin, int in2Pin, int pwmPin, int speedCmd, bool inverted) {
  int speed = applyDeadzone(clampTo255(speedCmd));

  if (inverted) speed = -speed;

  if (speed == 0) {
    digitalWrite(in1Pin, LOW);
    digitalWrite(in2Pin, LOW);
    analogWrite(pwmPin, 0);
    return;
  }

  bool forward = (speed > 0);
  int pwm = abs(speed);

  digitalWrite(in1Pin, forward ? HIGH : LOW);
  digitalWrite(in2Pin, forward ? LOW : HIGH);
  analogWrite(pwmPin, pwm);
}

void setFrontLeft(int speed) {
  setMotorRaw(FL_IN1, FL_IN2, FL_PWM, speed, FL_INVERTED);
}

void setFrontRight(int speed) {
  setMotorRaw(FR_IN1, FR_IN2, FR_PWM, speed, FR_INVERTED);
}

void setRearLeft(int speed) {
  setMotorRaw(RL_IN1, RL_IN2, RL_PWM, speed, RL_INVERTED);
}

void setRearRight(int speed) {
  setMotorRaw(RR_IN1, RR_IN2, RR_PWM, speed, RR_INVERTED);
}

void stopAllMotors() {
  setFrontLeft(0);
  setFrontRight(0);
  setRearLeft(0);
  setRearRight(0);
}

void driveMecanum(int x, int y, int rot) {
  int cx = clampTo255(x);
  int cy = clampTo255(y);
  int cr = clampTo255(rot);

  int fl = cy + cx + cr;
  int fr = cy - cx - cr;
  int rl = cy - cx + cr;
  int rr = cy + cx - cr;

  int maxMag = abs(fl);
  if (abs(fr) > maxMag) maxMag = abs(fr);
  if (abs(rl) > maxMag) maxMag = abs(rl);
  if (abs(rr) > maxMag) maxMag = abs(rr);

  if (maxMag > 255) {
    fl = (fl * 255) / maxMag;
    fr = (fr * 255) / maxMag;
    rl = (rl * 255) / maxMag;
    rr = (rr * 255) / maxMag;
  }

  setFrontLeft(fl);
  setFrontRight(fr);
  setRearLeft(rl);
  setRearRight(rr);
}

void initMotorPins() {
  pinMode(FL_IN1, OUTPUT);
  pinMode(FL_IN2, OUTPUT);
  pinMode(FL_PWM, OUTPUT);

  pinMode(FR_IN1, OUTPUT);
  pinMode(FR_IN2, OUTPUT);
  pinMode(FR_PWM, OUTPUT);

  pinMode(RL_IN1, OUTPUT);
  pinMode(RL_IN2, OUTPUT);
  pinMode(RL_PWM, OUTPUT);

  pinMode(RR_IN1, OUTPUT);
  pinMode(RR_IN2, OUTPUT);
  pinMode(RR_PWM, OUTPUT);
}

void setup() {
  initMotorPins();
  stopAllMotors();
}

void loop() {
  // Command-driven module: callers own updates after setup().
  delay(20);

  driveMecanum(0, 180, 0);
  delay(1000);
  stopAllMotors();
  delay(200);

  driveMecanum(0, -180, 0);
  delay(200);
  stopAllMotors();
  delay(200);
  
  driveMecanum(0, 0, 180);
  delay(200);
  stopAllMotors();
}
