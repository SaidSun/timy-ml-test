#include <Arduino.h>
#include <eloquent_tensorflow32.h>
#include "model.h"

// ESP32 pins used by wokwi/diagram.json
constexpr int kModelLedPin = 2;     // model prediction LED
constexpr int kExpectedLedPin = 4;  // reference rule LED
constexpr int kPot1Pin = 34;
constexpr int kPot2Pin = 35;

// EloquentTensorFlow32 parameters.
// NUM_OPS covers FullyConnected + Logistic/Sigmoid for this tiny model.
// Increase ARENA_SIZE if begin() fails.
#define NUM_OPS 4
#define ARENA_SIZE (32 * 1024)

using Eloquent::Esp32::TensorFlow;
TensorFlow<NUM_OPS, ARENA_SIZE> tf;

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
  Serial.println("Runtime: EloquentTensorFlow32");
  Serial.println("MODEL_LED=GPIO2, EXPECTED_LED=GPIO4");
  Serial.flush();

  tf.setNumInputs(2);
  tf.setNumOutputs(1);

  // Required ops for the tiny dense/sigmoid model.
  // Depending on converter output, AddLogistic() may be needed for sigmoid.
  tf.resolver.AddFullyConnected();
  tf.resolver.AddLogistic();
  tf.resolver.AddReshape();
  tf.resolver.AddSoftmax();

  while (!tf.begin(g_tinyml_model).isOk()) {
    Serial.print("ERROR: ");
    Serial.println(tf.exception.toString());
    Serial.flush();
    digitalWrite(kModelLedPin, !digitalRead(kModelLedPin));
    delay(500);
  }

  Serial.println("Model initialized successfully");
  Serial.flush();
}

void loop() {
  int raw1 = analogRead(kPot1Pin);
  int raw2 = analogRead(kPot2Pin);

  float input[2] = {
    normalizeAdc(raw1),
    normalizeAdc(raw2)
  };

  while (!tf.predict(input).isOk()) {
    Serial.print("ERROR: ");
    Serial.println(tf.exception.toString());
    Serial.flush();
    delay(1000);
    return;
  }

  float probability = tf.result();
  int predicted = probability >= 0.5f ? 1 : 0;
  int expected = expectedRule(input[0], input[1]);

  digitalWrite(kModelLedPin, predicted ? HIGH : LOW);
  digitalWrite(kExpectedLedPin, expected ? HIGH : LOW);

  Serial.print(raw1);
  Serial.print(',');
  Serial.print(raw2);
  Serial.print(',');
  Serial.print(expected);
  Serial.print(',');
  Serial.print(probability, 3);
  Serial.print(',');
  Serial.println(predicted);
  Serial.flush();

  delay(200);
}
