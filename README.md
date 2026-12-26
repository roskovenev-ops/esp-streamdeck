# ESP32 Touch Deck

Tap a button on a small touchscreen and your Windows PC does something, like muting the sound.

**Status:** in progress

## What you need

- ESP32 board (30-pin)
- 2.4" TFT touchscreen (240x320, SPI)
- 2 small breadboards and jumper wires
- USB data cable
- 3D printed case

## Wiring

Unplug the USB cable before wiring.

| SD Card | TFT screen | ESP32 |
|---|---|---|
| | VCC | VCC |
| | GND | GND |
| | CS | GPIO17 |
| | RESET | GPIO5 |
| | D/C | GPIO16 |
| SD_MOSI | MOSI | GPIO23 |
| SD_SCK | SCK | GPIO18 |
| | LED | GPIO32 |
| SD_MISO | MISO | GPIO19 |
| | T_CLK | GPIO18 |
| | T_CS | GPIO21 |
| | T_DI | GPIO23 |
| | T_DO | GPIO19 |
| | T_IRQ | not connected |
| SD_CS | | GPIO12 |

- **VCC** is the pin marked 3V3 on the ESP32.
- **GPIO16 and GPIO17** may be marked RX2 and TX2.
- **Shared pins** (18, 19, 23) take two wires each. Join them in a breadboard row.
- **SD card** wires are optional. This project doesn't use them.

## How it works

`Tap the screen` → `ESP32 sends "B1" over USB` → `Python script mutes the PC`

## Files

```
platformio.ini       board and screen settings
src/main.cpp         draws the button and reads touch
pc/deck.py           runs on the PC
pc/requirements.txt  Python packages
hardware/            wiring diagram and case files (STEP)
```

## Starter code

These snippets make **one** button work. Add the rest yourself.

### platformio.ini

```ini
[env:esp32dev]
platform = espressif32
board = esp32dev
framework = arduino
monitor_speed = 115200
lib_deps = bodmer/TFT_eSPI
build_flags =
  -DUSER_SETUP_LOADED=1
  -DILI9341_DRIVER=1
  -DTFT_MOSI=23
  -DTFT_MISO=19
  -DTFT_SCLK=18
  -DTFT_CS=17
  -DTFT_DC=16
  -DTFT_RST=5
  -DTFT_BL=32
  -DTFT_BACKLIGHT_ON=HIGH
  -DTOUCH_CS=21
  -DLOAD_GLCD=1
  -DSPI_FREQUENCY=27000000
  -DSPI_TOUCH_FREQUENCY=2500000
```

### src/main.cpp

```cpp
#include <Arduino.h>
#include <TFT_eSPI.h>

TFT_eSPI tft;
bool wasTouched = false;

void setup() {
  Serial.begin(115200);
  tft.init();
  tft.setRotation(1);                     // landscape
  tft.fillScreen(TFT_BLACK);
  tft.fillRoundRect(20, 20, 130, 90, 8, TFT_BLUE);
}

void loop() {
  uint16_t x, y;
  bool touched = tft.getTouch(&x, &y);
  bool insideButton = x > 20 && x < 150 && y > 20 && y < 110;

  if (touched && !wasTouched && insideButton) {
    Serial.println("B1");                 // send once per tap
  }
  wasTouched = touched;
  delay(20);
}
```

If taps land in the wrong place, run the **Touch_calibrate** example from TFT_eSPI and add its `setTouch` lines to `setup()`.

### pc/requirements.txt

```
pyserial
pynput
```

### pc/deck.py

```python
import serial
from pynput.keyboard import Controller, Key

PORT = "COM3"  # check Device Manager > Ports
keyboard = Controller()

with serial.Serial(PORT, 115200) as esp:
    while True:
        message = esp.readline().decode(errors="ignore").strip()
        if message == "B1":
            keyboard.press(Key.media_volume_mute)
            keyboard.release(Key.media_volume_mute)
```

## Run it

1. Upload the ESP32 code with PlatformIO.
2. Close the Serial Monitor.
3. On the PC, run `pip install -r pc/requirements.txt`.
4. Run `python pc/deck.py`.
5. Tap the blue button. Your PC should mute.

## AI use

I used Claude to plan the project, explain the logic, write this README and write the starter code.
