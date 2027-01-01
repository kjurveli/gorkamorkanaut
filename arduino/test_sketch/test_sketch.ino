#include <Servo.h>

Servo headServo;

// ============ PIN DEFINITIONS ============
const int button1Pin = 2;   // Slow sweep + slow LED flash
const int button2Pin = 3;   // Fast sweep + fast LED flash
const int gorkPin    = 4;   // Gork mode
const int morkPin    = 5;   // Mork mode
const int servoPin   = 9;

// Bi-color LED pins
const int led1RedPin   = 6;
const int led1GreenPin = 7;
const int led2RedPin   = 8;
const int led2GreenPin = 10;

// ============ SERVO LIMITS ============
const int servoMin   = 48;
const int servoMax   = 80;
const int servoCenter = 60;

// ============ TIMING ============
unsigned long lastServoMove = 0;
unsigned long lastLedToggle = 0;

int currentAngle = servoCenter;
int servoDirection = 1;
int servoSpeed = 0;           // 0 = stopped, 1 = slow, 2 = fast

bool ledState = false;
int ledSpeed = 0;             // 0 = off, 1 = slow, 2 = fast

void setup() {
  Serial.begin(9600);

  headServo.attach(servoPin);
  headServo.write(servoCenter);

  pinMode(button1Pin, INPUT_PULLUP);
  pinMode(button2Pin, INPUT_PULLUP);
  pinMode(gorkPin, INPUT_PULLUP);
  pinMode(morkPin, INPUT_PULLUP);

  pinMode(led1RedPin, OUTPUT);
  pinMode(led1GreenPin, OUTPUT);
  pinMode(led2RedPin, OUTPUT);
  pinMode(led2GreenPin, OUTPUT);

  Serial.println("=== System Ready ===");
}

void loop() {
  bool button1 = digitalRead(button1Pin);
  bool button2 = digitalRead(button2Pin);
  bool isGork = digitalRead(gorkPin) == LOW;
  bool isMork = digitalRead(morkPin) == LOW;

  // === Mode-based LED baseline ===
  if (isGork) {
    digitalWrite(led1RedPin, HIGH);
    digitalWrite(led2RedPin, HIGH);
    digitalWrite(led1GreenPin, LOW);
    digitalWrite(led2GreenPin, LOW);
  } 
  else if (isMork) {
    digitalWrite(led1RedPin, LOW);
    digitalWrite(led2RedPin, LOW);
    digitalWrite(led1GreenPin, HIGH);
    digitalWrite(led2GreenPin, HIGH);
  }

  // === Button Effects ===
  if (button1 == LOW) {
    servoSpeed = 1;     // Slow menacing
    ledSpeed = 1;       // Slow flash
  } else if (button2 == LOW) {
    servoSpeed = 2;     // Fast frantic
    ledSpeed = 2;       // Fast flash
  } else {
    servoSpeed = 0;
    ledSpeed = 0;
  }

  // === Servo Sweep ===
  if (servoSpeed > 0 && millis() - lastServoMove > (servoSpeed == 1 ? 80 : 20)) {
    currentAngle += servoDirection;

    if (currentAngle >= servoMax) {
      currentAngle = servoMax;
      servoDirection = -1;
    }
    if (currentAngle <= servoMin) {
      currentAngle = servoMin;
      servoDirection = 1;
    }

    headServo.write(currentAngle);
    lastServoMove = millis();
  }

  // === LED Flashing ===
  if (ledSpeed > 0 && millis() - lastLedToggle > (ledSpeed == 1 ? 400 : 80)) {
    ledState = !ledState;

    if (isGork) {
      digitalWrite(led1RedPin, ledState);
      digitalWrite(led2RedPin, ledState);
    } else if (isMork) {
      digitalWrite(led1GreenPin, ledState);
      digitalWrite(led2GreenPin, ledState);
    }

    lastLedToggle = millis();
  }

  delay(10);
}
