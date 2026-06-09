# Climate Probe — working notes for agents

A throwaway bench gadget: classic **ESP32 (WROOM-32) + BME280 + 1.44" ST7735
128x128 TFT** on a breadboard, polling climate once a second to a local screen.
No input, no network. It's the out-of-shell control sensor for measuring an
espresso device's thermal drift against true ambient. See README.md for wiring.

## Conventions

- **The user runs builds.** Do NOT invoke `pio run` / uploads proactively — the
  user has PlatformIO in their shell and flashes the board themselves.
- **Commits:** conventional prefix (`feat:`/`fix:`/`refactor:`/`docs:`/`chore:`),
  imperative title under 72 chars, a single short paragraph body, NO Co-Authors.
  Commit locally only; never push unless asked.
- **On-device text** (ST7735 / Serial): plain ASCII only — no em dash or other
  non-ASCII; the GFX font has no glyph for them.
- **Keep it simple.** This is a deliberately minimal side project; resist adding
  UI frameworks, abstractions, or features beyond "read sensor, draw it."