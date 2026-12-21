# Pocket AI - Details

Pocket AI is a compact ESP32 handheld assistant that turns a 128x32 OLED display and three push buttons into a standalone Gemini terminal. Users cycle through large characters, compose prompts, delete mistakes, query `gemini-3.5-flash-lite`, and read replies without a keyboard.

# Features

* Single-character OLED typing interface with large glyphs and a live top-bar text buffer
* Vertical scrolling across A–Z, `SPACE`, and punctuation marks (`?`, `.`, `,`, `!`, `-`)
* Standard single-click middle button input to append the selected character
* 2-second middle long-press to send the typed prompt directly to Gemini
* Dual-button press detection for quick backspace deletion while composing
* Single-click middle return from the answer screen back to typing mode
* Word-aware text wrapping that avoids mid-word clipping on 128x32 screens
* Vertical answer scrolling using the UP and DOWN buttons for longer replies
* System prompt guidance tuned for concise 3–6 word answers
* Direct HTTPS requests with `ArduinoJson` parsing and zero Serial Monitor dependency

# Parts

* 30-pin ESP32 DevKit microcontroller
* 0.91-inch SSD1306 I2C OLED display (128x32, address `0x3C`)
* 3 tactile push buttons
* Jumper wires and breadboard (or custom enclosure)
* USB cable and 5V power source

# Connection

| Component | Pin / Signal | ESP32 GPIO |
| --- | --- | --- |
| SSD1306 OLED | `SDA` | `GPIO 4` |
| SSD1306 OLED | `SCL` | `GPIO 15` |
| SSD1306 OLED | `VCC` / `GND` | `3V3` / `GND` |
| UP Button | Signal / Return | `GPIO 18` / `GND` (`INPUT_PULLUP`) |
| MID Button | Signal / Return | `GPIO 19` / `GND` (`INPUT_PULLUP`) |
| DOWN Button | Signal / Return | `GPIO 23` / `GND` (`INPUT_PULLUP`) |

# Setup

1. Install **Arduino IDE** and add ESP32 board support via Boards Manager.
2. Install **Adafruit GFX Library**, **Adafruit SSD1306**, and **ArduinoJson** from the Library Manager.
3. Download or clone the repository, then open the `.ino` sketch.
4. Set `WIFI_SSID`, `WIFI_PASS`, and `API_KEY` at the top of the file.
5. Select your ESP32 DevKit board and COM port, then click **Upload**.
6. To update later, pull the latest changes (`git pull`), re-check your Wi-Fi and API key constants, and re-upload.

# My Idea

The idea started from wanting a pocket-sized AI check-in device that skips phone screens and full keyboards. By pairing big-letter selection with a single send hold and quick back-click, asking a question feels more like operating a tiny hardware instrument.

# AI Usage

AI helped iterate on the button state machine, debounce timing, JSON payload structure, word-wrapping math, and code cleanup across revisions. Hardware wiring, OLED contrast checks, and final flash/runtime testing were verified directly on the ESP32.

# Struggles

The hardest part was taming mechanical switch bounce and accidental multi-triggers without making controls feel sluggish. Balancing release-based scrolling, dual-press backspace locks, and clean whole-word OLED wrapping on a 32-pixel-tall screen took several passes.

# Demo

`https://your-deployment-link.example.com`

# Image

![Pocket AI OLED interface screenshot](screenshot.png)

# Thank you

Thanks for reviewing Pocket AI—bye for now, and happy building.
