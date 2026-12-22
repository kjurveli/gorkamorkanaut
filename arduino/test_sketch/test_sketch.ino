#include <SoftwareSerial.h>
#include <DFRobotDFPlayerMini.h>
#include <Servo.h>

Servo headServo;
SoftwareSerial mySoftwareSerial(12, 11); // DFPlayer TX -> D12, DFPlayer RX -> D11
DFRobotDFPlayerMini myDFPlayer;

// ============ PIN DEFINITIONS ============
const int button1Pin = 2;   // Next track
const int button2Pin = 3;   // Previous track
const int gorkPin    = 4;   // Playlist active
const int morkPin    = 5;   // Playlist paused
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

// ============ PLAYLIST SETTINGS ============
const int totalTracks = 5;
int currentTrack = 1;
bool isPlaying = false;
bool playlistActive = false;
bool dfplayerAvailable = false;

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

  // DFPlayer setup - NON-BLOCKING
  Serial.print("Initializing DFPlayer... ");
  if (!myDFPlayer.begin(mySoftwareSerial, true, true)) {
    Serial.println("FAILED (continuing without sound)");
    dfplayerAvailable = false;
  } else {
    myDFPlayer.volume(22);
    dfplayerAvailable = true;
    Serial.println("OK");
  }

  Serial.println("=== System Ready ===");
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
    playlistActive = true;
  } 
  else if (isMork) {
    digitalWrite(led1RedPin, LOW);
    digitalWrite(led2RedPin, LOW);
    digitalWrite(led1GreenPin, HIGH);
    digitalWrite(led2GreenPin, HIGH);
    playlistActive = false;
    if (isPlaying && dfplayerAvailable) {
      myDFPlayer.pause();
      isPlaying = false;
    }
  }

  // === Playlist Logic (only if DFPlayer is available) ===
  if (dfplayerAvailable && playlistActive && !isPlaying) {
    myDFPlayer.play(currentTrack);
    isPlaying = true;
    Serial.print("Playing track: ");
    Serial.println(currentTrack);
  }

  // === Button Controls (only if DFPlayer is available) ===
  if (dfplayerAvailable) {
    if (button1 == LOW && lastButton1State == HIGH) {
      currentTrack++;
      if (currentTrack > totalTracks) currentTrack = 1;
      myDFPlayer.play(currentTrack);
      isPlaying = true;
      Serial.print("Next -> Track: ");
      Serial.println(currentTrack);
    }

    if (button2 == LOW && lastButton2State == HIGH) {
      currentTrack--;
      if (currentTrack < 1) currentTrack = totalTracks;
      myDFPlayer.play(currentTrack);
      isPlaying = true;
      Serial.print("Previous -> Track: ");
      Serial.println(currentTrack);
    }
  }

  lastButton1State = button1;
  lastButton2State = button2;

  delay(30);
}
