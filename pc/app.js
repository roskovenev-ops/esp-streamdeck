const byId = (id) => document.getElementById(id);
const buttonSelect = byId("button-select");
const nameInput = byId("name");
const actionSelect = byId("action");
const linkInput = byId("custom-link");
const message = byId("message");
let buttons = {};

// "button3" -> "3"
const selected = () => buttonSelect.value.replace("button", "");

function showForm() {
    const button = buttons[selected()];
    if (!button) return;
    nameInput.value = button.name;
    actionSelect.value = button.action;
    linkInput.value = button.link;
    byId("custom-link-field").hidden = button.action !== "custom";
    message.textContent = "";
}

function showData(data) {
    buttons = data.buttons;
    for (const [number, button] of Object.entries(buttons)) {
        byId("button-" + number).textContent = button.name;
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

actionSelect.addEventListener("change", () => {
    byId("custom-link-field").hidden = actionSelect.value !== "custom";
});

// clicking a coloured box selects it
for (let n = 1; n <= 6; n++) {
    byId("button-" + n).addEventListener("click", () => {
        buttonSelect.value = "button" + n;
        showForm();
    });
}

byId("save").addEventListener("click", async () => {
    try {
        const response = await fetch("/api/config", {
            method: "POST",
            headers: { "Content-Type": "application/json" },
            body: JSON.stringify({
                button: selected(),
                name: nameInput.value,
                action: actionSelect.value,
                link: linkInput.value,
            }),
        });
        const data = await response.json();
        if (response.ok) {
            showData(data);
            showForm();
            message.textContent = "Saved";
        } else {
            message.textContent = data.error;
        }
    } catch {
        message.textContent = "Can't reach app.py. Is it running?";
    }
});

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