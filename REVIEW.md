# Esp32-AI-bot — reviewer-ready fix package (prepare-only)

Prepared: 2026-12-29. Status: **prepare-only — do not upload/push until Sir approves.**
No README or firmware wording was changed. No repo code was run or installed.
Schematic is hand-written SVG (source + export in one file); no native EDA format is faked.

## Source inspected
- Repo: https://github.com/Tanzil-Alam/Esp32-AI-bot (public, branch `main`)
- Commit observed: `98cfeb3fba999653b2cc74a18cac90cb87cbb087`
- Root listing observed: `main.ino` (**directory**), `.gitattributes`, `Bom.csv`, `README.md`
- Inner firmware file found: `main.ino/main.ino.ino`
- Files read: `README.md`, `Bom.csv` (raw), `main.ino/main.ino.ino`
- No `LICENSE` file was present in the root listing observed.

## Evidence / pin map (verified against firmware)
| Signal | Connection | Evidence |
|---|---|---|
| OLED SDA | ESP32 GPIO 4 | Firmware `Wire.begin(4, 15)`; README Connection table GPIO 4 |
| OLED SCL | ESP32 GPIO 15 | Firmware `Wire.begin(4, 15)`; README GPIO 15 |
| OLED VCC / GND | 3V3 / GND | README only (firmware cannot show power wiring) |
| OLED address / size | 0x3C, 128x32 | Firmware `OLED_W 128`, `OLED_H 32`, `OLED_ADDR 0x3C`; README + Bom.csv agree |
| UP button | GPIO 18 to GND, `INPUT_PULLUP` | Firmware `PIN_UP 18`, `pinMode(PIN_UP, INPUT_PULLUP)`; README agrees |
| MID button | GPIO 19 to GND, `INPUT_PULLUP` | Firmware `PIN_MID 19`; README agrees |
| DOWN button | GPIO 23 to GND, `INPUT_PULLUP` | Firmware `PIN_DOWN 23`; README agrees |
| Power | USB cable, 5V source | README Parts; Bom.csv USB cable row |

Firmware libraries named in code/README: WiFi, WiFiClientSecure, HTTPClient, Wire,
Adafruit_GFX, Adafruit_SSD1306, ArduinoJson. Model string in code: `gemini-3.5-flash-lite`.
Placeholders in code for Wi-Fi SSID/password and API key must be set by Sir before any retest;
no real credentials were seen or recorded here.

## README / code / BOM mismatches and notes
1. **No pin mismatch found** between README, firmware, and the parts described.
2. README Setup says "open the `.ino` sketch", but the sketch is nested as
   `main.ino/main.ino.ino` (a directory named `main.ino` containing `main.ino.ino`).
   Folder plan below fixes discoverability without changing wording — Sir to approve move.
3. `Bom.csv` has columns `name,details,price` only: no quantity, buy link, currency,
   or checked date. Its prices (3.50 / 2.80 / 0.50 / 1.50 / 1.50 / 2.00, total 11.80)
   state no currency or store, so they are **not** carried into `BOM-prepared.csv` as verified.
4. `Bom.csv` says buttons are "6x6mm momentary 4-pin DIP" and breadboard is
   "Half-size or mini"; README only says "3 tactile push buttons" and
   "Jumper wires and breadboard (or custom enclosure)". Exact breadboard size is therefore
   not pinned down.
5. `Bom.csv` USB row says "Micro-USB or USB-C" — connector type is unconfirmed, so the
   USB cable is marked unconfirmed and excluded from the prepared total.
6. README/Bom.csv mention a possible "custom enclosure" but no CAD/STL/case file exists
   in the root listing. Case determination: **breadboard only, no case** — Sir confirmed "Breadboard" (see below).

## Case determination
- Enclosure mention exists ("or custom enclosure"; Bom.csv total excludes "custom enclosure"),
  but no case file, dimensions, or photos of a case were verified from the listing.
- **CAD/STL: not applicable — reason "no case used".** Sir confirmed breadboard only; no STL folder created, no STL flagged.

## Proposed folder plan (for Sir to approve; nothing moved yet)
```
Esp32-AI-bot/
  README.md                  (unchanged wording; Sir-only edits)
  firmware/
    main.ino/main.ino.ino    (moved from main.ino/main.ino.ino, content unchanged)
  docs/
    schematic.svg            (this package)
    REVIEW.md                (this file, or keep at root if reviewer prefers)
  hardware/
    BOM-prepared.csv         (this package; replaces/supplements Bom.csv only with Sir approval)
  (no cad/ folder — breadboard only, no case used)
```
Keep `.gitattributes` at root. Do not rename firmware content; Arduino IDE expects the
sketch folder name to match the `.ino` file name, so keep `main.ino/main.ino.ino` pairing
or rename both together with Sir's approval and a retest.

## BOM summary
- File: `BOM-prepared.csv`. Store/currency: **AliExpress, USD**, prices checked via web
  search on 2026-12-29. Buy links are the exact AliExpress store/wholesale listing-page
  URLs returned by search (search did not return individual item-page URLs; links are
  copied verbatim, never guessed). AliExpress prices shown in search results can include
  promotions/new-shopper pricing and change at checkout — re-check before ordering.
- Confirmed total: **USD 12.13** (ESP32 5.79 + OLED 2.91 + buttons pack 0.76 +
  breadboard 1.58 + jumper pack 1.09). Shipping excluded.
- Unconfirmed / excluded from total: USB cable (connector type unknown). Custom enclosure: removed — Sir confirmed breadboard only, no case.

## Upstream licences
- No licence file observed in this repo — Sir to decide whether to add one; do not assume.
- Third-party libraries (Adafruit GFX, Adafruit SSD1306, ArduinoJson, ESP32 Arduino core)
  carry their own upstream licences; they are not vendored in this repo, so no licence
  text was copied here. Sir/reviewer to confirm attribution requirements before publishing.

## Questions for Sir
1. ~~Case/enclosure?~~ Answered by Sir: "Breadboard" — breadboard only, no case, CAD/STL N/A.
2. Exact ESP32 board variant and USB connector (Micro-USB or USB-C)? USB-serial chip?
3. Exact breadboard size used (half-size/mini, tie points) — or was it wired without one?
4. Button height/type actually used (Bom.csv says 6x6mm 4-pin DIP — confirm)?
5. Should `Bom.csv` be replaced by `BOM-prepared.csv`, and should the firmware move
   to `firmware/` as in the folder plan?
6. Licence choice for the repo?

## Sir-only checklist (only Sir can do these)
- [ ] Confirm exact parts above (board variant, USB connector, breadboard, buttons). Case: answered — breadboard only, no case.
- [ ] Provide/confirm source files: firmware as built, photos/demo if needed. (No case CAD/STL — breadboard only.)
- [ ] Approve any README/firmware wording changes (none made in this package).
- [ ] Retest on hardware after any file move: upload sketch, OLED at 0x3C, UP/MID/DOWN,
      Wi-Fi + Gemini query with Sir's own credentials (never commit real keys).
- [ ] **.epro recreation flag:** no PCB design or EasyEDA `.epro` file exists in the repo.
      `schematic.svg` is a wiring schematic only and is **not** a native EDA file.
      If a reviewer requires `.epro`, Sir must recreate/export it in EasyEDA from this
      pin map; it cannot be generated honestly from the SVG.
- [ ] Final approval before any upload/push.

## Sir answers applied (2026-12-29 update)
- Sir: "Breadboard" — breadboard only, no case. CAD/STL N/A, reason "no case used".
- AliExpress USD pricing kept. KiCad spec + interim readable exports; no faked .kicad_sch.
