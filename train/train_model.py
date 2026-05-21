import os
import random
import numpy as np
import tensorflow as tf

SEED = 42
np.random.seed(SEED)
random.seed(SEED)
tf.random.set_seed(SEED)

os.makedirs("models", exist_ok=True)

# Two simulated sensor values in range [0, 1].
# The target rule is intentionally tiny and MCU-friendly:
# class 1 when both values are high, otherwise class 0.
n = 6000
x = np.random.rand(n, 2).astype(np.float32)
y = ((x[:, 0] > 0.65) & (x[:, 1] > 0.65)).astype(np.float32).reshape(-1, 1)

model = tf.keras.Sequential([
    tf.keras.layers.Input(shape=(2,), name="sensor_input"),
    tf.keras.layers.Dense(4, activation="relu"),
    tf.keras.layers.Dense(1, activation="sigmoid"),
])

model.compile(optimizer=tf.keras.optimizers.Adam(0.02),
              loss="binary_crossentropy",
              metrics=["accuracy"])

model.fit(x, y, epochs=40, batch_size=64, validation_split=0.15, verbose=2)
loss, acc = model.evaluate(x, y, verbose=0)
print(f"Training-set accuracy: {acc:.4f}, loss: {loss:.4f}")

model.save("models/keras_model.keras")
print("Saved models/keras_model.keras")
