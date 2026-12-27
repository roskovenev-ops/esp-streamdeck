"""Touch Deck: serves the settings page and runs the button actions."""
import json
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
ACTIONS = ["mute", "play", "next", "browser", "copy", "paste", "custom"]

app = Flask(__name__, static_folder="web", static_url_path="")
keyboard = Controller()
esp = None                  # the open serial port, or None
lock = threading.Lock()     # one write to the ESP32 at a time


def load_config():
    config = {str(n): {"name": a.title(), "action": a, "link": ""}
              for n, a in enumerate(ACTIONS[:6], start=1)}
    if CONFIG_FILE.exists():
        config.update(json.loads(CONFIG_FILE.read_text(encoding="utf-8")))
    return config


config = load_config()


def send_name(number):
    with lock:
        if esp:
            try:
                esp.write(f"N{number}:{config[number]['name']}\n".encode("ascii"))
            except serial.SerialException:
                pass  # unplugged: serial_loop will reconnect


def tap(key):
    keyboard.press(key)
    keyboard.release(key)


def run_action(number):
    button = config[number]
    action = button["action"]
    if action == "mute":
        tap(Key.media_volume_mute)
    elif action == "play":
        tap(Key.media_play_pause)
    elif action == "next":
        tap(Key.media_next)
    elif action == "browser":
        webbrowser.open("https://www.google.com")
    elif action in ("copy", "paste"):
        # Windows key codes for C and V work with any keyboard language
        with keyboard.pressed(Key.ctrl):
            tap(KeyCode.from_vk(0x43 if action == "copy" else 0x56))
    elif action == "custom" and button["link"]:
        webbrowser.open(button["link"])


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
                    while True:
                        line = connection.readline().decode(errors="ignore").strip()
                        if line == "READY":
                            for number in config:
                                send_name(number)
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


@app.post("/api/config")
def save_config():
    data = request.get_json()
    number = str(data.get("button", ""))
    action = data.get("action")
    link = str(data.get("link", "")).strip()
    # the screen font only has basic English characters, 11 fit on a button
    name = "".join(c for c in str(data.get("name", "")) if " " <= c <= "~")[:11]

    if number not in config or action not in ACTIONS:
        return jsonify(error="Unknown button or action"), 400
    if action == "custom" and not link.startswith(("http://", "https://")):
        return jsonify(error="The link must start with http:// or https://"), 400

    config[number] = {"name": name or f"Button {number}", "action": action, "link": link}
    CONFIG_FILE.write_text(json.dumps(config, indent=2), encoding="utf-8")
    send_name(number)
    return jsonify(buttons=config, connected=esp is not None)


if __name__ == "__main__":
    threading.Thread(target=serial_loop, daemon=True).start()
    threading.Timer(1, webbrowser.open, [URL]).start()
    app.run(host="127.0.0.1", port=5000)