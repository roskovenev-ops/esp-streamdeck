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
    uint8_t color;    // number in the RGB list below
    uint8_t icon;     // 0 = no icon
};

// black, white, red, green, blue, purple, navy, maroon, orange, yellow, gray
const uint8_t RGB[][3] = {{0,0,0},{255,255,255},{200,36,28},{16,107,43},{23,64,196},
    {113,32,125},{20,35,92},{116,21,38},{224,108,0},{242,194,0},{91,97,107}};
const int COLOR_COUNT = 11;

const int COLS = 3;
const int ROWS = 2;
const int GAP  = 8;
const int BTN_W = (SCREEN_W - GAP * (COLS + 1)) / COLS;
const int BTN_H = (SCREEN_H - GAP * (ROWS + 1)) / ROWS;

Button buttons[COLS * ROWS] = {
    {"Browser", 2, 1}, {"Copy", 3, 2}, {"Paste", 4, 3},
    {"Previous", 5, 4}, {"Pause", 6, 5}, {"Next", 7, 6}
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
void frame(int x, int y, int w, int h, uint16_t c){
    tft.drawRect(x, y, w, h, c);
    tft.drawRect(x + 1, y + 1, w - 2, h - 2, c);
}
void ring(int x, int y, int r, uint16_t c){
    tft.drawCircle(x, y, r, c);
    tft.drawCircle(x, y, r - 1, c);
}
void thickLine(int x1, int y1, int x2, int y2, uint16_t c){
    tft.drawLine(x1, y1, x2, y2, c);
    if (y1 == y2) tft.drawLine(x1, y1 + 1, x2, y2 + 1, c);
    else tft.drawLine(x1 + 1, y1, x2 + 1, y2, c);
}

// icons are 32 x 32 pixels, (x, y) is the top left corner
void drawIcon(int icon, int x, int y, uint16_t c){
    switch (icon){
        case 1:  // globe
            ring(x+16, y+16, 13, c);
            thickLine(x+3, y+16, x+29, y+16, c);
            frame(x+10, y+5, 12, 22, c);
            break;
        case 2:  // copy
            frame(x+5, y+4, 16, 20, c);
            frame(x+11, y+9, 16, 20, c);
            break;
        case 3:  // paste
            frame(x+6, y+5, 20, 24, c);
            tft.fillRect(x+11, y+2, 10, 6, c);
            thickLine(x+11, y+15, x+21, y+15, c);
            thickLine(x+11, y+21, x+21, y+21, c);
            break;
        case 4:  // previous
            tft.fillRect(x+5, y+7, 4, 18, c);
            tft.fillTriangle(x+18, y+7, x+18, y+25, x+9, y+16, c);
            tft.fillTriangle(x+27, y+7, x+27, y+25, x+18, y+16, c);
            break;
        case 5:  // play
            tft.fillTriangle(x+4, y+6, x+4, y+26, x+17, y+16, c);
            tft.fillRect(x+20, y+6, 4, 20, c);
            tft.fillRect(x+26, y+6, 4, 20, c);
            break;
        case 6:  // next
            tft.fillTriangle(x+5, y+7, x+5, y+25, x+14, y+16, c);
            tft.fillTriangle(x+14, y+7, x+14, y+25, x+23, y+16, c);
            tft.fillRect(x+23, y+7, 4, 18, c);
            break;
        case 7:  // mute
            tft.fillRect(x+4, y+12, 6, 8, c);
            tft.fillTriangle(x+8, y+16, x+18, y+5, x+18, y+27, c);
            thickLine(x+21, y+12, x+29, y+20, c);
            thickLine(x+29, y+12, x+21, y+20, c);
            break;
        case 8:  // louder
            tft.fillRect(x+4, y+12, 6, 8, c);
            tft.fillTriangle(x+8, y+16, x+18, y+5, x+18, y+27, c);
            thickLine(x+21, y+16, x+29, y+16, c);
            thickLine(x+25, y+12, x+25, y+20, c);
            break;
        case 9:  // quieter
            tft.fillRect(x+4, y+12, 6, 8, c);
            tft.fillTriangle(x+8, y+16, x+18, y+5, x+18, y+27, c);
            thickLine(x+21, y+16, x+29, y+16, c);
            break;
        case 10:  // camera
            frame(x+3, y+10, 26, 18, c);
            tft.fillRect(x+10, y+6, 12, 4, c);
            ring(x+16, y+19, 6, c);
            break;
        case 11:  // lock
            ring(x+16, y+12, 7, c);
            tft.fillRect(x+7, y+15, 18, 14, c);
            break;
        case 12:  // keyboard
            frame(x+2, y+8, 28, 17, c);
            tft.fillRect(x+6, y+12, 3, 3, c);
            tft.fillRect(x+12, y+12, 3, 3, c);
            tft.fillRect(x+18, y+12, 3, 3, c);
            tft.fillRect(x+24, y+12, 3, 3, c);
            tft.fillRect(x+9, y+19, 14, 3, c);
            break;
        case 13:  // window
            frame(x+4, y+5, 24, 22, c);
            tft.fillRect(x+4, y+5, 24, 6, c);
            break;
        case 14:  // heart
            tft.fillCircle(x+10, y+11, 6, c);
            tft.fillCircle(x+22, y+11, 6, c);
            tft.fillTriangle(x+4, y+13, x+28, y+13, x+16, y+29, c);
            break;
        case 15:  // star
            tft.fillTriangle(x+16, y+2, x+5, y+23, x+27, y+23, c);
            tft.fillTriangle(x+16, y+30, x+5, y+9, x+27, y+9, c);
            break;
    }
}

void drawButton(int i, bool pressed){
    int x, y;
    buttonPosition(i, x, y);
    Button &b = buttons[i];
    const uint8_t *rgb = RGB[pressed ? 10 : b.color];
    uint16_t fill = tft.color565(rgb[0], rgb[1], rgb[2]);
    // dark text on white, orange and yellow
    bool light = !pressed && (b.color == 1 || b.color == 8 || b.color == 9);
    uint16_t ink = light ? ILI9341_BLACK : ILI9341_WHITE;

    tft.fillRoundRect(x, y, BTN_W, BTN_H, 10, fill);
    tft.drawRoundRect(x, y, BTN_W, BTN_H, 10, ILI9341_WHITE);

    int len = strlen(b.label);
    int size = len <= 7 ? 2 : 1;
    int textY = b.icon ? y + 24 : y + (BTN_H - 8 * size) / 2;
    tft.setTextColor(ink);
    tft.setTextSize(size);
    tft.setCursor(x + (BTN_W - len * 6 * size) / 2, textY);
    tft.print(b.label);
    drawIcon(b.icon, x + (BTN_W - 32) / 2, y + 54, ink);
}

char incoming[32];        // text arriving from the PC
int incomingLen = 0;

// "S1:2,1,Browser" = button 1, color 2, icon 1, name Browser
void handleMessage(){
    int n, color, icon, start = 0;
    if (sscanf(incoming, "S%d:%d,%d,%n", &n, &color, &icon, &start) != 3 || start == 0) return;
    if (n < 1 || n > COLS * ROWS || color < 0 || color >= COLOR_COUNT) return;
    Button &b = buttons[n - 1];
    b.color = color;
    b.icon = icon;
    strlcpy(b.label, incoming + start, sizeof(b.label));
    drawButton(n - 1, false);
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
    int t = p.x; p.x = p.y; p.y = t;   // this screen has X and Y swapped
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

    if (!RECALIBRATE && prefs.getBytesLength("tapswap") == sizeof(cal)){
        prefs.getBytes("tapswap", cal, sizeof(cal));
    } else {
        do {
            drawTarget(20, 20);
            TS_Point a = waitForTap();
            drawTarget(SCREEN_W - 20, SCREEN_H - 20);
            TS_Point b = waitForTap();
            cal[0] = a.x; cal[1] = a.y; cal[2] = b.x; cal[3] = b.y;
        } while (abs(cal[2] - cal[0]) < 1000 || abs(cal[3] - cal[1]) < 1000);  // bad taps: try again
        prefs.putBytes("tapswap", cal, sizeof(cal));
        tft.fillScreen(ILI9341_BLACK);
    }
    prefs.end();
}

//returns true if touched, and gives the position in pixels
bool readTouch(int &x, int &y){
    if (!touch.touched()) return false;
    TS_Point p = touch.getPoint();
    int t = p.x; p.x = p.y; p.y = t;   // this screen has X and Y swapped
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