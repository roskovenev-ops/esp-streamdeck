"""Touch Deck: serves the settings page and runs the button actions."""
import json
import os
import threading
import time
import webbrowser
from pathlib import Path

import serial
from serial.tools import list_ports
from flask import Flask, abort, jsonify, request
from pynput.keyboard import Controller, Key, KeyCode

PORT = None  # found automatically. To force one, write e.g. "COM3"
URL = "http://127.0.0.1:5000"
CONFIG_FILE = Path(__file__).with_name("config.json")
ACTIONS = ["browser", "copy", "paste", "previous", "play", "next", "mute", "louder",
           "quieter", "screenshot", "lock", "shortcut", "app", "custom"]
NAMES = ["Browser", "Copy", "Paste", "Previous", "Pause", "Next"]
BUILT_IN_APPS = {"notepad", "calc", "mspaint", "explorer"}
COLOR_COUNT, ICON_COUNT = 11, 16
MEDIA = {"previous": Key.media_previous, "play": Key.media_play_pause, "next": Key.media_next,
         "mute": Key.media_volume_mute, "louder": Key.media_volume_up,
         "quieter": Key.media_volume_down}
KEYS = {"ctrl": Key.ctrl, "shift": Key.shift, "alt": Key.alt, "win": Key.cmd, "enter": Key.enter,
        "esc": Key.esc, "tab": Key.tab, "space": Key.space, "delete": Key.delete,
        "up": Key.up, "down": Key.down, "left": Key.left, "right": Key.right,
        **{f"f{n}": getattr(Key, f"f{n}") for n in range(1, 13)}}

app = Flask(__name__, static_folder="web", static_url_path="")
keyboard = Controller()
esp = None                  # the open serial port, or None
lock = threading.Lock()     # one write to the ESP32 at a time


def load_config():
    config = {str(n): {"name": NAMES[n - 1], "action": ACTIONS[n - 1], "value": "",
                       "color": n + 1, "icon": n} for n in range(1, 7)}
    if CONFIG_FILE.exists():
        for number, saved in json.loads(CONFIG_FILE.read_text(encoding="utf-8")).items():
            saved.setdefault("value", saved.pop("link", ""))
            config[number].update(saved)
    return config


config = load_config()


def send_button(number):
    b = config[number]
    with lock:
        if esp:
            try:
                esp.write(f"S{number}:{b['color']},{b['icon']},{b['name']}\n".encode("ascii"))
            except serial.SerialException:
                pass  # unplugged: serial_loop will reconnect


def tap(key):
    keyboard.press(key)
    keyboard.release(key)


def parse_shortcut(text):
    """'ctrl+shift+t' -> list of keys, or None if something is unknown."""
    keys = []
    for part in text.lower().replace(" ", "").split("+"):
        if part in KEYS:
            keys.append(KEYS[part])
        elif len(part) == 1 and part.isascii() and part.isalnum():
            keys.append(KeyCode.from_vk(ord(part.upper())))
        else:
            return None
    return keys


def press_together(keys):
    for key in keys:
        keyboard.press(key)
    for key in reversed(keys):
        keyboard.release(key)


def run_action(number):
    action, value = config[number]["action"], config[number]["value"]
    if action in MEDIA:
        tap(MEDIA[action])
    elif action == "browser":
        webbrowser.open("https://www.google.com")
    elif action in ("copy", "paste"):
        press_together(parse_shortcut("ctrl+c" if action == "copy" else "ctrl+v"))
    elif action == "screenshot":
        press_together(parse_shortcut("win+shift+s"))
    elif action == "lock":
        import ctypes
        ctypes.windll.user32.LockWorkStation()
    elif action == "shortcut":
        press_together(parse_shortcut(value) or [])
    elif action == "app" and value:
        os.startfile(value)
    elif action == "custom" and value:
        webbrowser.open(value)


def find_port():
    if PORT:
        return PORT
    usb_chips = {0x10C4, 0x1A86, 0x0403}  # CP210x, CH340, FTDI
    for p in list_ports.comports():
        if p.vid in usb_chips:
            return p.device
    return None


def serial_loop():
    global esp
    while True:
        port = find_port()
        if port:
            try:
                with serial.Serial(port, 115200, timeout=1) as connection:
                    esp = connection
                    time.sleep(2)  # the ESP32 may restart when the port opens
                    for number in config:
                        send_button(number)
                    while True:
                        line = connection.readline().decode(errors="ignore").strip()
                        if line == "READY":
                            for number in config:
                                send_button(number)
                        elif line.startswith("B") and line[1:] in config:
                            try:
                                run_action(line[1:])
                            except Exception as error:
                                print("Action failed:", error)
                        # anything else is ignored
            except serial.SerialException as error:
                print("Serial:", error)
            esp = None
        time.sleep(2)


@app.before_request
def only_this_pc():
    if request.host not in ("127.0.0.1:5000", "localhost:5000"):
        abort(403)


@app.get("/")
def home():
    return app.send_static_file("index.html")


@app.get("/api/config")
def get_config():
    return jsonify(buttons=config, connected=esp is not None)


def saved():
    CONFIG_FILE.write_text(json.dumps(config, indent=2), encoding="utf-8")
    return jsonify(buttons=config, connected=esp is not None)


def valid_number(x, count):
    return type(x) is int and 0 <= x < count


@app.post("/api/config")
def save_config():
    data = request.get_json()
    number = str(data.get("button", ""))
    action = data.get("action")
    value = str(data.get("value", "")).strip().strip('"')
    color, icon = data.get("color"), data.get("icon")
    name = "".join(c for c in str(data.get("name", "")) if " " <= c <= "~")[:11]

    if number not in config or action not in ACTIONS:
        return jsonify(error="Unknown button or action"), 400
    if not valid_number(color, COLOR_COUNT) or not valid_number(icon, ICON_COUNT):
        return jsonify(error="Unknown color or icon"), 400
    if action == "custom" and not value.startswith(("http://", "https://")):
        return jsonify(error="The link must start with http:// or https://"), 400
    if action == "shortcut" and not parse_shortcut(value):
        return jsonify(error="Write it like ctrl+shift+t"), 400
    if action == "app" and value.lower() not in BUILT_IN_APPS and not (
            value.lower().endswith((".exe", ".lnk")) and Path(value).is_file()):
        return jsonify(error="Paste the full path of an .exe or shortcut file"), 400

    config[number] = {"name": name or f"Button {number}", "action": action,
                      "value": value, "color": color, "icon": icon}
    send_button(number)
    return saved()


@app.post("/api/color-all")
def color_all():
    color = request.get_json().get("color")
    if not valid_number(color, COLOR_COUNT):
        return jsonify(error="Unknown color"), 400
    for number in config:
        config[number]["color"] = color
        send_button(number)
    return saved()


if __name__ == "__main__":
    threading.Thread(target=serial_loop, daemon=True).start()
    threading.Timer(1, webbrowser.open, [URL]).start()
    app.run(host="127.0.0.1", port=5000)
