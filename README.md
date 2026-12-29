# ESP32 Touch Deck

A small Stream Deck-style controller for Windows. Tap a button on the touchscreen and the PC runs a shortcut or opens an app.

**Status:** in progress

**Contents:** [Features](#planned-features) · [Parts](#parts) · [Wiring](#wiring) · [Setup](#setup) · [Using the deck](#using-the-deck) · [Troubleshooting](#troubleshooting)

---

## Planned features

- [ ] 6 touch buttons on a 2.4" screen
- [ ] Sends button presses to the PC over USB
- [ ] Button actions editable without reflashing
- [ ] 3D printed case

## How it works

1. The ESP32 draws the buttons on the screen.
2. When you tap one, it sends a short message such as `B1` over USB serial.
3. A Python program on the PC reads the message and runs the matching action.

The 30-pin ESP32 can't act as a USB keyboard by itself, so the PC program is required.

---

## Parts

| Part | Qty | Buy |
|---|---|---|
| ESP32 dev board (30-pin, USB-C) | 1 | [Amazon - 3-pack (1 required)](https://amazon.com/Development-30PIN-NodeMCU-ESP32-WROOM-32-CP-2102/dp/B0DNYR973V) |
| 2.4" 240x320 SPI TFT touchscreen (ILI9341) | 1 | [Amazon (HiLetgo)](https://www.amazon.com/HiLetgo-Display-ILI9341-Touch-240x320/dp/B07WNLNRDN) |
| Small breadboard (400 points) | 2 | [Amazon - 3 boards with wires (only 2 required)](https://www.amazon.com/ELEGOO-400-Point-Breadboard-Prototyping-Electronics/dp/B0H7RX1LC9) |
| Female-to-male jumper wires | 14 | [Amazon - wire kit, the pack that comes with the breadboards above isn't compatable with this project)](https://www.amazon.com/BOJACK-Solderless-Flexible-Breadboard-Connecting/dp/B08YRGVYPV/ref=sr_1_2_sspa?crid=2SFSNTGI95S7R&dib=eyJ2IjoiMSJ9.CcEv2TmrblMy6ojhVwXwOVUUMy72BpTy-LKHbH6nV90OiGZ9HX0Z4FIWvJDm90ufgXA36AVCnLzXIhL4j3UytIH3UIOwA5fEhpynbRX7UzB0sbPKyaNRlFp37dyBXT1vGzDn8TE65cO1_f_nLUCn-Y8VX_GJgWkyc7_d5FlP2MVYIyG12uMX0RL0XfeEc9_LK9V6rBytBQ3yuvW-DH89FxIA-LOEJa6J-HfIBE67B_M.KDXUAqj-64mXiHQcca6gvzKo6NR5ywoEKCQ3AHNF4NU&dib_tag=se&keywords=jumper%2Bwires%2Bfor%2Bbreadboard&qid=1798509957&sprefix=jumper%2Bwires%2Bfor%2B%2Caps%2C228&sr=8-2-spons&sp_csd=d2lkZ2V0TmFtZT1zcF9hdGY&th=1) |
|Female to male pins (required so the screen doesnt touch the esp32)|1|https://www.amazon.com/EGSCST-2-54mm-Connector-Assortment-Breadboard/dp/B0GLHJ3DXH/ref=sr_1_10?crid=20EY9O3AKDDE5&dib=eyJ2IjoiMSJ9.QGbaFF62mgZ1Tf0J7CajkNYUOuZTRN1dDc9M3w2cS0SCkW7dtl68Q7nC_OBOWKc5aCT1eppDgbvy78j8Vc-OjyFifWH02bk_1gMUBDTYUP6omIFw0qbXoU86IiQAF7CaAPL6W7ueDRT_luLCf1_0N0wZNUCqVihWUYG_VrGPmU1XKmo_zPY3g4GkBdMJg6J8m8BY67FGrpZPlwUuaFHE-KO63IPESEa3SuO157Rl7p4.MWBR5y1_X9-CQFyTlxcm2VKYeB7JxdxqQzpkPuYCbqg&dib_tag=se&keywords=female+to+male+pins&qid=1798510215&sprefix=female+to+male+pins%2Caps%2C258&sr=8-10|
| USB data cable | 1 | Any cable that carries data |
| 3D printed case | 1 | Printed yourself |

## Wiring

> Unplug the USB cable before wiring.

```mermaid
flowchart LR
  subgraph SCREEN[Touchscreen]
    s0["VCC"]
    s1["GND"]
    s2["CS"]
    s3["RESET"]
    s4["D/C"]
    s5["SDI (MOSI)"]
    s6["SCK"]
    s7["LED"]
    s8["SDO (MISO)"]
    s9["T_CLK"]
    s10["T_CS"]
    s11["T_DIN"]
    s12["T_DO"]
  end
  subgraph ESP[ESP32]
    e0["3V3"]
    e1["GND"]
    e2["GPIO 17"]
    e3["GPIO 5"]
    e4["GPIO 16"]
    e5["GPIO 23"]
    e6["GPIO 18"]
    e7["GPIO 32"]
    e8["GPIO 19"]
    e9["GPIO 18"]
    e10["GPIO 21"]
    e11["GPIO 23"]
    e12["GPIO 19"]
  end
  s0 --- e0
  s1 --- e1
  s2 --- e2
  s3 --- e3
  s4 --- e4
  s5 --- e5
  s6 --- e6
  s7 --- e7
  s8 --- e8
  s9 --- e9
  s10 --- e10
  s11 --- e11
  s12 --- e12
```

<details>
<summary>Wiring as a table</summary>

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

</details>

---

## Setup

### 1. Get the files

Download this repository (**Code** → **Download ZIP**) and unzip it. The folders look like this:

```
firmware/
  TouchDeck/TouchDeck.ino
pc/
  app.py
  requirements.txt
  web/  (index.html, style.css, app.js)
```

### 2. Build the circuit

1. Place the two breadboards side by side and push the ESP32 in so its two pin rows sit on different boards.
2. Connect the screen with female-to-male wires: the female end on the screen, the male end in the breadboard row of the matching ESP32 pin.
3. Pins 18, 19 and 23 take two screen wires each, so join them in a breadboard row. This needs a few male-to-male wires too.
4. Check every wire against the diagram.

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
2. Close the Arduino Serial Monitor.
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
4. For **Custom**, paste a link starting with `https://`.
5. Press **Save**, then tap the button on the screen.

Keep the command window open while you use the deck.

## Troubleshooting

| Problem | Try this |
|---|---|
| White or blank screen | Check the wiring and the pin numbers at the top of the sketch |
| Taps hit the wrong button | Set `RECALIBRATE` to `true`, upload, tap the two dots, then set it back |
| Page says **Not connected** | Close the Serial Monitor, try another cable, or set `PORT` in `app.py` |
| Upload fails or board won't start | Hold **BOOT** while uploading |
IMPORTANT: If the board is conected and it runs, the website also runs but when you press a button nothing happens | Try closing the Arduino IDE becouse the phython script cant read the Serial while it's opened in the IDE

---

## AI use

I used Claude to plan the project, explain the logic, draft this README and its wiring diagram, write part of the Python program and web script and help debug, write and fix firmware code.
Also used Claude to add the new features to the project.