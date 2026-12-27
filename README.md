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
| ESP32 dev board (30-pin, USB-C) | 1 | [Amazon (3-pack)](https://amazon.com/Development-30PIN-NodeMCU-ESP32-WROOM-32-CP-2102/dp/B0DNYR973V) |
| 2.4" 240x320 SPI TFT touchscreen (ILI9341) | 1 | [Amazon (HiLetgo)](https://www.amazon.com/HiLetgo-Display-ILI9341-Touch-240x320/dp/B07WNLNRDN) |
| Small breadboard | 2 | [Amazon (2 boards required)](https://www.amazon.com/WWZMDiB-SYB-170-Breadboard-Plates-Multicolored/dp/B09YXQJMTG/ref=sr_1_1?crid=2YQCL04XUN6ED&dib=eyJ2IjoiMSJ9.EQvCK09g_r0CejNbKABqFY0gRfQNtZKfRgXvRy06gRhuShrQrwLkEduv62pom3IwSQjYnYUxBRBdO_6jyAv7Er7eNTzeBbCDbKkKKng-te9BgoygT4yWDRRKYOc4rf2aIVo4McrmjL56DSNti1NKXaEc_-Jv9r59Jvifwz_JYxKupv8gSyo0bAuiGn9FbILVt4P87Eqghtza90JvJAhnfLKdZ8kcF-ahmbF5KLVjRME.dhs7ceyMYFQohQbxoA0bmllBlDng29Ekt_2K7mrGuZw&dib_tag=se&keywords=small+breadboards&qid=1798403312&sprefix=small+breadboard%2Caps%2C239&sr=8-1) |
| Female-to-male jumper wires | 14 | [Amazon (wire kit)](https://www.amazon.com/BOJACK-Solderless-Flexible-Breadboard-Connecting/dp/B08YRGVYPV/ref=sxin_16_pa_sp_search_thematic_sspa?content-id=amzn1.sym.22e020d1-8712-45a1-afb6-7eff39d2414d%3Aamzn1.sym.22e020d1-8712-45a1-afb6-7eff39d2414d&crid=26E5LFJGT9Z3M&cv_ct_cx=breadboard%2Bcables&keywords=breadboard%2Bcables&pd_rd_i=B08YRGVYPV&pd_rd_r=0e1f35aa-5c38-472b-8348-8f0807a8fa03&pd_rd_w=APYyj&pd_rd_wg=AVfVu&pf_rd_p=22e020d1-8712-45a1-afb6-7eff39d2414d&pf_rd_r=RP952ZHG04GC97YHB0WB&qid=1798402919&sbo=RZvfv%2F%2FHxDF%2BO5021pAnSA%3D%3D&sprefix=breadboard%2Bcable%2Caps%2C252&sr=1-3-6024b2a3-78e4-4fed-8fed-e1613be3bcce-spons&aref=FO2YQQl4yg&sp_csd=d2lkZ2V0TmFtZT1zcF9zZWFyY2hfdGhlbWF0aWM&th=1) |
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
    s13["T_IRQ"]
  end
  subgraph ESP[ESP32]
    e0["3V3"]
    e1["GND"]
    e2["GPIO 15"]
    e3["EN"]
    e4["GPIO 2"]
    e5["GPIO 13"]
    e6["GPIO 14"]
    e7["GPIO 21"]
    e8["GPIO 12"]
    e9["GPIO 25"]
    e10["GPIO 33"]
    e11["GPIO 32"]
    e12["GPIO 39 (VN)"]
    e13["GPIO 36 (VP)"]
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
  s13 --- e13
```

<details>
<summary>Wiring as a table</summary>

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
| T_DO | GPIO 39 (VN) |
| T_IRQ | GPIO 36 (VP) |

</details>

---

## Setup

### 1. Get the files

Download this repository (**Code** → **Download ZIP**) and unzip it. The folders look like this:

```
firmware/
  User_Setup.h
  TouchDeck/TouchDeck.ino
pc/
  app.py
  requirements.txt
  web/  (index.html, style.css, app.js)
```

### 2. Build the circuit

1. Place the two breadboards side by side and push the ESP32 in so its two pin rows sit on different boards.
2. Connect the screen with female-to-male wires: the female end on the screen, the male end in the breadboard row of the matching ESP32 pin.
3. Check every wire against the diagram.

### 3. Program the ESP32

1. Install [Arduino IDE](https://www.arduino.cc/en/software).
2. In **Boards Manager**, install **esp32** by Espressif Systems.
3. In **Library Manager**, install **TFT_eSPI** and **XPT2046_Touchscreen**.
4. Copy `firmware/User_Setup.h` into `Documents/Arduino/libraries/TFT_eSPI/`, replacing the file there.
5. Open `firmware/TouchDeck/TouchDeck.ino`.
6. Choose the board **ESP32 Dev Module** and your COM port.
7. Click **Upload**. If it can't connect, hold **BOOT** while it uploads.

You should see six buttons on the screen.

### 4. Set up the Windows PC

1. Install [Python 3](https://www.python.org/downloads/) and tick **Add Python to PATH**.
2. Close the Arduino Serial Monitor.
3. Open the `pc` folder, type `cmd` in the address bar and press Enter.
4. Install the packages and start the program:

```
py -m pip install -r requirements.txt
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
| White or blank screen | Check the wiring and that you copied `User_Setup.h` |
| Taps hit the wrong button | Set `SHOW_RAW` to `true` in the sketch and adjust the calibration numbers |
| Page says **Not connected** | Close the Serial Monitor, try another cable, or set `PORT` in `app.py` |
| Upload fails or board won't start | Hold **BOOT**, or unplug the GPIO 12 wire while uploading |

---

## AI use

I used Claude to plan the project, explain the logic, draft this README and its wiring diagram, debug the Pythone script and web script, and write and fix firmware code. I based the web page on an example layout from Claude.