# Edge Impulse template

Edge Impulse cannot be recreated as a local-only runtime switch in the same way as ArduTFLite or TensorFlowLite_ESP32.

The Edge Impulse workflow is:

1. Create a project in Edge Impulse Studio.
2. Define two raw features: `pot1`, `pot2`.
3. Train a binary classifier.
4. Deploy as Arduino library.
5. Copy the exported library into this project's `lib/` folder.
6. Replace the placeholder include in `src/edge_impulse_template/main.cpp` with the generated header.
7. Call `run_classifier()` on the two-feature signal.

This repository keeps a template so the assignment still documents Edge Impulse as a supported deployment approach, but the working local MVP remains Docker + generated TensorFlow Lite model + ESP32 runtime variants.
