import os
import tensorflow as tf

os.makedirs("models", exist_ok=True)
model = tf.keras.models.load_model("models/keras_model.keras")
converter = tf.lite.TFLiteConverter.from_keras_model(model)
# Keep float32 I/O to simplify ArduTFLite usage on ESP32.
converter.optimizations = [tf.lite.Optimize.DEFAULT]
tflite_model = converter.convert()
with open("models/model.tflite", "wb") as f:
    f.write(tflite_model)
print(f"Saved models/model.tflite ({len(tflite_model)} bytes)")
