# MicroPython + optional ulab ESP32 Wokwi baseline

This folder is a MicroPython version of the same two-potentiometer TinyML task.
It uses the weights exported by Docker in `model_weights.py` and runs the tiny
2-4-1 network directly in Python. It is meant for runtime/optimization comparison,
not as a TensorFlow Lite Micro replacement.

Run the generator first:

```bash
docker compose up --build
```

Then create a new **MicroPython on ESP32** Wokwi project and copy:

- `main.py`
- `model_weights.py`
- `diagram.json`

Visual check:

- red LED = model prediction
- green LED = expected rule
- both LEDs ON when both potentiometers are above about 65%

If the MicroPython firmware includes `ulab`, the script will use it where possible.
Otherwise it falls back to pure Python. The `tensorflow-micropython-examples`
project is a different path: it builds a custom MicroPython firmware containing
TFLite Micro + ulab; that is documented in `docs/micropython-ulab.md`.
