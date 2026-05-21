#include <Arduino.h>
#include <TensorFlowLite_ESP32.h>

#include "tensorflow/lite/micro/all_ops_resolver.h"
#include "tensorflow/lite/micro/micro_error_reporter.h"
#include "tensorflow/lite/micro/micro_interpreter.h"
#include "tensorflow/lite/schema/schema_generated.h"

#include "model.h"

// ESP32 pins used by wokwi/diagram.json
constexpr int kModelLedPin = 2;     // model prediction LED
constexpr int kExpectedLedPin = 4;  // reference rule LED
constexpr int kPot1Pin = 34;
constexpr int kPot2Pin = 35;

// The model is tiny, but the raw TFLM API + AllOpsResolver needs more arena.
constexpr int kTensorArenaSize = 32 * 1024;
alignas(16) uint8_t tensorArena[kTensorArenaSize];

namespace {
tflite::MicroErrorReporter microErrorReporter;
tflite::ErrorReporter* errorReporter = &microErrorReporter;
tflite::AllOpsResolver resolver;

const tflite::Model* model = nullptr;
tflite::MicroInterpreter* interpreter = nullptr;
TfLiteTensor* input = nullptr;
TfLiteTensor* output = nullptr;
}

static float normalizeAdc(int raw) {
  return constrain(raw / 4095.0f, 0.0f, 1.0f);
}

static int expectedRule(float x1, float x2) {
  return (x1 > 0.65f && x2 > 0.65f) ? 1 : 0;
}

bool initModel() {
  model = tflite::GetModel(g_tinyml_model);

  if (model->version() != TFLITE_SCHEMA_VERSION) {
    Serial.println("ERROR: Model schema mismatch");
    return false;
  }

  static tflite::MicroInterpreter staticInterpreter(
    model,
    resolver,
    tensorArena,
    kTensorArenaSize,
    errorReporter,
    nullptr,
    nullptr
  );

  interpreter = &staticInterpreter;

  if (interpreter->AllocateTensors() != kTfLiteOk) {
    Serial.println("ERROR: AllocateTensors() failed");
    return false;
  }

  input = interpreter->input(0);
  output = interpreter->output(0);

  if (input->type != kTfLiteFloat32 || output->type != kTfLiteFloat32) {
    Serial.println("ERROR: This sketch expects float32 input/output tensors");
    return false;
  }

  return true;
}

float runInference(float x1, float x2) {
  input->data.f[0] = x1;
  input->data.f[1] = x2;

  if (interpreter->Invoke() != kTfLiteOk) {
    Serial.println("ERROR: Invoke() failed");
    return 0.0f;
  }

  return output->data.f[0];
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
  Serial.println("Runtime: TensorFlowLite_ESP32 raw TFLM API");
  Serial.println("MODEL_LED=GPIO2, EXPECTED_LED=GPIO4");
  Serial.flush();

  if (!initModel()) {
    Serial.println("ERROR: initModel() failed");
    Serial.flush();
    while (true) {
      digitalWrite(kModelLedPin, !digitalRead(kModelLedPin));
      delay(250);
    }
  }

  Serial.println("Model initialized successfully");
  Serial.flush();
}

void loop() {
  int raw1 = analogRead(kPot1Pin);
  int raw2 = analogRead(kPot2Pin);

  float x1 = normalizeAdc(raw1);
  float x2 = normalizeAdc(raw2);

  float probability = runInference(x1, x2);
  int predicted = probability >= 0.5f ? 1 : 0;
  int expected = expectedRule(x1, x2);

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
