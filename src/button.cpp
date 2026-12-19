#include "button.h"
#include "config.h"
#include "relay.h"
Button button;
static uint8_t readButtons() {
  Wire.beginTransmission(PCF8574_ADDRESS);
  Wire.write(0xFF); // quasi-bidirectional: release all pins for input
  if (Wire.endTransmission() != 0) return 0xFF;
  Wire.requestFrom((int)PCF8574_ADDRESS, 1);
  if (!Wire.available()) return 0xFF;
  return (uint8_t)Wire.read();
}
void Button::begin() {
  Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN);
  Wire.setClock(100000);
  readButtons();
  uint8_t v = readButtons();
  for (uint8_t i=0;i<4;i++) { raw[i]=stable[i]=(v >> i) & 1; changed[i]=millis(); }
}
void Button::update() {
  uint32_t now=millis();
  uint8_t pins=readButtons();
  for(uint8_t i=0;i<4;i++) {
    bool v=(pins >> i) & 1;
    if(v!=raw[i]) { raw[i]=v; changed[i]=now; }
    if((uint32_t)(now-changed[i])>=BUTTON_DEBOUNCE_MS && stable[i]!=raw[i]) {
      stable[i]=raw[i];
      if(stable[i]==LOW) relay.setRelay(i,!relay.getRelay(i),SRC_BUTTON);
    }
  }
}
