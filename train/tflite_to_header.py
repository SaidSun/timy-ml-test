import argparse
from pathlib import Path

parser = argparse.ArgumentParser()
parser.add_argument("--input", default="models/model.tflite")
parser.add_argument("--output", default="models/model.h")
parser.add_argument("--array-name", default="g_tinyml_model")
args = parser.parse_args()

data = Path(args.input).read_bytes()
bytes_per_line = 12
lines = []
for i in range(0, len(data), bytes_per_line):
    chunk = data[i:i + bytes_per_line]
    lines.append("  " + ", ".join(f"0x{b:02x}" for b in chunk) + ",")

header = f"""#pragma once
#include <cstdint>

// Auto-generated from {args.input}. Do not edit by hand.
// Generated array is used by ArduTFLite on ESP32.
alignas(16) const unsigned char {args.array_name}[] = {{
""" + "\n".join(lines) + f"""
}};
const unsigned int {args.array_name}_len = {len(data)};
"""
Path(args.output).write_text(header, encoding="utf-8")
print(f"Wrote {args.output} ({len(data)} bytes model, {len(header)} chars header)")
