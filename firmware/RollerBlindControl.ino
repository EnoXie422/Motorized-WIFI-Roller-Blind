/*
 * Motorized Wi-Fi Roller Blind — firmware v1.1
 *
 * Target board : WeMos D1 Mini (ESP8266)
 * Motor        : 28BYJ-48 5 V stepper
 * Driver       : ULN2003AN Darlington array
 * Cloud        : Blynk (V0 = close command, V1 = open command)
 *
 * Course       : BE204 Comprehensive Engineering Practice, MUST, Spring 2025
 * Authors      : Xie Wen-hao, Luo Zi-ye
 * License      : MIT
 *
 * Wiring (WeMos D1 Mini -> ULN2003 -> 28BYJ-48):
 *   D8 (GPIO15) -> IN1
 *   D7 (GPIO13) -> IN2
 *   D6 (GPIO12) -> IN3
 *   D5 (GPIO14) -> IN4
 *
 * Wi-Fi SSID, Wi-Fi password, Blynk template ID and Blynk auth token are
 * defined in secrets.h (see secrets.h.example). secrets.h is .gitignore-d.
 */

#define BLYNK_PRINT Serial

#include "secrets.h"

#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>

// ---- Pin mapping ----------------------------------------------------------
constexpr uint8_t IN1 = 15;  // D8
constexpr uint8_t IN2 = 13;  // D7
constexpr uint8_t IN3 = 12;  // D6
constexpr uint8_t IN4 = 14;  // D5

// ---- Motion parameters ----------------------------------------------------
// Approximate number of phase steps for a full open/close travel. Tune for
// your blind's diameter; ~3000 steps × 2 ms ≈ 24 s of motion.
constexpr uint16_t STEPS_FULL_TRAVEL = 3000;
constexpr uint8_t  STEP_DELAY_MS     = 2;     // per-phase dwell
constexpr uint16_t BLYNK_SERVICE_EVERY = 64;  // call Blynk.run() every N steps

// ---- 4-step single-phase (wave) drive sequence ---------------------------
// One phase energised at a time. Lower torque than half-step (8 states), but
// adequate for an unloaded roller blind shaft and easy to verify on a scope.
const uint8_t SEQ[4][4] = {
  // IN1 IN2 IN3 IN4
  {   1,  0,  0,  0 },
  {   0,  1,  0,  0 },
  {   0,  0,  1,  0 },
  {   0,  0,  0,  1 },
};

// ---- Shared state from Blynk callbacks -----------------------------------
volatile bool wantClose = false;  // V0
volatile bool wantOpen  = false;  // V1

BLYNK_WRITE(V0) { wantClose = param.asInt(); }
BLYNK_WRITE(V1) { wantOpen  = param.asInt(); }

// ---------------------------------------------------------------------------

static void writePhase(uint8_t phase) {
  digitalWrite(IN1, SEQ[phase][0]);
  digitalWrite(IN2, SEQ[phase][1]);
  digitalWrite(IN3, SEQ[phase][2]);
  digitalWrite(IN4, SEQ[phase][3]);
}

static void releaseCoils() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

// Run one full travel in the given direction. Returns early if the user
// clears the corresponding Blynk command mid-travel.
static void travel(bool opening) {
  Serial.println(opening ? F("[blind] opening...") : F("[blind] closing..."));
  uint8_t phase = 0;
  for (uint16_t s = 0; s < STEPS_FULL_TRAVEL; ++s) {
    writePhase(phase);
    delay(STEP_DELAY_MS);
    // advance phase: forward for "open", backward for "close"
    phase = opening ? (phase + 1) & 0x03 : (phase + 3) & 0x03;

    // service Blynk periodically and allow user interruption
    if ((s % BLYNK_SERVICE_EVERY) == 0) {
      Blynk.run();
      if (opening && !wantOpen)  break;
      if (!opening && !wantClose) break;
    }
  }
  releaseCoils();
  Serial.println(F("[blind] done."));
}

// ---------------------------------------------------------------------------

void setup() {
  Serial.begin(9600);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  releaseCoils();

  Blynk.begin(BLYNK_AUTH_TOKEN, WIFI_SSID, WIFI_PASS);
}

void loop() {
  Blynk.run();

  // Mutual exclusion: if the user pressed both, ignore both.
  if (wantOpen && wantClose) {
    wantOpen = wantClose = false;
    return;
  }

  if (wantOpen) {
    travel(/*opening=*/true);
    wantOpen = false;     // auto-clear so one press = one travel
  } else if (wantClose) {
    travel(/*opening=*/false);
    wantClose = false;
  }
}
