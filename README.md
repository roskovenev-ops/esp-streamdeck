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
 
1. Wire the screen as shown above.
2. Open the project in Arduino IDE
3. Select board type and COM port
4. Check if you have all the libraries installed and upload the code (if it doesn’t want to upload press and hold the BOOT button on the ESP32 while it uploads)
 
## AI use
 
I used Claude to plan the project, explain the logic and draft this README.
 