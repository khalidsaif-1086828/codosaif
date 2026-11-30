#include <Servo.h>

Servo motor;

// ========== PIN CONFIGURATION ==========
const int servoPin = 9;
const int potPin = A0;

const int fsrPins[3] = {A1, A2, A3};

const int trigPin = 5;
const int echoPin = 6;

const int openButtonPin = 2;
const int closeButtonPin = 3;

// ========== SERVO SETTINGS ==========
const int stopPulse = 1500;
const int forwardPulse = 1600;
const int reversePulse = 1350;

// ========== POSITION SETTINGS ==========
const int openPosition = 309;
const float countsPerDegree = 1023.0 / 270.0;
const float movementDegrees = 65.0;
const int closeDirection = 1;

const int closedPosition =
  openPosition +
  closeDirection *
  (int)(movementDegrees * countsPerDegree);

const int tolerance = 8;
const int minValidReading = 0;
const int maxValidReading = 970;

// ========== MOVEMENT SAFETY ==========
const unsigned long maxMoveTime = 3500;

// ========== FSR SETTINGS ==========
const int fsrThresholds[3] = {25, 25, 25};
const int requiredForceReadings = 2;

int forceCount[3] = {0, 0, 0};

// ========== ULTRASONIC SETTINGS ==========
const float minDetectCm = 3.0;
const float maxDetectCm = 10.0;

const unsigned long ultrasonicInterval = 100;
const unsigned long echoTimeoutUs = 30000UL;

const int requiredDetections = 3;

// ========== BUTTON SETTINGS ==========
const unsigned long debounceMs = 40;
const unsigned long longPressMs = 2000;

struct Button {
  int pin;
  bool stableState;
  bool lastRawState;
  unsigned long lastChange;
  unsigned long pressStart;
  bool longHandled;
};

Button openButton = {
  openButtonPin, HIGH, HIGH, 0, 0, false
};

Button closeButton = {
  closeButtonPin, HIGH, HIGH, 0, 0, false
};

// ========== SYSTEM STATE ==========
int targetPosition = openPosition;

bool moving = false;
bool closing = false;
bool automaticMode = false;
bool faultLatched = false;

unsigned long moveStart = 0;
unsigned long lastUltrasonicRead = 0;

int detectionCount = 0;
float lastDistanceCm = -1.0;

// ========== SENSOR FUNCTIONS ==========
int readPosition() {
  long total = 0;

  for (int i = 0; i < 5; i++) {
    total += analogRead(potPin);
    delay(2);
  }

  return total / 5;
}

int readFSR(int index) {
  long total = 0;

  for (int i = 0; i < 5; i++) {
    total += analogRead(fsrPins[index]);
  }

  return total / 5;
}

void printFSRs() {
  for (int i = 0; i < 3; i++) {
    Serial.print("FSR ");
    Serial.print(i + 1);
    Serial.print(": ");
    Serial.println(readFSR(i));
  }
}

void resetForceCounters() {
  for (int i = 0; i < 3; i++) {
    forceCount[i] = 0;
  }
}

float readDistanceCm() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  unsigned long duration =
    pulseIn(echoPin, HIGH, echoTimeoutUs);

  if (duration == 0) return -1.0;

  return duration * 0.0343 / 2.0;
}

// ========== MOTOR FUNCTIONS ==========
void stopMotor() {
  motor.writeMicroseconds(stopPulse);

  moving = false;
  closing = false;

  resetForceCounters();
}

void stopWithFault(const char* message) {
  stopMotor();

  automaticMode = false;
  detectionCount = 0;

  Serial.println(message);
}

bool anyFSRContact() {
  for (int i = 0; i < 3; i++) {
    if (readFSR(i) >= fsrThresholds[i]) {
      return true;
    }
  }

  return false;
}

void startMove(int target) {
  if (faultLatched) {
    Serial.println("FAULT: Reset required");
    return;
  }

  int position = readPosition();

  if (position < minValidReading ||
      position > maxValidReading) {
    stopWithFault("ERROR: Invalid position");
    return;
  }

  // Prevent closing if a sensor already detects contact
  if (target == closedPosition && anyFSRContact()) {
    stopMotor();
    Serial.println("FSR contact already detected");
    return;
  }

  targetPosition = target;
  closing = (target == closedPosition);

  resetForceCounters();

  if (abs(targetPosition - position) <= tolerance) {
    stopMotor();
    Serial.println("Already at target");
    return;
  }

  moveStart = millis();
  moving = true;
}

void commandOpen() {
  automaticMode = false;
  detectionCount = 0;

  stopMotor();
  startMove(openPosition);

  Serial.println("Opening...");
}

void commandClose() {
  automaticMode = false;
  detectionCount = 0;

  stopMotor();
  startMove(closedPosition);

  Serial.println("Closing...");
}

void enableAutomatic() {
  if (faultLatched) {
    Serial.println("FAULT: Reset required");
    return;
  }

  stopMotor();

  automaticMode = true;
  detectionCount = 0;

  Serial.println("AUTO MODE ENABLED");
  Serial.println("Waiting for object...");
}

// ========== BUTTON FUNCTIONS ==========
void updateButton(Button &button,
                  bool isOpenButton) {

  bool rawState = digitalRead(button.pin);

  if (rawState != button.lastRawState) {
    button.lastChange = millis();
    button.lastRawState = rawState;
  }

  if (millis() - button.lastChange < debounceMs) {
    return;
  }

  if (rawState != button.stableState) {
    button.stableState = rawState;

    if (rawState == LOW) {
      button.pressStart = millis();
      button.longHandled = false;
    } else {
      if (!button.longHandled) {
        if (isOpenButton) {
          commandOpen();
        } else {
          commandClose();
        }
      }
    }
  }

  if (isOpenButton &&
      button.stableState == LOW &&
      !button.longHandled &&
      millis() - button.pressStart >= longPressMs) {

    button.longHandled = true;
    enableAutomatic();
  }
}

void handleButtons() {
  updateButton(openButton, true);
  updateButton(closeButton, false);
}

// ========== ULTRASONIC DETECTION ==========
void handleUltrasonic() {
  if (millis() - lastUltrasonicRead <
      ultrasonicInterval) {
    return;
  }

  lastUltrasonicRead = millis();

  // Do not block motor control with echo measurement
  if (moving) return;

  lastDistanceCm = readDistanceCm();

  if (!automaticMode || faultLatched) return;

  bool detected =
    lastDistanceCm >= minDetectCm &&
    lastDistanceCm <= maxDetectCm;

  if (detected) {
    detectionCount++;

    if (detectionCount >= requiredDetections) {
      Serial.print("Object detected: ");
      Serial.print(lastDistanceCm, 1);
      Serial.println(" cm");

      automaticMode = false;
      detectionCount = 0;

      startMove(closedPosition);
      Serial.println("Automatic closing...");
    }
  } else {
    detectionCount = 0;
  }
}

// ========== MOTOR CONTROL ==========
void handleMotor() {
  if (!moving) return;

  int position = readPosition();

  if (position < minValidReading ||
      position > maxValidReading) {
    stopWithFault("ERROR: Invalid position");
    return;
  }

  // Timeout always active, even if FSRs detect nothing
  if (millis() - moveStart > maxMoveTime) {
    stopWithFault("ERROR: Movement timeout");
    return;
  }

  // Monitor all three FSRs during closing
  if (closing) {
    for (int i = 0; i < 3; i++) {
      int fsr = readFSR(i);

      if (fsr >= fsrThresholds[i]) {
        forceCount[i]++;
      } else {
        forceCount[i] = 0;
      }

      if (forceCount[i] >= requiredForceReadings) {
        stopMotor();

        Serial.print("CONTACT DETECTED | FSR ");
        Serial.print(i + 1);
        Serial.print(" | ADC: ");
        Serial.println(fsr);

        Serial.println("Motor stopped by FSR");
        return;
      }
    }
  }

  int error = targetPosition - position;

  if (abs(error) <= tolerance) {
    stopMotor();
    Serial.println("Position target reached");
    return;
  }

  // Original motor-direction mapping
  if (error > 0) {
    motor.writeMicroseconds(reversePulse);
  } else {
    motor.writeMicroseconds(forwardPulse);
  }
}

// ========== SERIAL COMMANDS ==========
void handleSerial() {
  if (!Serial.available()) return;

  char cmd = Serial.read();

  switch (cmd) {

    case 'A':
    case 'a':
      enableAutomatic();
      break;

    case 'C':
    case 'c':
      commandClose();
      break;

    case 'O':
    case 'o':
      commandOpen();
      break;

    case 'S':
    case 's':
      stopMotor();
      automaticMode = false;
      detectionCount = 0;
      Serial.println("STOPPED");
      break;

    case 'P':
    case 'p':
      Serial.print("Position ADC: ");
      Serial.println(readPosition());
      break;

    case 'F':
    case 'f':
      printFSRs();
      break;

    case 'D':
    case 'd':
      Serial.print("Distance: ");

      if (lastDistanceCm < 0) {
        Serial.println("No valid echo");
      } else {
        Serial.print(lastDistanceCm, 1);
        Serial.println(" cm");
      }
      break;

    case 'R':
    case 'r':
      if (moving) {
        Serial.println("Stop motor before reset");
      } else {
        faultLatched = false;
        automaticMode = false;
        Serial.println("Fault reset");
      }
      break;
  }
}

// ========== SETUP ==========
void setup() {
  Serial.begin(9600);

  pinMode(openButtonPin, INPUT_PULLUP);
  pinMode(closeButtonPin, INPUT_PULLUP);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  digitalWrite(trigPin, LOW);

  motor.attach(servoPin);
  stopMotor();

  Serial.println("3-FSR GRIPPER READY");

  Serial.print("Open ADC: ");
  Serial.println(openPosition);

  Serial.print("Closed ADC: ");
  Serial.println(closedPosition);

  Serial.println("FSR thresholds: 25, 25, 25");

  Serial.println("-----------------------");
  Serial.println("OPEN short = Open");
  Serial.println("OPEN long  = Auto mode");
  Serial.println("CLOSE short = Close");
  Serial.println("Serial: A C O S P F D R");
  Serial.println("-----------------------");
}

// ========== MAIN LOOP ==========
void loop() {
  handleButtons();
  handleSerial();
  handleMotor();
  handleUltrasonic();
}
