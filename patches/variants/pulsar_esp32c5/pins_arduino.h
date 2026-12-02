/*
 * UNIT PULSAR ESP32-C5 SENSE (UE0134) - Arduino variant
 * Source of truth: unit_pinout_v1_2_3_ue0134_devlab_pulsar_esp32_c5_en.pdf
 *
 * Copyright (c) 2026 UNIT Electronics
 * SPDX-License-Identifier: LGPL-2.1-or-later
 */
#ifndef Pins_Arduino_h
#define Pins_Arduino_h

#include <stdint.h>
#include "soc/soc_caps.h"

// Built-in LEDs
// -------------
// LED_BUILTIN is the plain LED on D13 (GPIO27), shared with SPI SCK as on an Arduino Nano.
#define PIN_LED 27
static const uint8_t LED_BUILTIN = PIN_LED;
#define BUILTIN_LED LED_BUILTIN  // backward compatibility
#define LED_BUILTIN LED_BUILTIN  // allow testing #ifdef LED_BUILTIN

// WS2812 RGB LED on D2 (GPIO0). Use with rgbLedWrite(RGB_BUILTIN, r, g, b) or digitalWrite(RGB_BUILTIN, HIGH).
#define PIN_RGB_LED 0
#define RGB_BUILTIN (SOC_GPIO_PIN_COUNT + PIN_RGB_LED)
#define RGB_BRIGHTNESS 64

// BOOT button on D3 (GPIO28), strapping pin, active LOW.
// BOOT_PIN (= 28 on ESP32-C5) is already provided by the core in esp32-hal.h.
#define BTN_BUILTIN 28

// Digital pins (Arduino Nano layout)
// D8/D9 are the native USB D-/D+ (GPIO13/GPIO14); D14 and D20 are not exposed.
// ----------------------------------
static const uint8_t D0 = 12;   // U0RXD
static const uint8_t D1 = 11;   // U0TXD
static const uint8_t D2 = 0;    // NEOPIXEL DIN
static const uint8_t D3 = 28;   // BOOT, strapping pin
static const uint8_t D4 = 9;
static const uint8_t D5 = 23;   // microSD CS
static const uint8_t D6 = 24;   // MAX17048 QSTRT through solder pad
static const uint8_t D7 = 25;   // BQ24074 PGOOD through solder pad
static const uint8_t D10 = 10;  // SS (J20)
static const uint8_t D11 = 7;   // MOSI
static const uint8_t D12 = 26;  // MISO
static const uint8_t D13 = 27;  // SCK, LED_BUILTIN
static const uint8_t D15 = 1;   // A1, QWIIC SDA
static const uint8_t D16 = 4;   // A2
static const uint8_t D17 = 5;   // A3
static const uint8_t D18 = 2;   // A4, sensor SDA
static const uint8_t D19 = 3;   // A5, sensor SCL
static const uint8_t D21 = 6;   // A6, QWIIC SCL, VCNL4040 INT through solder pad

// Analog pins (ADC1). A0 is the VBAT position and is not an analog input.
// -----------
static const uint8_t A1 = 1;  // ADC1_CH0
static const uint8_t A2 = 4;  // ADC1_CH3
static const uint8_t A3 = 5;  // ADC1_CH4
static const uint8_t A4 = 2;  // ADC1_CH1
static const uint8_t A5 = 3;  // ADC1_CH2
static const uint8_t A6 = 6;  // ADC1_CH5

// UART0
static const uint8_t TX = D1;
static const uint8_t RX = D0;

// USB Serial/JTAG
// static const uint8_t USB_DM = 13;
// static const uint8_t USB_DP = 14;

// SPI (shared by microSD and the J20 connector)
static const uint8_t SS = D10;
static const uint8_t MOSI = D11;
static const uint8_t MISO = D12;
static const uint8_t SCK = D13;
#define SDCARD_CS D5

// I2C
// Wire: onboard sensor block (LPS22HB 0x5C, VCNL4040 0x60, MMC5603NJ 0x30, FHT40 0x44, MAX17048 0x36)
static const uint8_t SDA = D18;
static const uint8_t SCL = D19;
// QWIIC connector (no onboard pull-ups): Wire.begin(SDA_QWIIC, SCL_QWIIC)
static const uint8_t SDA_QWIIC = D15;
static const uint8_t SCL_QWIIC = D21;

// Wire1 is the ESP32-C5 LP I2C peripheral; its pins are fixed to GPIO2/GPIO3 (the sensor block).
// To use the sensors and QWIIC at the same time:
//   Wire1.begin();                        // sensors on GPIO2/GPIO3
//   Wire.begin(SDA_QWIIC, SCL_QWIIC);     // QWIIC on GPIO1/GPIO6
static const uint8_t LP_SDA = 2;
static const uint8_t LP_SCL = 3;
#define WIRE1_PIN_DEFINED
#define SDA1 LP_SDA
#define SCL1 LP_SCL

// LP UART pins are fixed on ESP32-C5
static const uint8_t LP_RX = 4;
static const uint8_t LP_TX = 5;

#endif /* Pins_Arduino_h */
