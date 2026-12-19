#pragma once
#include <Arduino.h>
struct ChannelSchedule { bool enabled=false; uint16_t onMinute=0; uint16_t offMinute=0; };
struct ChannelTimer { bool active=false; bool target=false; uint32_t remainingMs=0; uint32_t startedAt=0; };
class Storage {
public:
  void begin(); bool getRelay(uint8_t ch) const; void setRelay(uint8_t ch,bool state);
  String getString(const char* key,const String& fallback=""); void putString(const char* key,const String& value);
  ChannelSchedule getSchedule(uint8_t ch); void setSchedule(uint8_t ch,const ChannelSchedule& s);
  ChannelTimer getTimer(uint8_t ch); void setTimer(uint8_t ch,const ChannelTimer& t); void clearAll();
private:
  bool relayState[4]={false,false,false,false};
  String readValue(const char* key,const String& fallback=""); void writeValue(const char* key,const String& value);
};
extern Storage storage;
