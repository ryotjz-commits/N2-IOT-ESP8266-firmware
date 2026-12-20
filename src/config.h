#pragma once
#include <Arduino.h>
#include <Wire.h>

#define BLYNK_TEMPLATE_ID "TMPL643ZuW4to"
#define BLYNK_TEMPLATE_NAME "Novia Home"

// ESP8266 NodeMCU (D-pin aliases)
static constexpr uint8_t RELAY_COUNT = 4;
static constexpr uint8_t RELAY_PINS[RELAY_COUNT] = {D5, D6, D7, D0};
static constexpr uint8_t I2C_SDA_PIN = D2;
static constexpr uint8_t I2C_SCL_PIN = D1;
static constexpr uint8_t PCF8574_ADDRESS = 0x20; // A0/A1/A2 ke GND
static constexpr bool PCF8574_ENABLED = false; // Ubah true setelah modul PCF8574 terpasang
static constexpr uint8_t BUTTON_PINS[RELAY_COUNT] = {0, 1, 2, 3}; // P0..P3
static constexpr uint8_t BLYNK_VPINS[RELAY_COUNT] = {0, 1, 2, 3};
static constexpr bool RELAY_ACTIVE_HIGH = true;
static constexpr uint32_t BUTTON_DEBOUNCE_MS = 50;
static constexpr char AP_SSID[] = "N2-IOT-ESP82";
static constexpr char AP_PASSWORD[] = "NN071010";
static constexpr uint16_t WEB_PORT = 80;
static constexpr uint32_t WIFI_RETRY_MS = 15000;
static constexpr uint32_t BLYNK_RETRY_MS = 60000UL;
static constexpr char NTP_SERVER[] = "pool.ntp.org";
static constexpr long GMT_OFFSET_SEC = 7L * 3600L;
static constexpr int DAYLIGHT_OFFSET_SEC = 0;
