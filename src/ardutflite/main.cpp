#include <Arduino.h>
#include <ArduTFLite.h>
#include "model.h"

// ESP32 pins used by wokwi/diagram.json
constexpr int kModelLedPin = 2;     // model prediction LED
constexpr int kExpectedLedPin = 4;  // reference rule LED
constexpr int kPot1Pin = 34;
constexpr int kPot2Pin = 35;

// Tiny model, so 16 KB is conservative for ESP32.
constexpr int kTensorArenaSize = 16 * 1024;
byte tensorArena[kTensorArenaSize];

static float normalizeAdc(int raw) {
  return constrain(raw / 4095.0f, 0.0f, 1.0f);
}

static int expectedRule(float x1, float x2) {
  return (x1 > 0.65f && x2 > 0.65f) ? 1 : 0;
}

void setup() {
  Serial.begin(115200);
  delay(1500);

  pinMode(kModelLedPin, OUTPUT);
  pinMode(kExpectedLedPin, OUTPUT);
  digitalWrite(kModelLedPin, LOW);
  digitalWrite(kExpectedLedPin, LOW);

  Serial.println();
  Serial.println("TinyML ESP32 + Wokwi demo");
  Serial.println("Runtime: ArduTFLite / TensorFlow Lite Micro");
  Serial.println("MODEL_LED=GPIO2, EXPECTED_LED=GPIO4");
  Serial.flush();

  if (!modelInit(g_tinyml_model, tensorArena, kTensorArenaSize)) {
    Serial.println("ERROR: modelInit() failed. Did you run docker compose up --build?");
    Serial.flush();
    while (true) {
      digitalWrite(kModelLedPin, !digitalRead(kModelLedPin));
      delay(250);
    }
  }

  Serial.println("Model initialized successfully");
  Serial.println("raw1,raw2,x1,x2,expected,probability,predicted");
  Serial.flush();
}

void loop() {
  int raw1 = analogRead(kPot1Pin);
  int raw2 = analogRead(kPot2Pin);

  float x1 = normalizeAdc(raw1);
  float x2 = normalizeAdc(raw2);

  modelSetInput(x1, 0);
  modelSetInput(x2, 1);

  if (!modelRunInference()) {
    Serial.println("ERROR: modelRunInference() failed");
    Serial.flush();
    delay(1000);
    return;
  }

  float probability = modelGetOutput(0);
  int predicted = probability >= 0.5f ? 1 : 0;
  int expected = expectedRule(x1, x2);

  digitalWrite(kModelLedPin, predicted ? HIGH : LOW);
  digitalWrite(kExpectedLedPin, expected ? HIGH : LOW);

  Serial.print(raw1);
  Serial.print(',');
  Serial.print(raw2);
  Serial.print(',');
  Serial.print(x1, 3);
  Serial.print(',');
  Serial.print(x2, 3);
  Serial.print(',');
  Serial.print(expected);
  Serial.print(',');
  Serial.print(probability, 3);
  Serial.print(',');
  Serial.println(predicted);
  Serial.flush();

  delay(200);
}
