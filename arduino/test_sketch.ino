#include <Servo.h>

Servo headServo;

// ============ PIN DEFINITIONS ============
const int button1Pin = 2;   // Push button 1
const int button2Pin = 3;   // Push button 2
const int gorkPin    = 4;   // Mode switch - Gork
const int morkPin    = 5;   // Mode switch - Mork
const int servoPin   = 9;   // Servo signal

// ============ SERVO LIMITS ============
const int servoMin   = 85;
const int servoMax   = 105;
const int servoCenter = 95;

// ============ VARIABLES ============
int currentAngle = servoCenter;

void setup() {
  Serial.begin(9600);
  headServo.attach(servoPin);
  headServo.write(servoCenter);

  pinMode(button1Pin, INPUT_PULLUP);
  pinMode(button2Pin, INPUT_PULLUP);
  pinMode(gorkPin, INPUT_PULLUP);
  pinMode(morkPin, INPUT_PULLUP);

  Serial.println("=== Slow Servo Test Started ===");
  Serial.println("Press buttons to move servo slowly.");
}

void loop() {
  // Read buttons
  bool button1 = digitalRead(button1Pin);
  bool button2 = digitalRead(button2Pin);

  // Read mode switch
  bool isGork = digitalRead(gorkPin) == LOW;
  bool isMork = digitalRead(morkPin) == LOW;

  if (isGork) Serial.println("Mode: GORK");
  if (isMork) Serial.println("Mode: MORK");

  // Button 1 → Move slowly toward servoMin
  if (button1 == LOW) {
    if (currentAngle > servoMin) {
      currentAngle--;
      headServo.write(currentAngle);
      delay(80);
    }
  }

  // Button 2 → Move slowly toward servoMax
  if (button2 == LOW) {
    if (currentAngle < servoMax) {
      currentAngle++;
      headServo.write(currentAngle);
      delay(80);
    }
  }

  delay(20);
}
