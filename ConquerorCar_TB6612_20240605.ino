// Hand Following Robot - Single Ultrasonic Sensor
// ELEGOO Conqueror Tank - TB6612 Pins

// HC-SR04 Pins
#define TRIG_PIN 12
#define ECHO_PIN 13

// Motor A (Left) - TB6612
#define AIN1 7
#define AIN2 8
#define PWMA 5

// Motor B (Right) - TB6612
#define BIN1 4
#define BIN2 9
#define PWMB 6

// Standby pin - MUST be HIGH
#define STBY 3

// Distance thresholds (cm)
#define TOO_CLOSE 15
#define TOO_FAR   30
#define MOTOR_SPEED 200  // 0-255

long getDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  long duration = pulseIn(ECHO_PIN, HIGH, 30000);
  return duration * 0.034 / 2;
}

void moveForward() {
  digitalWrite(AIN1, HIGH); digitalWrite(AIN2, LOW);
  digitalWrite(BIN1, HIGH); digitalWrite(BIN2, LOW);
  analogWrite(PWMA, MOTOR_SPEED);
  analogWrite(PWMB, MOTOR_SPEED);
}

void moveBackward() {
  digitalWrite(AIN1, LOW); digitalWrite(AIN2, HIGH);
  digitalWrite(BIN1, LOW); digitalWrite(BIN2, HIGH);
  analogWrite(PWMA, MOTOR_SPEED);
  analogWrite(PWMB, MOTOR_SPEED);
}

void stopMotors() {
  analogWrite(PWMA, 0);
  analogWrite(PWMB, 0);
}

void setup() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(AIN1, OUTPUT); pinMode(AIN2, OUTPUT); pinMode(PWMA, OUTPUT);
  pinMode(BIN1, OUTPUT); pinMode(BIN2, OUTPUT); pinMode(PWMB, OUTPUT);
  pinMode(STBY, OUTPUT);

  digitalWrite(STBY, HIGH);  // Enable motor driver
  Serial.begin(9600);
}

void loop() {
  long distance = getDistance();
  Serial.print("Distance: "); Serial.println(distance);

  if (distance == 0 || distance > 200) {
    stopMotors();
  } else if (distance < TOO_CLOSE) {
    moveBackward();
  } else if (distance > TOO_FAR) {
    moveForward();
  } else {
    stopMotors();
  }

  delay(50);
}
