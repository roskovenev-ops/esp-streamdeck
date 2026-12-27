#define USER_SETUP_INFO "TouchDeck"

#define ILI9341_DRIVER.         //try changing this to ILI9341_2_DRIVER if you have a 2.8" display

#define TFT_MISO 12
#define TFT_MOSI 13
#define TFT_SCLK 14
#define TFT_CS   15
#define TFT_DC   2
#define TFT_RST  -1

#define TFT_BL 21               // backlight
#define TFT_BACKLIGHT_ON HIGH

#define LOAD_GLCD
#define LOAD_FONT2

#define USE_HSPI_PORT // screen uses HSPI , touch uses VSPI

#define SPI_FREQUENCY       27000000
#define SPI_READ_FREQUENCY  20000000
