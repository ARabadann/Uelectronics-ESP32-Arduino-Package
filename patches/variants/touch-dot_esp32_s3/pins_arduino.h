#ifndef Pins_Arduino_h
#define Pins_Arduino_h

#include <stdint.h>
#include "soc/soc_caps.h"

#define USB_VID 0x303a
#define USB_PID 0x1001

#define PIN_BUILT_LED 7
// BUILTIN_LED can be used in new Arduino API digitalWrite() like in Blink.ino
static const uint8_t LED_BUILTIN = PIN_BUILT_LED;
#define BUILTIN_LED LED_BUILTIN  // backward compatibility
#define LED_BUILTIN LED_BUILTIN  // allow testing #ifdef LED_BUILTIN
#define RGB_BRIGHTNESS 64

//UART
// -----------
static const uint8_t TX = 43;
static const uint8_t RX = 44;

static const uint8_t TX1 = 17;
static const uint8_t RX1 = 18;

//I2C//QWIIC connector
// -----------
static const uint8_t SDA = 5;
static const uint8_t SCL = 6;

// Analog pins
// -----------
static const uint8_t A0 = 1;
static const uint8_t A1 = 2;
static const uint8_t A2 = 3;
static const uint8_t A3 = 4;
static const uint8_t A4 = 5;
static const uint8_t A5 = 6;
static const uint8_t A6 = 7;
static const uint8_t A7 = 8;
static const uint8_t A8 = 9;

// Digital pins
// -----------
static const uint8_t D0 = 43;
static const uint8_t D1 = 44;
static const uint8_t D2 = 11;
static const uint8_t D3 = 17;
static const uint8_t D4 = 18;
static const uint8_t D10 = 10;
static const uint8_t D11 = 9;
static const uint8_t D12 = 8;
static const uint8_t D13 = 7;
static const uint8_t D14 = 21;  //(SD_CS) Chip Select for Micro SD
static const uint8_t D15 = 33;
static const uint8_t D16 = 34;
static const uint8_t D17 = 35;
static const uint8_t D18 = 36;
static const uint8_t D19 = 37;
static const uint8_t D20 = 38;

//JTAG & Digital Pins
// -----------
static const uint8_t D21 = 39;
static const uint8_t D22 = 40;
static const uint8_t D23 = 41;
static const uint8_t D24 = 42;
static const uint8_t D25 = 45;

//PDM & Digital Pins
// -----------
static const uint8_t D27 = 47;
static const uint8_t D28 = 48;

//Boot & Digital Pins
// -----------
static const uint8_t D29 = 0;

//Touch Pins
// -----------
static const uint8_t T1 = 1;
static const uint8_t T2 = 2;
static const uint8_t T3 = 3;
static const uint8_t T4 = 4;
static const uint8_t T5 = 5;
static const uint8_t T6 = 6;
static const uint8_t T7 = 7;
static const uint8_t T8 = 8;
static const uint8_t T9 = 9;
static const uint8_t T10 = 10;
static const uint8_t T11 = 11;


//SPI
// -----------
static const uint8_t SS = D10;
static const uint8_t MOSI = D11;
static const uint8_t MISO = D12;
static const uint8_t SCK = D13;

// RGB_BUILTIN and RGB_BRIGHTNESS can be used in new Arduino API rgbLedWrite()
// -----------
#define RGB_BUILTIN    D25
#define BTN_BUILTIN    D13

#endif /* Pins_Arduino_h */
