#pragma once
#include <Arduino.h>
#include <EEPROM.h>
struct ChannelSchedule { bool enabled=false; uint16_t onMinute=0; uint16_t offMinute=0; };
struct ChannelTimer { bool active=false; bool target=false; uint32_t remainingMs=0; uint32_t startedAt=0; };
class Storage {
public:
  void begin(); bool getRelay(uint8_t ch) const; void setRelay(uint8_t ch,bool state);
  String getString(const char* key,const String& fallback=""); void putString(const char* key,const String& value);
  ChannelSchedule getSchedule(uint8_t ch); void setSchedule(uint8_t ch,const ChannelSchedule& s);
  ChannelTimer getTimer(uint8_t ch); void setTimer(uint8_t ch,const ChannelTimer& t); void clearAll();
private:
  struct Data {
    uint32_t magic; bool relay[4]; bool scheduleEnabled[4]; uint16_t scheduleOn[4],scheduleOff[4];
    bool timerActive[4],timerTarget[4]; uint32_t timerRemaining[4];
    char wifiSsid[33],wifiPass[65],blynkToken[65]; char channelName[4][21];
  } data{};
  void save();
};
extern Storage storage;
