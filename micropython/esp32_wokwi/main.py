# MicroPython + optional ulab baseline for the same 2-input TinyML task.
# This does NOT use TensorFlow Lite Micro. It runs the trained 2-4-1 network
# directly from exported weights, so it is useful for optimization comparison.

from machine import Pin, ADC
from time import sleep_ms, ticks_us, ticks_diff
from math import exp

try:
    import ulab.numpy as np  # type: ignore
    HAS_ULAB = True
except Exception:
    np = None
    HAS_ULAB = False

from model_weights import W1, B1, W2, B2

MODEL_LED = Pin(2, Pin.OUT)      # red LED: model prediction
EXPECTED_LED = Pin(4, Pin.OUT)   # green LED: reference rule

pot1 = ADC(Pin(34))
pot2 = ADC(Pin(35))
try:
    pot1.atten(ADC.ATTN_11DB)
    pot2.atten(ADC.ATTN_11DB)
except Exception:
    pass


def relu(x):
    return x if x > 0 else 0.0


def sigmoid(x):
    if x < -60:
        return 0.0
    if x > 60:
        return 1.0
    return 1.0 / (1.0 + exp(-x))


def normalize(raw):
    return max(0.0, min(1.0, raw / 4095.0))


def expected_rule(x1, x2):
    return 1 if x1 > 0.65 and x2 > 0.65 else 0


def infer_pure_python(x1, x2):
    hidden = []
    for j in range(4):
        z = x1 * W1[0][j] + x2 * W1[1][j] + B1[j]
        hidden.append(relu(z))
    out = B2[0]
    for j in range(4):
        out += hidden[j] * W2[j][0]
    return sigmoid(out)


def infer_ulab(x1, x2):
    if not HAS_ULAB:
        return infer_pure_python(x1, x2)
    # Keep this function simple: ulab support differs between firmware builds.
    # It still demonstrates that the same exported weights can be moved to a
    # vectorized MicroPython backend when available.
    x = np.array([x1, x2])
    w1 = np.array(W1)
    b1 = np.array(B1)
    w2 = np.array([row[0] for row in W2])
    hidden = x @ w1 + b1
    # ulab versions differ in maximum()/where(); ReLU loop is most portable.
    hidden_list = [relu(float(v)) for v in hidden]
    out = float(B2[0])
    for j in range(4):
        out += hidden_list[j] * float(w2[j])
    return sigmoid(out)


print("MicroPython ESP32 + Wokwi TinyML baseline")
print("Runtime: pure Python with optional ulab acceleration")
print("HAS_ULAB=", HAS_ULAB)
print("MODEL_LED=GPIO2, EXPECTED_LED=GPIO4")

while True:
    raw1 = pot1.read()
    raw2 = pot2.read()
    x1 = normalize(raw1)
    x2 = normalize(raw2)

    t0 = ticks_us()
    prob = infer_ulab(x1, x2)
    elapsed_us = ticks_diff(ticks_us(), t0)

    predicted = 1 if prob >= 0.5 else 0
    expected = expected_rule(x1, x2)

    MODEL_LED.value(predicted)
    EXPECTED_LED.value(expected)

    print("{},{},{:.3f},{:.3f},{},{:.3f},{},{}us".format(
        raw1, raw2, x1, x2, expected, prob, predicted, elapsed_us
    ))
    sleep_ms(250)
