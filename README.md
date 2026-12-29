

README
 · MD
# ESP32 Touch Deck
 
A small Stream Deck-style controller for Windows. Tap a button on the touchscreen and your PC does something: copy, paste, control music, open an app and more.
 
**Status:** in progress
 
`Tap the screen` → `ESP32 sends it over USB` → `Your PC runs the action`
 
**Contents:** [Features](#planned-features) · [Parts](#parts) · [Wiring](#wiring) · [Setup](#setup) · [Using the deck](#using-the-deck) · [Troubleshooting](#troubleshooting)
 
---
 
## Planned features
 
- [ ] 6 touch buttons on a 2.4" screen
- [ ] Sends button presses to the PC over USB
- [ ] Button actions, names, icons and colors editable without reflashing
- [ ] Web page with light and dark mode
- [ ] 3D printed case
 
## How it works
 
1. The ESP32 draws the buttons on the screen.
2. When you tap one, it sends a short message such as `B1` over USB.
3. A Python program on the PC reads the message and runs the action you chose.
 
The 30-pin ESP32 can't act as a USB keyboard by itself, so the PC program is required.
 
---
 
## Parts
 
| Part | Qty | Where to buy |
|---|---|---|
| ESP32 dev board (30-pin, USB-C) | 1 | [Amazon, 3-pack](https://amazon.com/Development-30PIN-NodeMCU-ESP32-WROOM-32-CP-2102/dp/B0DNYR973V) |
| 2.4" 240x320 SPI touchscreen (ILI9341) | 1 | [Amazon, HiLetgo](https://www.amazon.com/HiLetgo-Display-ILI9341-Touch-240x320/dp/B07WNLNRDN) |
| Small breadboard (400 points) | 2 | [Amazon, 3-pack](https://www.amazon.com/ELEGOO-400-Point-Breadboard-Prototyping-Electronics/dp/B0H7RX1LC9) |
| Female-to-male jumper wires | 14 | [Amazon, wire kit](https://www.amazon.com/BOJACK-Solderless-Flexible-Breadboard-Connecting/dp/B08YRGVYPV) |
| Female-to-male pin extenders | 1 pack | [Amazon, connector set](https://www.amazon.com/EGSCST-2-54mm-Connector-Assortment-Breadboard/dp/B0GLHJ3DXH) |
| USB data cable | 1 | Any cable that carries data |
| 3D printed case | 1 | Print it yourself |
 
**Notes**
 
- You only need one ESP32 and two breadboards, even though they come in packs of three.
- Don't rely on the wires included with the breadboards. They don't work for this project.
- The pin extenders are required so the screen doesn't touch the ESP32.
 
---
 
## Wiring
 
> Unplug the USB cable before wiring.
 
| Screen pin | ESP32 pin |
|---|---|
| VCC | 3V3 |
| GND | GND |
| CS | GPIO 17 |
| RESET | GPIO 5 |
| D/C | GPIO 16 |
| SDI (MOSI) | GPIO 23 |
| SCK | GPIO 18 |
| LED | GPIO 32 |
| SDO (MISO) | GPIO 19 |
| T_CLK | GPIO 18 |
| T_CS | GPIO 21 |
| T_DIN | GPIO 23 |
| T_DO | GPIO 19 |
| T_IRQ | not connected |
 
<details>
<summary><b>Show the wiring diagram</b></summary>
 
![Wiring diagram: touchscreen to ESP32](src/TouchDeck/hardware/wiring-diagram.png)
 
</details>
 
---
 
## Setup
 
### 1. Get the files
 
Download this repository (**Code** → **Download ZIP**) and unzip it. The folders look like this:
 
```
firmware/
  TouchDeck/TouchDeck.ino
hardware/
  wiring-diagram.png
pc/
  app.py
  requirements.txt
  web/  (index.html, style.css, app.js)
```
 
### 2. Build the circuit
 
1. Place the two breadboards side by side and push the ESP32 in so its two pin rows sit on different boards.
2. Connect the screen to the matching ESP32 pins as shown in the wiring table.
3. GPIO 18, 19 and 23 take two screen wires each. Plug both into the same breadboard row as the pin.
4. Check every wire again.
 
### 3. Program the ESP32
 
1. Install [Arduino IDE](https://www.arduino.cc/en/software).
2. In **Boards Manager**, install **esp32** by Espressif Systems.
3. In **Library Manager**, install **Adafruit ILI9341** (choose **Install All**) and **XPT2046_Touchscreen**.
4. Open `firmware/TouchDeck/TouchDeck.ino`. The pins are at the top of the file.
5. Choose the board **ESP32 Dev Module** and your COM port.
6. Click **Upload**. If it can't connect, hold **BOOT** while it uploads.
 
The first time, tap the two dots to calibrate the touch. Then you should see six buttons.
 
### 4. Set up the Windows PC
 
1. Install [Python 3](https://www.python.org/downloads/) and tick **Add Python to PATH**.
2. Close the Arduino IDE.
3. Open the `pc` folder, type `cmd` in the address bar and press Enter.
4. Install the packages and start the program:
 
```
py -m pip install flask pyserial pynput
py app.py
```
 
The settings page opens at http://127.0.0.1:5000.
 
---
 
## Using the deck
 
1. Check that the page says **Connected**.
2. Click a colored box to choose a button.
3. Enter a name (up to 11 characters) and pick an action.
4. Some actions need details:
   - **Keyboard shortcut:** for example `ctrl+shift+t`
   - **Open an app:** `notepad`, `calc` or the full path of an app
   - **Open a link:** an address starting with `https://`
5. Pick an icon and a color.
6. Press **Save button**, then tap the button on the screen.
 
Keep the command window open while you use the deck.
 
## Troubleshooting
 
> **Important:** If the board and website run but pressing a button does nothing, close the Arduino IDE. The Python program can't read the serial port while the IDE has it open.
 
| Problem | Try this |
|---|---|
| White or blank screen | Check the wiring and the pin numbers at the top of the sketch |
| Taps hit the wrong button | Set `RECALIBRATE` to `true`, upload, tap the two dots, then set it back to `false` and upload again |
| Page says **Not connected** | Close the Arduino IDE, try another cable, or set `PORT` in `app.py` |
| Upload fails or board won't start | Hold **BOOT** while uploading |
 
---
 
## AI use

I used Claude to plan the project, explain the logic, draft this README and its wiring diagram, write part of the Python program and web script and help debug, write and fix firmware code.
Also used Claude to add the new features to the project.