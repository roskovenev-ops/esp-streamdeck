#include <SPI.h>
#include <TFT_eSPI.h>      // screen AND touch (pins are set in User_Setup.h)
#include <Preferences.h>   // remembers the touch calibration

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
    {"Mute", TFT_RED},
    {"Play", TFT_DARKGREEN},
    {"Next", TFT_BLUE},
    {"Browser", TFT_PURPLE},
    {"Copy", TFT_NAVY},
    {"Paste", TFT_MAROON}
};

TFT_eSPI tft = TFT_eSPI();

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
    uint16_t fill = pressed ? TFT_DARKGREY : buttons[i].color;

    tft.fillRoundRect(x, y, BTN_W, BTN_H, 10, fill);
    tft.drawRoundRect(x, y, BTN_W, BTN_H, 10, TFT_WHITE);
    tft.setTextColor(TFT_WHITE, fill);
    tft.setTextDatum(MC_DATUM);    //center text
    tft.drawString(buttons[i].label, x + BTN_W / 2 , y + BTN_H /2 , 2);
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
//returns true if touched, and gives the position in pixels
bool readTouch(int &x, int &y){
    uint16_t tx, ty;
    if (!tft.getTouch(&tx, &ty)) return false;
    x = tx;
    y = ty;
    return true;
}

// loads the saved calibration, or asks you to tap the corners once
void setupTouch(){
    uint16_t cal[5];
    Preferences prefs;
    prefs.begin("touchdeck", false);

    if (!RECALIBRATE && prefs.getBytesLength("cal") == sizeof(cal)){
        prefs.getBytes("cal", cal, sizeof(cal));
    } else {
        tft.fillScreen(TFT_BLACK);
        tft.setTextColor(TFT_WHITE, TFT_BLACK);
        tft.setTextDatum(MC_DATUM);
        tft.drawString("Tap each corner arrow", SCREEN_W / 2, SCREEN_H / 2, 2);
        tft.calibrateTouch(cal, TFT_WHITE, TFT_BLACK, 15);
        prefs.putBytes("cal", cal, sizeof(cal));
    }
    prefs.end();
    tft.setTouch(cal);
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


    tft.init();
    tft.setRotation(1); //landscape
    setupTouch();
    tft.fillScreen(TFT_BLACK);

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