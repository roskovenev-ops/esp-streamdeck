#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>      // screen
#include <XPT2046_Touchscreen.h>   // touch
#include <Preferences.h>           // remembers the touch calibration

// ---------- Pins (change them here) ----------
#define TFT_CS    17
#define TFT_DC    16
#define TFT_RST    5
#define TFT_LED   32
#define TOUCH_CS  21
#define PIN_SCK   18    // shared by screen and touch
#define PIN_MISO  19    // shared
#define PIN_MOSI  23    // shared

// ---------- Screen size (in landscape) ----------
const int SCREEN_W  = 320;
const int SCREEN_H = 240;

// Set to true and upload to calibrate the touch again
const bool RECALIBRATE = false;

// ---------- Buttons ----------
struct Button {
    char label[12];
    uint16_t color;
};

const int COLS = 3;
const int ROWS = 2;
const int GAP  = 8;
const int BTN_W = (SCREEN_W - GAP * (COLS + 1)) / COLS;
const int BTN_H = (SCREEN_H - GAP * (ROWS + 1)) / ROWS;

Button buttons[COLS * ROWS] = {
    {"Mute", ILI9341_RED},
    {"Play", ILI9341_DARKGREEN},
    {"Next", ILI9341_BLUE},
    {"Browser", ILI9341_PURPLE},
    {"Copy", ILI9341_NAVY},
    {"Paste", ILI9341_MAROON}
};

Adafruit_ILI9341 tft(TFT_CS, TFT_DC, TFT_RST);
XPT2046_Touchscreen touch(TOUCH_CS);

int16_t cal[4];    // raw touch values at the two calibration points

bool isHeld = false; //is a finger on the screen?
int activeButton = -1; //which button is being pressed?
unsigned long lastTouchMs = 0; //last time the screen was touched

//Top left conrer of the buttton bumber i (0 to 5)
void buttonPosition ( int i, int &x, int &y){
    x = GAP + (i % COLS) * (BTN_W + GAP);
    y = GAP + (i / COLS) * (BTN_H + GAP);
}
void drawButton ( int i, bool pressed){
    int x, y;
    buttonPosition(i , x, y);
    uint16_t fill = pressed ? ILI9341_DARKGREY : buttons[i].color;

    tft.fillRoundRect(x, y, BTN_W, BTN_H, 10, fill);
    tft.drawRoundRect(x, y, BTN_W, BTN_H, 10, ILI9341_WHITE);
    int len = strlen(buttons[i].label);
    int size = len <= 7 ? 2 : 1;   // smaller text for long names
    tft.setTextColor(ILI9341_WHITE);
    tft.setTextSize(size);
    tft.setCursor(x + (BTN_W - len * 6 * size) / 2, y + (BTN_H - 8 * size) / 2);
    tft.print(buttons[i].label);
}

char incoming[32];        // text arriving from the PC
int incomingLen = 0;

// "N1:Music" renames button 1
void handleMessage(){
    if (incomingLen < 3 || incoming[0] != 'N' || incoming[2] != ':') return;
    int i = incoming[1] - '1';
    if (i < 0 || i >= COLS * ROWS) return;
    strlcpy(buttons[i].label, incoming + 3, sizeof(buttons[i].label));
    drawButton(i, false);
}

void readFromPC(){
    while (Serial.available()){
        char c = Serial.read();
        if (c == '\n'){
            incoming[incomingLen] = '\0';
            handleMessage();
            incomingLen = 0;
        } else if (incomingLen < (int)sizeof(incoming) - 1){
            incoming[incomingLen++] = c;
        }
    }
}
// waits for one tap and returns the raw touch values
TS_Point waitForTap(){
    while (touch.touched()) delay(10);
    while (!touch.touched()) delay(10);
    delay(50);
    TS_Point p = touch.getPoint();
    int t = p.x; p.x = p.y; p.y = t;
    while (touch.touched()) delay(10);
    delay(200);
    return p;
}

void drawTarget(int x, int y){
    tft.fillScreen(ILI9341_BLACK);
    tft.fillCircle(x, y, 6, ILI9341_WHITE);
    tft.setTextColor(ILI9341_WHITE);
    tft.setTextSize(2);
    tft.setCursor(100, 112);
    tft.print("Tap the dot");
}

// loads the saved calibration, or asks for two taps once
void setupTouch(){
    Preferences prefs;
    prefs.begin("touchdeck", false);

    if (!RECALIBRATE && prefs.getBytesLength("tapcal") == sizeof(cal)){
        prefs.getBytes("tapcal", cal, sizeof(cal));
    } else {
        do {
            drawTarget(20, 20);
            TS_Point a = waitForTap();
            drawTarget(SCREEN_W - 20, SCREEN_H - 20);
            TS_Point b = waitForTap();
            cal[0] = a.x; cal[1] = a.y; cal[2] = b.x; cal[3] = b.y;
        } while (abs(cal[2] - cal[0]) < 1000 || abs(cal[3] - cal[1]) < 1000);  // bad taps: try again
        prefs.putBytes("tapcal", cal, sizeof(cal));
        tft.fillScreen(ILI9341_BLACK);
    }
    prefs.end();
}

//returns true if touched, and gives the position in pixels
bool readTouch(int &x, int &y){
    if (!touch.touched()) return false;
    TS_Point p = touch.getPoint();
    int t = p.x; p.x = p.y; p.y = t;
    x = constrain(map(p.x, cal[0], cal[2], 20, SCREEN_W - 20), 0, SCREEN_W - 1);
    y = constrain(map(p.y, cal[1], cal[3], 20, SCREEN_H - 20), 0, SCREEN_H - 1);
    return true;
}

//Which button is at this point? -1 menas none
int findButton (int tx, int ty){
    for ( int i=0 ; i < COLS * ROWS; i++){
        int x, y ;
        buttonPosition(i, x, y);
        if( tx >=x && tx < x + BTN_W && ty >= y && ty < y + BTN_H){
            return i;
        }
    }
    return -1;
}
void setup(){
    Serial.begin(115200);


    pinMode(TFT_LED, OUTPUT);
    digitalWrite(TFT_LED, HIGH);   // backlight on
    pinMode(TOUCH_CS, OUTPUT);
    digitalWrite(TOUCH_CS, HIGH);  // keep touch quiet while the screen starts

    SPI.begin(PIN_SCK, PIN_MISO, PIN_MOSI);
    tft.begin(10000000);           // 10 MHz is safe on breadboards
    tft.setRotation(1);            // landscape
    touch.begin(SPI);
    touch.setRotation(1);
    tft.fillScreen(ILI9341_BLACK);
    setupTouch();

    for(int i=0 ; i < COLS * ROWS; i++){
        drawButton(i, false);
    }
    Serial.println("READY");
}
void loop(){
    int x, y;
    readFromPC();

    if(readTouch(x, y)){
        lastTouchMs = millis();

        if(!isHeld){
            isHeld = true;
            activeButton = findButton(x, y);
            if (activeButton >= 0){
                drawButton(activeButton, true);
                Serial.print("B");
                Serial.println(activeButton + 1); // B1 to B6
            }
        }
    } else if ( isHeld && millis() - lastTouchMs > 80){
        //finger has been off long enough
        if(activeButton >= 0) drawButton(activeButton, false);
        isHeld = false;
        activeButton = -1;
    }
    delay(10);
}