#include "storage.h"
static const uint32_t STORAGE_MAGIC=0x4E32494FUL;
Storage storage;
void Storage::save(){ EEPROM.put(0,data); EEPROM.commit(); }
void Storage::begin(){ EEPROM.begin(1024); EEPROM.get(0,data); if(data.magic!=STORAGE_MAGIC){ data=Data{}; data.magic=STORAGE_MAGIC; save(); } }
bool Storage::getRelay(uint8_t ch) const{return ch<4?data.relay[ch]:false;}
void Storage::setRelay(uint8_t ch,bool v){if(ch>=4)return;data.relay[ch]=v;save();}
String Storage::getString(const char* key,const String& fallback){String k(key); if(k=="wifi_ssid")return data.wifiSsid; if(k=="wifi_pass")return data.wifiPass; if(k=="blynk_token")return data.blynkToken; if(k.startsWith("chname")){int i=k.substring(6).toInt();if(i>=0&&i<4&&data.channelName[i][0])return data.channelName[i];} return fallback;}
void Storage::putString(const char* key,const String& value){String k(key); if(k=="wifi_ssid")strlcpy(data.wifiSsid,value.c_str(),sizeof(data.wifiSsid));else if(k=="wifi_pass")strlcpy(data.wifiPass,value.c_str(),sizeof(data.wifiPass));else if(k=="blynk_token")strlcpy(data.blynkToken,value.c_str(),sizeof(data.blynkToken));else if(k.startsWith("chname")){int i=k.substring(6).toInt();if(i>=0&&i<4)strlcpy(data.channelName[i],value.c_str(),sizeof(data.channelName[i]));}save();}
ChannelSchedule Storage::getSchedule(uint8_t ch){ChannelSchedule s;if(ch<4){s.enabled=data.scheduleEnabled[ch];s.onMinute=data.scheduleOn[ch];s.offMinute=data.scheduleOff[ch];}return s;}
void Storage::setSchedule(uint8_t ch,const ChannelSchedule&s){if(ch>=4)return;data.scheduleEnabled[ch]=s.enabled;data.scheduleOn[ch]=s.onMinute;data.scheduleOff[ch]=s.offMinute;save();}
ChannelTimer Storage::getTimer(uint8_t ch){ChannelTimer t;if(ch<4){t.active=data.timerActive[ch];t.target=data.timerTarget[ch];t.remainingMs=data.timerRemaining[ch];}return t;}
void Storage::setTimer(uint8_t ch,const ChannelTimer&t){if(ch>=4)return;data.timerActive[ch]=t.active;data.timerTarget[ch]=t.target;data.timerRemaining[ch]=t.remainingMs;save();}
void Storage::clearAll(){data=Data{};data.magic=STORAGE_MAGIC;save();}
