# Esp32-AI-bot — KiCad schematic spec

Format per Sir via TANZIO: KiCad source + PDF/PNG export. Prepare-only.

## Tooling status (checked 2026-12-29)

KiCad is **not installed** in Kanzio's VM (`kicad`, `kicad-cli`, `eeschema` not found), so no `.kicad_sch` was produced — a hand-written file could not be opened/verified/exported here and would risk being a faked native format. Remaining step: create the KiCad project from the exact spec below on a machine with KiCad, run ERC, then export PDF/PNG from KiCad and replace the interim exports.

Interim readable exports genuinely produced here from `schematic.svg` via LibreOffice: `schematic.pdf`, `schematic.png` (plus the SVG itself). These are **not** KiCad exports.

## KiCad recreation instructions (general)

1. New KiCad project named as the repo; single-sheet schematic, A4 landscape, title block: project name, date, "Prepare-only — not for fabrication".
2. Use generic/module symbols (no PCB footprints assigned unless Sir confirms a PCB): a rectangular module symbol per board/module below with exactly the named pins, `Device:R`/`Device:LED`/`Switch:SW_Push`/`power:GND`/`power:+3V3`/`power:+5V` where listed.
3. Wire exactly the net table below; add net labels as named; common GND net everywhere stated; power flags (PWR_FLAG) on supply nets to satisfy ERC.
4. Add text notes for every "TBC/unconfirmed" item — do not wire invented connections for them; leave those pins unconnected with no-connect markers and a note.
5. Run ERC, resolve/annotate every warning, export PDF (File > Plot) + PNG, verify exports open and match this spec pin-for-pin before any upload (Sir's explicit yes required for GitHub).

## Symbols / pins

- U1 ESP32 DevKit 30-pin (module symbol): GPIO4, GPIO15, GPIO18, GPIO19, GPIO23, 3V3, GND, USB_5V_IN
- U2 SSD1306 OLED 0.91in 128x32 I2C addr 0x3C (module): SDA, SCL, VCC, GND
- SW1/SW2/SW3 tactile push buttons UP/MID/DOWN: pin1 signal, pin2 GND
- J1 USB power in (connector type TBC — note only)

## Net table (verified: main.ino/main.ino.ino Wire.begin(4,15), PIN_UP=18/MID=19/DOWN=23 INPUT_PULLUP; README/Bom.csv)

| Net | Connect |
|---|---|
| OLED_SDA | U1.GPIO4 — U2.SDA |
| OLED_SCL | U1.GPIO15 — U2.SCL |
| +3V3 | U1.3V3 — U2.VCC |
| GND | U1.GND — U2.GND — SW1.2 — SW2.2 — SW3.2 |
| BTN_UP | U1.GPIO18 — SW1.1 |
| BTN_MID | U1.GPIO19 — SW2.1 |
| BTN_DOWN | U1.GPIO23 — SW3.1 |
| +5V_USB | J1 — U1.USB_5V_IN (connector TBC note) |

Notes on sheet: buttons INPUT_PULLUP active-to-GND (no external pull-ups); breadboard only, no case (Sir confirmed) — no enclosure drawn.
