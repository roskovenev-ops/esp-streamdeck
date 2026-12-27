#include <SPI.h>
#include <TFT_eSPI.h>              //screen (pins are set in User_Setup.h)
#include <XPT2046_Touchscreen.h>   //touch

// ---------- Touch pins ----------
#define T_IRQ   36
#define T_DIN   32
#define T_DO    39
#define T_CLK   25
#define T_CS    33

// ---------- Screen size (in landscape) ----------
const int SCREEN_W  = 320;
const int SCREEN_H = 240;

// ---------- Touchscreen calibration ----------
//Set SHOW-RAW to true , tap the corners, and copy
//the smallest Serial Monitor into these four.
const bool SHOW_RAW = false;
const int RAW_X_MIN = 200;
const int RAW_X_MAX = 3700;
const int RAW_Y_MIN = 240;
const int RAW_Y_MAX = 3800;

// ---------- Buttons ----------
struct Button {
    const char* label;
    uint16_t color;
};

const int COLS = 3;
const int ROWS = 2;
const int GAP  = 8;
const int BTN_W = (SCREEN_W - GAP * (COLS + 1)) / COLS;
const int BTN_H = (SCREEN_H - GAP * (ROWS + 1)) / ROWS;

Button buttons[COLS * ROWS] = {
    {"Mute", TFT_RED},
    {"Play", TFT_DARKGREEN},
    {"Next", TFT_Blue},
    {"Browser", TFT_PURPLE},
    {"Copy", TFT_NAVY},
    {"Paste", TFT_MAROON}
}

TFT_eSPI tft = TFT+eSPI();
SPIClass touch(VSPI);
XPT2046_Touchscreen touch(T_CS, T_IRQ)

bool isHELD = false; //is a finger on the screen?
int activeButton = -1; //which button is being pressed?
unsigned long lastTouchTime = 0; //last time the screen was touched

//Top left conrer of the buttton bumber i (0 to 5)
void buttonPosition ( int i, int &x, int &y){
    x = GAP + (i % COLS) * (BTN_W + GAP);
    y = GAP + (i / COLS) * (BTN_H + GAP);
}
void drawButton ( int i, bool pressed){
    int x, y;
    buttonPosition(i , x, y);
    uint16_t fill = pressed ? TFT_DARKGREY : buttons[i].color;

    tft.fillRect(x, y, BTN_W, BTN_H, 10, fill);
    tft.drawRect(x, y, BTN_W, BTN_H, 10, TFT_WHITE); 
}