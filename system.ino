#include <Servo.h>

Servo trackerServo;

// LDR pins
const int ldr1Pin = A0;
const int ldr2Pin = A1;

// Servo pin
const int servoPin = 9;

// Starting position
int servoPosition = 0;

// Difference required before servo moves
const int deadband = 30;

// Below this, treat as "no light" and stay static
const int darkThreshold = 100;

void setup() {
  Serial.begin(9600);

  pinMode(ldr1Pin, INPUT);
  pinMode(ldr2Pin, INPUT);

  trackerServo.attach(servoPin);
  trackerServo.write(servoPosition);

  Serial.println("Solar Tracker Stress Test");
}

void loop() {

  int ldr1 = analogRead(ldr1Pin);
  int ldr2 = analogRead(ldr2Pin);

  int difference = ldr1 - ldr2;

  Serial.print("LDR1: ");
  Serial.print(ldr1);
  Serial.print(" | LDR2: ");
  Serial.print(ldr2);
  Serial.print(" | Difference: ");
  Serial.println(difference);

  int newPosition = servoPosition;

  // No meaningful light on either sensor -> force static
  if (ldr1 < darkThreshold && ldr2 < darkThreshold) {
    Serial.println("-- No light detected: Servo static");
  }

  // LDR1 receives significantly more light
  else if (difference > deadband) {
    newPosition = min(servoPosition + 1, 180);
    Serial.println(">> Moving toward LDR1");
  }

  // LDR2 receives significantly more light
  else if (difference < -deadband) {
    newPosition = max(servoPosition - 1, 0);
    Serial.println("<< Moving toward LDR2");
  }

  // Both LDRs approximately equal
  else {
    Serial.println("-- Centered: Servo stopped");
  }

  // Only write to the servo when the position actually changes
  if (newPosition != servoPosition) {
    servoPosition = newPosition;
    trackerServo.write(servoPosition);
  }

  delay(50);
}
