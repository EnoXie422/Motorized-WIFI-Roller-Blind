/*
 * RollerBlindControl_v1.0_course_submission.ino
 *
 * Original sketch submitted on 8 May 2025 for BE204 Comprehensive Engineering
 * Practice. Preserved here for academic transparency. Credentials have been
 * redacted; do not use this version in production.
 *
 * Known issues (addressed in v1.1):
 *   1. WiFi + Blynk credentials were hard-coded (security risk).
 *   2. The 3000-step for-loop blocks Blynk.run() for ~24 s of travel and can
 *      cause the cloud connection to drop.
 *   3. Coils are not released after travel, so the motor keeps drawing
 *      current and heats up.
 *   4. "ROLLERTIME" is a step count, not a time -- misleading name.
 *   5. The drive sequence is single-phase / wave drive (one coil at a time,
 *      4 states), not half-step (which uses 8 alternating states).
 */

/* Comment this out to disable prints and save space */
#define BLYNK_PRINT Serial

/* Fill-in your Template ID (only if using Blynk.Cloud) */
#define BLYNK_TEMPLATE_ID   "xxxxxxxxxx your own Blynk template ID xxxxxxxxxx"
#define BLYNK_TEMPLATE_NAME "RollerBlindControl"
#define BLYNK_AUTH_TOKEN    "xxxxxxxxxx your own Blynk auth token xxxxxxxxxx"

#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>

char auth[] = BLYNK_AUTH_TOKEN;

// Your WiFi credentials.
char ssid[] = "xxxxxxxxxx your own WiFi SSID xxxxxxxxxx";
char pass[] = "xxxxxxxxxx your own WiFi password xxxxxxxxxx";

#define IN1a 15
#define IN2a 13
#define IN3a 12
#define IN4a 14

#define ROLLERTIME 3000

int delayTime = 2;

bool Down_Roller;
bool Up_Roller;

BLYNK_WRITE(V0) {
  Down_Roller = param.asInt();
}
BLYNK_WRITE(V1) {
  Up_Roller = param.asInt();
}

void setup() {
  Serial.begin(9600);
  pinMode(IN1a, OUTPUT);
  pinMode(IN2a, OUTPUT);
  pinMode(IN3a, OUTPUT);
  pinMode(IN4a, OUTPUT);

  Blynk.begin(auth, ssid, pass);
}

void loop() {
  Blynk.run();

  if (Down_Roller) {
    for (int steps = 0; steps < ROLLERTIME; steps++) {
      Serial.println("DOWN ROLLER BLIND");
      backwardMotor();
    }
  }
  if (Up_Roller) {
    for (int steps = 0; steps < ROLLERTIME; steps++) {
      Serial.println("UP ROLLER BLIND");
      forwardMotor();
    }
  }
}

void forwardMotor(void) {
  digitalWrite(IN4a, HIGH);
  digitalWrite(IN3a, LOW);
  digitalWrite(IN2a, LOW);
  digitalWrite(IN1a, LOW);
  delay(delayTime);
  digitalWrite(IN4a, LOW);
  digitalWrite(IN3a, HIGH);
  digitalWrite(IN2a, LOW);
  digitalWrite(IN1a, LOW);
  delay(delayTime);
  digitalWrite(IN4a, LOW);
  digitalWrite(IN3a, LOW);
  digitalWrite(IN2a, HIGH);
  digitalWrite(IN1a, LOW);
  delay(delayTime);
  digitalWrite(IN4a, LOW);
  digitalWrite(IN3a, LOW);
  digitalWrite(IN2a, LOW);
  digitalWrite(IN1a, HIGH);
  delay(delayTime);
}

void backwardMotor(void) {
  digitalWrite(IN4a, LOW);
  digitalWrite(IN3a, LOW);
  digitalWrite(IN2a, LOW);
  digitalWrite(IN1a, HIGH);
  delay(delayTime);
  digitalWrite(IN4a, LOW);
  digitalWrite(IN3a, LOW);
  digitalWrite(IN2a, HIGH);
  digitalWrite(IN1a, LOW);
  delay(delayTime);
  digitalWrite(IN4a, LOW);
  digitalWrite(IN3a, HIGH);
  digitalWrite(IN2a, LOW);
  digitalWrite(IN1a, LOW);
  delay(delayTime);
  digitalWrite(IN4a, HIGH);
  digitalWrite(IN3a, LOW);
  digitalWrite(IN2a, LOW);
  digitalWrite(IN1a, LOW);
  delay(delayTime);
}
