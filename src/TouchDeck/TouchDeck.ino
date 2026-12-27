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
SPIClass touchSPI(VSPI);
XPT2046_Touchscreen touch(T_CS, T_IRQ);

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
//returns true if touched and gives the possiotion in pixels
bool readTouch( int &x, int &y){
    if(!touch.touched()){
        return false;
    }
    TS_Point p = touch.getPoint();
    if (SHOW_RAW){
        Serial.printf("RAW x=%d y=%d\n", p.x, p.y);
    }
    x = constrain( map(p.x, RAW_X_MIN, RAW_X_MAX, 0 ,SCREEN_W - 1), 0 , SCREEN_W - 1);
    y = constrain (map(p.y, RAW_Y_MIN, RAW_Y_MAX, 0 ,SCREEN_H -1 ), 0 , SCREEN_H - 1);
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

    touchSPI.begin(T_CLK , T_DO , T_DIN , T_CS);
    touch.begin(touchSPI);
    touch.setRotation(1); //landscape

    tft.init();
    tft.setRotation(1); //landscape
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