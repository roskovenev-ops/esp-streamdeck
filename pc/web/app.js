// drawn on a 32 x 32 grid, the same shapes the touchscreen draws
const ICONS = ["", "O 16 16 13;L 3 16 29 16;F 10 5 12 22", "F 5 4 16 20;F 11 9 16 20", "F 6 5 20 24;R 11 2 10 6;L 11 15 21 15;L 11 21 21 21", "R 5 7 4 18;T 18 7 18 25 9 16;T 27 7 27 25 18 16", "T 4 6 4 26 17 16;R 20 6 4 20;R 26 6 4 20", "T 5 7 5 25 14 16;T 14 7 14 25 23 16;R 23 7 4 18", "R 4 12 6 8;T 8 16 18 5 18 27;L 21 12 29 20;L 29 12 21 20", "R 4 12 6 8;T 8 16 18 5 18 27;L 21 16 29 16;L 25 12 25 20", "R 4 12 6 8;T 8 16 18 5 18 27;L 21 16 29 16", "F 3 10 26 18;R 10 6 12 4;O 16 19 6", "O 16 12 7;R 7 15 18 14", "F 2 8 28 17;R 6 12 3 3;R 12 12 3 3;R 18 12 3 3;R 24 12 3 3;R 9 19 14 3", "F 4 5 24 22;R 4 5 24 6", "C 10 11 6;C 22 11 6;T 4 13 28 13 16 29", "T 16 2 5 23 27 23;T 16 30 5 9 27 9"];
const ICON_NAMES = ["none", "globe", "copy", "paste", "previous", "play", "next", "mute", "louder", "quieter", "camera", "lock", "keyboard", "window", "heart", "star"];
const COLORS = ["#000000", "#ffffff", "#c8241c", "#106b2b", "#1740c4", "#71207d",
                "#14235c", "#741526", "#e06c00", "#f2c200", "#5b616b"];
const COLOR_NAMES = ["black", "white", "red", "green", "blue", "purple",
                     "navy", "maroon", "orange", "yellow", "gray"];
const FIELDS = {
    shortcut: ["Shortcut", "ctrl+shift+t"],
    app: ["App path", "notepad or C:\\...\\app.exe"],
    custom: ["Link", "https://example.com"],
};

function iconSvg(number) {
    const shapes = ICONS[number].split(";").filter(Boolean).map((part) => {
        const [kind, ...n] = part.split(" ");
        const [a, b, c, d, e, f] = n;
        if (kind === "R") return `<rect x="${a}" y="${b}" width="${c}" height="${d}"/>`;
        if (kind === "F") return `<rect x="${+a + 1}" y="${+b + 1}" width="${c - 2}" height="${d - 2}" fill="none" stroke="currentColor" stroke-width="2"/>`;
        if (kind === "C") return `<circle cx="${a}" cy="${b}" r="${c}"/>`;
        if (kind === "O") return `<circle cx="${a}" cy="${b}" r="${c - 1}" fill="none" stroke="currentColor" stroke-width="2"/>`;
        if (kind === "L") return `<line x1="${a}" y1="${b}" x2="${c}" y2="${d}" stroke="currentColor" stroke-width="2"/>`;
        return `<polygon points="${a},${b} ${c},${d} ${e},${f}"/>`;
    });
    return `<svg viewBox="0 0 32 32" fill="currentColor" aria-hidden="true">${shapes.join("")}</svg>`;
}

const byId = (id) => document.getElementById(id);
const buttonSelect = byId("button-select");
const nameInput = byId("name");
const actionSelect = byId("action");
const valueInput = byId("value");
let color = 0;
let icon = 0;
const message = byId("message");
let buttons = {};

// "button3" -> "3"
const selected = () => buttonSelect.value.replace("button", "");

function showField() {
    const field = FIELDS[actionSelect.value];
    byId("value-field").hidden = !field;
    if (field) [byId("value-label").textContent, valueInput.placeholder] = field;
}

function markPicked() {
    [...byId("icons").children].forEach((el, n) => el.setAttribute("aria-pressed", n === icon));
    [...byId("colors").children].forEach((el, n) => el.setAttribute("aria-pressed", n === color));
}

function showForm() {
    const button = buttons[selected()];
    if (!button) return;
    nameInput.value = button.name;
    actionSelect.value = button.action;
    valueInput.value = button.value;
    color = button.color;
    icon = button.icon;
    showField();
    markPicked();
    message.textContent = "";
}

function showData(data) {
    buttons = data.buttons;
    for (const [number, button] of Object.entries(buttons)) {
        const box = byId("button-" + number);
        const label = document.createElement("span");
        label.textContent = button.name;
        box.replaceChildren(label);
        if (button.icon) box.insertAdjacentHTML("beforeend", iconSvg(button.icon));
        box.style.background = COLORS[button.color];
        box.style.color = [1, 8, 9].includes(button.color) ? "#000" : "#fff";
    }
    showStatus(data.connected);
}

function showStatus(connected) {
    byId("status").textContent = connected ? "Connected" : "Not connected";
}

async function load() {
    const response = await fetch("/api/config");
    showData(await response.json());
    showForm();
}

buttonSelect.addEventListener("change", showForm);

actionSelect.addEventListener("change", showField);

ICONS.forEach((_, n) => {
    const el = document.createElement("button");
    el.type = "button";
    el.title = ICON_NAMES[n];
    el.innerHTML = n ? iconSvg(n) : "–";
    el.addEventListener("click", () => { icon = n; markPicked(); });
    byId("icons").append(el);
});

COLORS.forEach((hex, n) => {
    const el = document.createElement("button");
    el.type = "button";
    el.title = COLOR_NAMES[n];
    el.style.background = hex;
    el.addEventListener("click", () => { color = n; markPicked(); });
    byId("colors").append(el);
});

// clicking a coloured box selects it
for (let n = 1; n <= 6; n++) {
    byId("button-" + n).addEventListener("click", () => {
        buttonSelect.value = "button" + n;
        showForm();
    });
}

async function send(url, body) {
    try {
        const response = await fetch(url, {
            method: "POST",
            headers: { "Content-Type": "application/json" },
            body: JSON.stringify(body),
        });
        const data = await response.json();
        if (!response.ok) {
            message.textContent = data.error;
            return;
        }
        showData(data);
        showForm();
        message.textContent = "Saved";
    } catch {
        message.textContent = "Can't reach app.py. Is it running?";
    }
}

byId("save").addEventListener("click", () => send("/api/config", {
    button: selected(), name: nameInput.value, action: actionSelect.value,
    value: valueInput.value, color, icon,
}));

byId("color-all").addEventListener("click", () => send("/api/color-all", { color }));

// update the connection label every 2 seconds
setInterval(async () => {
    try {
        const response = await fetch("/api/config");
        showStatus((await response.json()).connected);
    } catch {
        showStatus(false);
    }
}, 2000);

load();