# MicroPython + ulab / tensorflow-micropython-examples

This project includes a working MicroPython baseline in `micropython/esp32_wokwi/`.
It runs the same trained 2-input neural network from exported weights and drives
the same two LEDs as the Arduino/ESP32 runtimes.

Important distinction:

- `micropython/esp32_wokwi/main.py` is a lightweight MicroPython/ulab baseline.
- `tensorflow-micropython-examples` is a custom firmware path that integrates
  TensorFlow Lite Micro and ulab into MicroPython firmware.

The upstream project describes itself as a custom MicroPython firmware that
integrates TensorFlow Lite for Microcontrollers and ulab. Its build guide says it
uses MicroPython `USER_C_MODULES`, generates TFLM source files, builds
`mpy-cross`, and then builds a custom ESP32 firmware. This is outside the normal
Arduino/PlatformIO build used by the main project.

## How to use the included MicroPython baseline

1. Generate model artifacts:

```bash
docker compose up --build
```

2. Open a new Wokwi **MicroPython on ESP32** project.
3. Copy these files into the Wokwi project:

```text
micropython/esp32_wokwi/main.py
micropython/esp32_wokwi/model_weights.py
micropython/esp32_wokwi/diagram.json
```

4. Start the simulation and use the potentiometers.

The visual result should match the C++ TinyML builds:

- green LED = expected rule `x1 > 0.65 && x2 > 0.65`
- red LED = MicroPython neural network prediction

## Why not fully automate tensorflow-micropython-examples here?

Building `tensorflow-micropython-examples` for ESP32 requires a custom firmware
build with ESP-IDF, MicroPython submodules, generated TFLM sources, and
`mpy-cross`. It is a valid research/runtime path, but it is not a drop-in
PlatformIO Arduino library. For the assignment scope, the MicroPython baseline is
included as a runnable optimization comparison, while the full custom-firmware
path is documented as an advanced alternative.
