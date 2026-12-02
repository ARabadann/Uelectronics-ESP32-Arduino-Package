#ifndef Pins_Arduino_h
#define Pins_Arduino_h

#include <stdint.h>
#include "soc/soc_caps.h"

#define PIN_BUILT_LED 6
// BUILTIN_LED can be used in new Arduino API digitalWrite() like in Blink.ino
static const uint8_t LED_BUILTIN = PIN_BUILT_LED;
#define BUILTIN_LED LED_BUILTIN  // backward compatibility
#define LED_BUILTIN LED_BUILTIN  // allow testing #ifdef LED_BUILTIN

// Analog pins
// -----------
static const uint8_t A0 = 0;
static const uint8_t A1 = 1;
static const uint8_t A2 = 3;
static const uint8_t A3 = 4;
static const uint8_t A4 = 22;
static const uint8_t A5 = 23;
static const uint8_t A6 = 5;
static const uint8_t A7 = 6;
static const uint8_t A8 = 2;

// Digital pins
// -----------
static const uint8_t D0 = 17;
static const uint8_t D1 = 16;
static const uint8_t D2 = 8;
static const uint8_t D3 = 9;
static const uint8_t D4 = 15;
static const uint8_t D5 = 19;
static const uint8_t D6 = 20;
static const uint8_t D7 = 21;
static const uint8_t D8 = 12;
static const uint8_t D9 = 13;
static const uint8_t D10 = 18;
static const uint8_t D11 = 7;
static const uint8_t D12 = 2;
static const uint8_t D13 = 6;
static const uint8_t D14 = 0;
static const uint8_t D15 = 1;
static const uint8_t D16 = 3;
static const uint8_t D17 = 4;
static const uint8_t D18 = 22;
static const uint8_t D19 = 23;
static const uint8_t D20 = 14;
static const uint8_t D21 = 5;

//UART
static const uint8_t TX = D1;
static const uint8_t RX = D0;


//SPI
static const uint8_t SS = D10;
static const uint8_t MOSI = D11;
static const uint8_t MISO = D12;
static const uint8_t SCK = D13;

//I2C
static const uint8_t SDA = A4; 
static const uint8_t SCL = A5; 
//QWIIC connector
static const uint8_t SDA1 = D13; 
static const uint8_t SCL1 = D11;

// RGB_BUILTIN and RGB_BRIGHTNESS can be used in new Arduino API rgbLedWrite()
#define RGB_BUILTIN    D2
#define BTN_BUILTIN    D3

#endif /* Pins_Arduino_h */
