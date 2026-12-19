#include "button.h"
#include "config.h"
#include "relay.h"
#include <Wire.h>
Button button;
void Button::begin(){ Wire.begin(I2C_SDA_PIN,I2C_SCL_PIN); Wire.beginTransmission(PCF8574_ADDRESS); Wire.write(0xFF); uint8_t err=Wire.endTransmission(); if(err)Serial.printf("[PCF8574] Tidak terdeteksi di 0x%02X (error %u)\n",PCF8574_ADDRESS,err); rawMask=stableMask=0xFF; changedAt=millis(); }
void Button::update(){ Wire.requestFrom((uint8_t)PCF8574_ADDRESS,(uint8_t)1); if(!Wire.available())return; uint8_t v=Wire.read();uint32_t now=millis();if(v!=rawMask){rawMask=v;changedAt=now;}if((uint32_t)(now-changedAt)>=BUTTON_DEBOUNCE_MS && stableMask!=rawMask){uint8_t pressed=(uint8_t)(stableMask & (uint8_t)~rawMask);stableMask=rawMask;for(uint8_t i=0;i<4;i++)if(pressed&(1<<i))relay.setRelay(i,!relay.getRelay(i),SRC_BUTTON);}}
