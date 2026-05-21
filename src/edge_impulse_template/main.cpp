/*
  Edge Impulse template variant.

  This file is intentionally NOT part of the default PlatformIO environments.
  Edge Impulse deployment works differently: you train/export an Edge Impulse
  project as an Arduino library, then include that generated library here.

  Expected usage:
  1. Create an Edge Impulse project with two raw features: pot1, pot2.
  2. Train a binary classifier with the same rule-like dataset.
  3. Deploy -> Arduino library.
  4. Copy the exported library into lib/<your_project_inferencing>/.
  5. Replace the include below with the actual generated header.
*/

#include <Arduino.h>
// Replace with your exported Edge Impulse library header:
// #include <your_project_inferencing.h>

constexpr int kModelLedPin = 2;
constexpr int kExpectedLedPin = 4;
constexpr int kPot1Pin = 34;
constexpr int kPot2Pin = 35;

static float normalizeAdc(int raw) {
  return constrain(raw / 4095.0f, 0.0f, 1.0f);
}

static int expectedRule(float x1, float x2) {
  return (x1 > 0.65f && x2 > 0.65f) ? 1 : 0;
}

void setup() {
  Serial.begin(115200);
  pinMode(kModelLedPin, OUTPUT);
  pinMode(kExpectedLedPin, OUTPUT);
  Serial.println("Edge Impulse template: export an Arduino library first");
}

void loop() {
  int raw1 = analogRead(kPot1Pin);
  int raw2 = analogRead(kPot2Pin);
  float x1 = normalizeAdc(raw1);
  float x2 = normalizeAdc(raw2);

  int expected = expectedRule(x1, x2);

  // TODO after Edge Impulse export:
  // signal_t signal;
  // numpy::signal_from_buffer(features, EI_CLASSIFIER_DSP_INPUT_FRAME_SIZE, &signal);
  // ei_impulse_result_t result = { 0 };
  // EI_IMPULSE_ERROR err = run_classifier(&signal, &result, false);
  // int predicted = result.classification[1].value >= 0.5f ? 1 : 0;

  int predicted = expected; // placeholder to make visual wiring test possible

  digitalWrite(kModelLedPin, predicted ? HIGH : LOW);
  digitalWrite(kExpectedLedPin, expected ? HIGH : LOW);
  delay(200);
}
