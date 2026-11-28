
#include <Servo.h>

Servo motor;

// Pin configuration
const int servoPin = 9;
const int potPin = A0;

// Servo settings
const int stopPulse = 1500;
const int forwardPulse = 1600;
const int reversePulse = 1350;

// Potentiometer calibration
const int openPosition = 309;

// Assuming potentiometer travel is 270 degrees
const float countsPerDegree = 1023.0 / 270.0;

// Required movement
const float movementDegrees = 60.0;

// Set to -1 if closing decreases the reading
const int closeDirection = 1;

const int closedPosition =
  openPosition +
  closeDirection * (int)(movementDegrees * countsPerDegree);

// Position tolerance
const int tolerance = 8;

// Safety limits
const unsigned long maxMoveTime = 2500;
const int minValidReading = 00;
const int maxValidReading = 970;

int targetPosition = openPosition;
bool moving = false;
unsigned long moveStart = 0;

int readPosition() {
  long total = 0;

  for (int i = 0; i < 5; i++) {
    total += analogRead(potPin);
    delay(2);
  }

  return total / 5;
}

void stopMotor() {
  motor.writeMicroseconds(stopPulse);
  moving = false;
}

void startMove(int target) {
  targetPosition = target;
  moveStart = millis();
  moving = true;
}

void setup() {
  Serial.begin(9600);

  motor.attach(servoPin);
  stopMotor();

  Serial.println("GRIPPER POSITION CONTROL");
  Serial.print("Open ADC: ");
  Serial.println(openPosition);

  Serial.print("Closed ADC: ");
  Serial.println(closedPosition);

  Serial.println("C = Close");
  Serial.println("O = Open");
  Serial.println("S = Stop");
  Serial.println("P = Print position");
}

void loop() {

  // Serial commands
  if (Serial.available()) {

    char cmd = Serial.read();

    if (cmd == 'C' || cmd == 'c') {
      startMove(closedPosition);
      Serial.println("Closing...");
    }

    else if (cmd == 'O' || cmd == 'o') {
      startMove(openPosition);
      Serial.println("Opening...");
    }

    else if (cmd == 'S' || cmd == 's') {
      stopMotor();
      Serial.println("Stopped");
    }

    else if (cmd == 'P' || cmd == 'p') {
      Serial.print("Current ADC: ");
      Serial.println(readPosition());
    }
  }

  if (!moving) return;

  int position = readPosition();
  int error = targetPosition - position;

  // Sensor safety check
  if (position < minValidReading ||
      position > maxValidReading) {
    stopMotor();
    Serial.println("ERROR: Invalid sensor reading");
    return;
  }

  // Movement timeout
  if (millis() - moveStart > maxMoveTime) {
    stopMotor();
    Serial.println("ERROR: Movement timeout");
    return;
  }

  // Target reached
  if (abs(error) <= tolerance) {
    stopMotor();
    Serial.println("Target reached");
    return;
  }

  // Move toward target
  if (error > 0) {
    motor.writeMicroseconds(reversePulse);
  } 
  else {
    motor.writeMicroseconds(forwardPulse);
  }
}
