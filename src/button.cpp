#include "button.h"
#include "config.h"
#include "relay.h"
#include <Wire.h>

Button button;

void Button::begin() {
  rawMask = stableMask = 0xFF;
  changedAt = millis();
  lastPoll = 0;
  lastErrorLog = 0;

  if (!PCF8574_ENABLED) {
    detected = false;
    Serial.println("[PCF8574] Dinonaktifkan di config.h; tombol eksternal dilewati.");
    return;
  }

  Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN);
  Wire.setClock(100000);
  Wire.beginTransmission(PCF8574_ADDRESS);
  Wire.write(0xFF); // Semua port sebagai input dengan pull-up internal PCF8574.
  uint8_t err = Wire.endTransmission();
  if (err) {
    Serial.printf("[PCF8574] Tidak terdeteksi di 0x%02X (error %u). Periksa VCC, GND, SDA, SCL, dan alamat A0-A2.\n", PCF8574_ADDRESS, err);
    detected = false;
  } else {
    Serial.printf("[PCF8574] Terdeteksi di 0x%02X.\n", PCF8574_ADDRESS);
    detected = true;
  }
}

void Button::update() {
  if (!PCF8574_ENABLED || !detected) return;
  // Polling periodik, bukan setiap iterasi loop.
  uint32_t now = millis();
  if ((uint32_t)(now - lastPoll) < 10UL) return;
  lastPoll = now;

  uint8_t count = Wire.requestFrom((uint8_t)PCF8574_ADDRESS, (uint8_t)1);
  if (count != 1 || !Wire.available()) {
    detected = false;
    if (lastErrorLog == 0 || (uint32_t)(now - lastErrorLog) >= 5000UL) {
      Serial.printf("[PCF8574] Pembacaan gagal di 0x%02X; tombol sementara dinonaktifkan.\n", PCF8574_ADDRESS);
      lastErrorLog = now;
    }
    return;
  }
  detected = true;
  uint8_t value = Wire.read();
  if (value != rawMask) {
    rawMask = value;
    changedAt = now;
  }
  if ((uint32_t)(now - changedAt) >= BUTTON_DEBOUNCE_MS && stableMask != rawMask) {
    uint8_t pressed = (uint8_t)(stableMask & (uint8_t)~rawMask);
    stableMask = rawMask;
    for (uint8_t i = 0; i < 4; i++) {
      if (pressed & (1U << i)) relay.setRelay(i, !relay.getRelay(i), SRC_BUTTON);
    }
  }
}
