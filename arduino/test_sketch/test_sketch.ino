#include <Servo.h>

Servo headServo;

// ============ PIN DEFINITIONS ============
const int button1Pin = 2;   // Slow sweep
const int button2Pin = 3;   // Fast sweep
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

// ============ SERVO SWEEP ============
int currentAngle = servoCenter;
int servoDirection = 1;
unsigned long lastServoMove = 0;
int servoSpeed = 0;   // 0 = stopped, 1 = slow, 2 = fast

bool lastButton1State = HIGH;
bool lastButton2State = HIGH;

void setup() {
  Serial.begin(9600);
  mySoftwareSerial.begin(9600);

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

  Serial.println("=== System Ready (No DFPlayer) ===");
}

void loop() {
  bool button1 = digitalRead(button1Pin);
  bool button2 = digitalRead(button2Pin);
  bool isGork = digitalRead(gorkPin) == LOW;
  bool isMork = digitalRead(morkPin) == LOW;

  // === LED Control ===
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

  lastButton1State = button1;
  lastButton2State = button2;

  delay(20);
}
