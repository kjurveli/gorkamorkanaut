#include <Servo.h>

Servo headServo;

// ============ PIN DEFINITIONS ============
const int button1Pin = 2;
const int button2Pin = 3;
const int gorkPin    = 4;
const int morkPin    = 5;
const int servoPin   = 9;

// Bi-color LED pins (individual control for two LEDs)
const int led1RedPin   = 6;   // LED 1 - Red (Gork)
const int led1GreenPin = 7;   // LED 1 - Green (Mork)
const int led2RedPin   = 8;   // LED 2 - Red (Gork)
const int led2GreenPin = 10;  // LED 2 - Green (Mork)

// ============ SERVO LIMITS ============
const int servoMin   = 48;
const int servoMax   = 80;
const int servoCenter = 60;

int currentAngle = servoCenter;
bool lastButton1State = HIGH;
bool lastButton2State = HIGH;

void setup() {
  Serial.begin(9600);
  headServo.attach(servoPin);
  headServo.write(servoCenter);

  pinMode(button1Pin, INPUT_PULLUP);
  pinMode(button2Pin, INPUT_PULLUP);
  pinMode(gorkPin, INPUT_PULLUP);
  pinMode(morkPin, INPUT_PULLUP);

  // LED pins
  pinMode(led1RedPin, OUTPUT);
  pinMode(led1GreenPin, OUTPUT);
  pinMode(led2RedPin, OUTPUT);
  pinMode(led2GreenPin, OUTPUT);

  Serial.println("=== Test Started ===");
}

void loop() {
  bool button1 = digitalRead(button1Pin);
  bool button2 = digitalRead(button2Pin);
  bool isGork = digitalRead(gorkPin) == LOW;
  bool isMork = digitalRead(morkPin) == LOW;

  // === Bi-color LED control (individual) ===
  if (isGork) {
    // Gork mode → Red LEDs on, Green off
    digitalWrite(led1RedPin, HIGH);
    digitalWrite(led2RedPin, HIGH);
    digitalWrite(led1GreenPin, LOW);
    digitalWrite(led2GreenPin, LOW);
  } 
  else if (isMork) {
    // Mork mode → Green LEDs on, Red off
    digitalWrite(led1RedPin, LOW);
    digitalWrite(led2RedPin, LOW);
    digitalWrite(led1GreenPin, HIGH);
    digitalWrite(led2GreenPin, HIGH);
  }

  // === Button + Servo logic ===
  if (button1 == LOW && lastButton1State == HIGH) {
    if (currentAngle > servoMin) {
      currentAngle--;
      headServo.write(currentAngle);
      Serial.print("Button 1 - Angle: ");
      Serial.println(currentAngle);
    }
  }

  if (button2 == LOW && lastButton2State == HIGH) {
    if (currentAngle < servoMax) {
      currentAngle++;
      headServo.write(currentAngle);
      Serial.print("Button 2 - Angle: ");
      Serial.println(currentAngle);
    }
  }

  lastButton1State = button1;
  lastButton2State = button2;

  delay(20);
}
