# ESP32 Touch Deck
 
A small Stream Deck-style controller for Windows. Tap a button on the touchscreen and the PC runs a shortcut or opens an app.
 
**Status:** in progress
 
## Planned features
 
- [ ] 6 touch buttons on a 2.4" screen
- [ ] Sends button presses to the PC over USB
- [ ] Button actions editable without reflashing
- [ ] 3D printed case
 
## Parts
 
| Part | Qty |
|---|---|
| ESP32 dev board (30-pin) | 1 |
| 2.4" 240x320 SPI TFT touchscreen | 1 |
| Small breadboard | 2 |
| Jumper wires | about 14 |
| USB data cable | 1 |
| 3D printed case | 1 |
 
## Wiring
 
| Screen pin | ESP32 pin |
|---|---|
| VCC | 3V3 |
| GND | GND |
| CS | GPIO 15 |
| RESET | EN |
| D/C | GPIO 2 |
| SDI (MOSI) | GPIO 13 |
| SCK | GPIO 14 |
| LED | GPIO 21 |
| SDO (MISO) | GPIO 12 |
| T_CLK | GPIO 25 |
| T_CS | GPIO 33 |
| T_DIN | GPIO 32 |
| T_DO / T_OUT | GPIO 39 (VN) |
| T_IRQ | GPIO 36 (VP) |
 
## How it works
 
1. The ESP32 draws the buttons on the screen.
2. When you tap one, it sends a short message such as `B1` over USB serial.
3. A Python script on the PC reads the message and runs the matching action.
 
The 30-pin ESP32 can't act as a USB keyboard by itself, so the PC script is required.
 
## Setup

### ESP32
1. Wire the screen as shown above.
2. Install the **TFT_eSPI** and **XPT2046_Touchscreen** libraries.
3. Copy `firmware/User_Setup.h` into the TFT_eSPI library folder.
4. Upload `firmware/TouchDeck/TouchDeck.ino` (hold BOOT if it fails).

### Windows PC
1. Install Python 3 and tick **Add Python to PATH**.
2. Close the Arduino Serial Monitor.
3. In the `pc` folder, run `pip install -r requirements.txt`.
4. Run `python app.py`.

## AI use

I used Claude to plan the project, explain the logic, draft this README, write the Phyton, and fix and extend the firmware. I based the web page on an example layout from Claude.
 