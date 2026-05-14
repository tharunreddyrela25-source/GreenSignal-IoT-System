/*
 * ============================================================
 * GreenSignal — Air Pollution Based Traffic Signal Management
 * ============================================================
 * Platform  : ESP8266 (NodeMCU)
 * Sensors   : MQ135 Gas Sensor (x3) — Air Quality Monitoring
 * Actuators : LED Traffic Signals (4 intersections)
 * Author    : Tharun Reddy
 * College   : CMR Engineering College, Hyderabad
 * Year      : 2024-2025
 * 
 * DESCRIPTION:
 * This system monitors air pollution levels at 3 road intersections
 * using MQ135 gas sensors. Based on real-time PPM readings, the 
 * traffic signal timing is dynamically adjusted — roads with higher 
 * pollution levels are held on RED longer, while the cleanest road 
 * gets GREEN signal priority, reducing vehicle idling and emissions.
 *
 * PIN CONFIGURATION:
 * -------------------------------------------------
 * INPUT  (Sensor / IR)    OUTPUT (Traffic LEDs)
 * -------------------------------------------------
 * D0 (GPIO16) — GS1 IN   D3 (GPIO0)  — GS1 GREEN
 * D1 (GPIO5)  — GS2 IN   D4 (GPIO2)  — GS1 RED
 * D2 (GPIO4)  — GS3 IN   D5 (GPIO14) — GS2 GREEN
 *                         D6 (GPIO12) — GS2 RED
 *                         D7 (GPIO13) — GS3 GREEN
 *                         D8 (GPIO15) — GS3 RED
 *                         RX (GPIO3)  — GS4 GREEN
 *                         TX (GPIO1)  — GS4 RED
 * A0          — MQ135 Analog Input
 * ============================================================
 */

#include <MQ135.h>

// ── PIN DEFINITIONS ──────────────────────────────────────────

// Sensor Input Pins
#define GS1_INPUT_PIN   16   // D0 — Gas sensor / IR input, side 1
#define GS2_INPUT_PIN    5   // D1 — Gas sensor / IR input, side 2
#define GS3_INPUT_PIN    4   // D2 — Gas sensor / IR input, side 3

// Traffic Signal Output Pins — GREEN
#define GS1_GREEN_PIN    0   // D3
#define GS2_GREEN_PIN   14   // D5
#define GS3_GREEN_PIN   13   // D7
#define GS4_GREEN_PIN    3   // RX

// Traffic Signal Output Pins — RED
#define GS1_RED_PIN      2   // D4
#define GS2_RED_PIN     12   // D6
#define GS3_RED_PIN     15   // D8
#define GS4_RED_PIN      1   // TX

// MQ135 Analog Pin
#define MQ135_PIN        0   // A0

// ── POLLUTION THRESHOLDS (PPM) ────────────────────────────────
#define THRESHOLD_CLEAN     2000     // Below this → GREEN (clean air)
#define THRESHOLD_MODERATE  5000     // Below this → YELLOW caution zone
#define THRESHOLD_HIGH      8000000  // Above this → RED (high pollution)

// ── TIMING (milliseconds) ─────────────────────────────────────
#define GREEN_DURATION   5000   // Normal green signal duration
#define RED_DURATION     3000   // Normal red signal duration
#define POLL_INTERVAL    1000   // Sensor polling interval

// ── GLOBAL VARIABLES ─────────────────────────────────────────
MQ135 gasSensor(MQ135_PIN);

float air_quality_ppm = 0;
int   sensorSide1     = 0;
int   sensorSide2     = 0;
int   sensorSide3     = 0;

// ── HELPER: Set all signals to RED (safe default) ────────────
void allRed() {
  digitalWrite(GS1_GREEN_PIN, LOW);  digitalWrite(GS1_RED_PIN, HIGH);
  digitalWrite(GS2_GREEN_PIN, LOW);  digitalWrite(GS2_RED_PIN, HIGH);
  digitalWrite(GS3_GREEN_PIN, LOW);  digitalWrite(GS3_RED_PIN, HIGH);
  digitalWrite(GS4_GREEN_PIN, LOW);  digitalWrite(GS4_RED_PIN, HIGH);
}

// ── HELPER: Grant GREEN to a specific side ───────────────────
void setGreen(int side) {
  allRed();  // Reset all to red first
  switch(side) {
    case 1:
      digitalWrite(GS1_GREEN_PIN, HIGH); digitalWrite(GS1_RED_PIN, LOW);
      Serial.println("[SIGNAL] Side 1 → GREEN (lowest pollution)");
      break;
    case 2:
      digitalWrite(GS2_GREEN_PIN, HIGH); digitalWrite(GS2_RED_PIN, LOW);
      Serial.println("[SIGNAL] Side 2 → GREEN (lowest pollution)");
      break;
    case 3:
      digitalWrite(GS3_GREEN_PIN, HIGH); digitalWrite(GS3_RED_PIN, LOW);
      Serial.println("[SIGNAL] Side 3 → GREEN (lowest pollution)");
      break;
    case 4:
      digitalWrite(GS4_GREEN_PIN, HIGH); digitalWrite(GS4_RED_PIN, LOW);
      Serial.println("[SIGNAL] Side 4 → GREEN (default / balanced)");
      break;
  }
}

// ── HELPER: Print pollution level category ──────────────────
void printPollutionStatus(float ppm) {
  Serial.print("[AIR QUALITY] PPM: ");
  Serial.print(ppm);
  if (ppm < THRESHOLD_CLEAN)         Serial.println(" → STATUS: CLEAN ✓");
  else if (ppm < THRESHOLD_MODERATE) Serial.println(" → STATUS: MODERATE ⚠");
  else if (ppm < THRESHOLD_HIGH)     Serial.println(" → STATUS: HIGH ✗");
  else                                Serial.println(" → STATUS: CRITICAL ✗✗");
}

// ── SETUP ────────────────────────────────────────────────────
void setup() {
  // Sensor input pins
  pinMode(GS1_INPUT_PIN, INPUT);
  pinMode(GS2_INPUT_PIN, INPUT);
  pinMode(GS3_INPUT_PIN, INPUT);

  // Traffic signal output pins
  pinMode(GS1_GREEN_PIN, OUTPUT); pinMode(GS1_RED_PIN, OUTPUT);
  pinMode(GS2_GREEN_PIN, OUTPUT); pinMode(GS2_RED_PIN, OUTPUT);
  pinMode(GS3_GREEN_PIN, OUTPUT); pinMode(GS3_RED_PIN, OUTPUT);
  pinMode(GS4_GREEN_PIN, OUTPUT); pinMode(GS4_RED_PIN, OUTPUT);

  Serial.begin(9600);
  delay(2000);  // MQ135 warm-up time

  Serial.println("========================================");
  Serial.println("  GreenSignal — Air Pollution Traffic   ");
  Serial.println("  Management System — Initialised       ");
  Serial.println("========================================");

  allRed();  // Safe default state on boot
}

// ── MAIN LOOP ────────────────────────────────────────────────
void loop() {

  // Step 1: Read air quality from MQ135 sensor
  air_quality_ppm = gasSensor.getPPM();

  // Step 2: Read IR/digital sensor states for each road side
  sensorSide1 = digitalRead(GS1_INPUT_PIN);
  sensorSide2 = digitalRead(GS2_INPUT_PIN);
  sensorSide3 = digitalRead(GS3_INPUT_PIN);

  // Step 3: Print readings to Serial Monitor
  Serial.println("----------------------------------------");
  printPollutionStatus(air_quality_ppm);
  Serial.print("[SENSOR] Side1: "); Serial.print(sensorSide1);
  Serial.print("  Side2: ");        Serial.print(sensorSide2);
  Serial.print("  Side3: ");        Serial.println(sensorSide3);

  // Step 4: Traffic signal control logic based on pollution
  // Priority: Give GREEN to side with cleanest air
  // If pollution is CRITICAL → all red, no movement allowed
  if (air_quality_ppm > THRESHOLD_HIGH) {
    // Critical pollution — lock all signals to RED
    allRed();
    Serial.println("[ALERT] CRITICAL POLLUTION — All signals RED. No movement.");
  }
  else if (air_quality_ppm < THRESHOLD_CLEAN) {
    // Clean air — normal round-robin rotation
    // Side 1 gets priority when pollution is low
    setGreen(1);
    delay(GREEN_DURATION);
    setGreen(2);
    delay(GREEN_DURATION);
    setGreen(3);
    delay(GREEN_DURATION);
    setGreen(4);
    delay(GREEN_DURATION);
  }
  else {
    // Moderate to high pollution — use sensor readings to decide priority
    // The side with sensor LOW (no vehicle / cleaner) gets GREEN first
    if (sensorSide1 == LOW) {
      setGreen(1);
      delay(GREEN_DURATION);
    } else if (sensorSide2 == LOW) {
      setGreen(2);
      delay(GREEN_DURATION);
    } else if (sensorSide3 == LOW) {
      setGreen(3);
      delay(GREEN_DURATION);
    } else {
      // All sides have vehicles — give GREEN to GS2 (default balanced side)
      setGreen(2);
      delay(GREEN_DURATION);
    }
    allRed();
    delay(RED_DURATION);
  }

  delay(POLL_INTERVAL);
}
