#define USER_SETUP_INFO "TouchDeck"

#define ILI9341_DRIVER         //try changing this to ILI9341_2_DRIVER if you have a 2.8" display

#define TFT_MISO 19
#define TFT_MOSI 23
#define TFT_SCLK 18
#define TFT_CS   17
#define TFT_DC   16
#define TFT_RST  5

#define TFT_BL 32               // backlight
#define TFT_BACKLIGHT_ON HIGH

#define LOAD_GLCD
#define LOAD_FONT2

#define TOUCH_CS 21             // T_CS

#define SPI_FREQUENCY       27000000
#define SPI_READ_FREQUENCY  20000000
#define SPI_TOUCH_FREQUENCY  2500000