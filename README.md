ESP32 Touch Deck

A small Stream Deck-style controller for Windows. Tap a button on the touchscreen and the PC runs a shortcut or opens an app.

Status: in progress

Planned features

- [ ] 6 touch buttons on a 2.4" screen
- [ ] Sends button presses to the PC over USB
- [ ] Button actions editable without reflashing
- [ ] 3D printed case

Parts
Part	Qty
ESP32 dev board (30-pin)	1
2.4" 240x320 SPI TFT touchscreen (ILI9341 driver and XPT2046 touch, to be confirmed)	1
Small breadboard	2
Jumper wires	about 14
USB data cable	1
3D printed case	1

Wiring
Screen pin	ESP32 pin
VCC	3V3
GND	GND
CS	GPIO 15
RESET	EN
D/C	GPIO 2
SDI (MOSI)	GPIO 13
SCK	GPIO 14
LED	GPIO 21
SDO (MISO)	GPIO 12
T_CLK	GPIO 25
T_CS	GPIO 33
T_DIN	GPIO 32
T_DO / T_OUT	GPIO 39 (VN)
T_IRQ	GPIO 36 (VP)

How it works

1. The ESP32 draws the buttons on the screen.
2. When you tap one, it sends a short message such as B1 over USB serial.
3. A Python script on the PC reads the message and runs the matching action.

The 30-pin ESP32 can't act as a USB keyboard by itself, so the PC script is required.

Repository layout

platformio.ini      board and library settings
include/config.h    pins and button names
src/main.cpp        setup and main loop
src/ui.cpp, ui.h    drawing the buttons
src/touch.cpp, .h   reading and calibrating touch
pc/deck.py          listens on the COM port and runs actions
pc/actions.json     what each button does
pc/requirements.txt Python packages
hardware/           wiring diagram and case files (STEP)

Setup

1. Wire the screen as shown above.
2. Open the project in VS Code with PlatformIO and upload it.
3. On the PC, run pip install -r pc/requirements.txt.
4. Set your COM port in pc/actions.json.
5. Run python pc/deck.py.

AI use

I used Claude to plan the project, explain the logic and draft this README.