# Wokwi notes

This project follows the Hackster layout: Wokwi files live in `wokwi/`, not in the repository root.

Run order:

```bash
docker compose up --build
pio run -e esp32dev
```

Then open `wokwi/diagram.json` and start the Wokwi simulator from VS Code.

The firmware paths in `wokwi/wokwi.toml` are relative to the `wokwi/` folder:

```toml
firmware = "build/firmware.bin"
elf = "build/firmware.elf"
```
