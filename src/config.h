#pragma once
#include <Arduino.h>
#include <Wire.h>

#define BLYNK_TEMPLATE_ID "TMPL643ZuW4to"
#define BLYNK_TEMPLATE_NAME "Novia Home"

static constexpr uint8_t RELAY_COUNT = 4;
// NodeMCU 1.0 / ESP-12E: D5=GPIO14, D6=GPIO12, D7=GPIO13, D0=GPIO16
static constexpr uint8_t RELAY_PINS[RELAY_COUNT] = {14, 12, 13, 16};
// Tombol dibaca melalui PCF8574, P0..P3 aktif LOW.
static constexpr uint8_t PCF8574_BUTTON_MASK = 0x0F;
static constexpr uint8_t PCF8574_ADDRESS = 0x20;
static constexpr uint8_t I2C_SDA_PIN = 4; // D2
static constexpr uint8_t I2C_SCL_PIN = 5; // D1
static constexpr uint8_t BLYNK_VPINS[RELAY_COUNT] = {0, 1, 2, 3};
static constexpr bool RELAY_ACTIVE_HIGH = true;
static constexpr uint32_t BUTTON_DEBOUNCE_MS = 50;
static constexpr char AP_SSID[] = "N2 IOT";
static constexpr char AP_PASSWORD[] = "12345678";
static constexpr char AP_IP[] = "192.168.4.1";
static constexpr uint16_t WEB_PORT = 80;
static constexpr uint32_t WIFI_RETRY_MS = 15000;
static constexpr uint32_t BLYNK_RETRY_MS = 10000;
static constexpr uint32_t NTP_SYNC_INTERVAL_MS = 3600000UL;
static constexpr char NTP_SERVER[] = "pool.ntp.org";
static constexpr long GMT_OFFSET_SEC = 7L * 3600L;
static constexpr int DAYLIGHT_OFFSET_SEC = 0;
