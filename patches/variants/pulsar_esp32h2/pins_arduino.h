

#ifndef Pins_Arduino_h
#define Pins_Arduino_h

#include <stdint.h>
#include "soc/soc_caps.h"

#define PIN_BUILT_LED 4
// BUILTIN_LED can be used in new Arduino API digitalWrite() like in Blink.ino
static const uint8_t LED_BUILTIN = PIN_BUILT_LED;
#define BUILTIN_LED LED_BUILTIN  // backward compatibility
#define LED_BUILTIN LED_BUILTIN  // allow testing #ifdef LED_BUILTIN

// Analog pins
// -----------
static const uint8_t A1 = 1;
static const uint8_t A2 = 2;
static const uint8_t A3 = 3;
static const uint8_t A4 = 5;


// Digital pins
// -----------
static const uint8_t D0 = 23;
static const uint8_t D1 = 24;
static const uint8_t D2 = 8;
static const uint8_t D3 = 9;
static const uint8_t D4 = 10;
static const uint8_t D5 = 11;
static const uint8_t D6 = 13;
static const uint8_t D7 = 14;
static const uint8_t D8 = 26;
static const uint8_t D9 = 27;
static const uint8_t D10 = 25;
static const uint8_t D11 = 5;
static const uint8_t D12 = 0;
static const uint8_t D13 = 4;
static const uint8_t D15 = 1;
static const uint8_t D16 = 2;
static const uint8_t D17 = 3;
static const uint8_t D18 = 12;
static const uint8_t D19 = 22;

//UART
static const uint8_t TX = D1;
static const uint8_t RX = D0;


//SPI
static const uint8_t SS = D10;
static const uint8_t MOSI = D11;
static const uint8_t MISO = D12;
static const uint8_t SCK = D13;

//I2C//QWIIC connector
static const uint8_t SDA = 12; 
static const uint8_t SCL = 22; 


// RGB_BUILTIN and RGB_BRIGHTNESS can be used in new Arduino API rgbLedWrite()
#define RGB_BUILTIN    D2
#define BTN_BUILTIN    D3

#endif /* Pins_Arduino_h */
