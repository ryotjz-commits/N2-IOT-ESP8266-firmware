#include "storage.h"
#include <EEPROM.h>
Storage storage;
static constexpr uint16_t EEPROM_BYTES=4096;
static constexpr uint8_t SLOT_COUNT=40;
static constexpr uint8_t KEY_BYTES=16;
static constexpr uint8_t VALUE_BYTES=86;
static constexpr uint16_t SLOT_BYTES=KEY_BYTES+VALUE_BYTES;
void Storage::begin(){ EEPROM.begin(EEPROM_BYTES); for(uint8_t i=0;i<4;i++){char k[8];snprintf(k,sizeof(k),"r%u",i);relayState[i]=readValue(k,"0")=="1";} }
String Storage::readValue(const char* key,const String& fallback){
  char k[KEY_BYTES]; char v[VALUE_BYTES];
  for(uint8_t slot=0;slot<SLOT_COUNT;slot++){
    uint16_t base=(uint16_t)slot*SLOT_BYTES;
    for(uint8_t j=0;j<KEY_BYTES;j++) k[j]=(char)EEPROM.read(base+j); k[KEY_BYTES-1]=0;
    if(strcmp(k,key)==0){for(uint8_t j=0;j<VALUE_BYTES;j++)v[j]=(char)EEPROM.read(base+KEY_BYTES+j);v[VALUE_BYTES-1]=0;return String(v);}
  }
  return fallback;
}
void Storage::writeValue(const char* key,const String& value){
  int freeSlot=-1, found=-1; char k[KEY_BYTES];
  for(uint8_t slot=0;slot<SLOT_COUNT;slot++){
    uint16_t base=(uint16_t)slot*SLOT_BYTES;
    for(uint8_t j=0;j<KEY_BYTES;j++)k[j]=(char)EEPROM.read(base+j);k[KEY_BYTES-1]=0;
    if(strcmp(k,key)==0){found=slot;break;} if(freeSlot<0 && (uint8_t)k[0]==0xFF)freeSlot=slot;
  }
  int slot=(found>=0)?found:freeSlot; if(slot<0)return;
  uint16_t base=(uint16_t)slot*SLOT_BYTES; char kb[KEY_BYTES]={0};char vb[VALUE_BYTES]={0};
  strncpy(kb,key,KEY_BYTES-1);String clipped=value.substring(0,VALUE_BYTES-1);clipped.toCharArray(vb,VALUE_BYTES);
  for(uint8_t j=0;j<KEY_BYTES;j++)EEPROM.write(base+j,kb[j]);
  for(uint8_t j=0;j<VALUE_BYTES;j++)EEPROM.write(base+KEY_BYTES+j,vb[j]); EEPROM.commit();
}
bool Storage::getRelay(uint8_t ch)const{return ch<4?relayState[ch]:false;}
void Storage::setRelay(uint8_t ch,bool state){if(ch>=4)return;relayState[ch]=state;char k[8];snprintf(k,sizeof(k),"r%u",ch);writeValue(k,state?"1":"0");}
String Storage::getString(const char* key,const String& fallback){return readValue(key,fallback);}
void Storage::putString(const char* key,const String& value){writeValue(key,value);}
ChannelSchedule Storage::getSchedule(uint8_t ch){ChannelSchedule s;if(ch>=4)return s;char k[12];snprintf(k,sizeof(k),"se%u",ch);s.enabled=readValue(k,"0")=="1";snprintf(k,sizeof(k),"son%u",ch);s.onMinute=(uint16_t)readValue(k,"0").toInt();snprintf(k,sizeof(k),"sof%u",ch);s.offMinute=(uint16_t)readValue(k,"0").toInt();return s;}
void Storage::setSchedule(uint8_t ch,const ChannelSchedule&s){if(ch>=4)return;char k[12];snprintf(k,sizeof(k),"se%u",ch);writeValue(k,s.enabled?"1":"0");snprintf(k,sizeof(k),"son%u",ch);writeValue(k,String(s.onMinute));snprintf(k,sizeof(k),"sof%u",ch);writeValue(k,String(s.offMinute));}
ChannelTimer Storage::getTimer(uint8_t ch){ChannelTimer t;if(ch>=4)return t;char k[12];snprintf(k,sizeof(k),"ta%u",ch);t.active=readValue(k,"0")=="1";snprintf(k,sizeof(k),"tt%u",ch);t.target=readValue(k,"0")=="1";snprintf(k,sizeof(k),"tr%u",ch);t.remainingMs=(uint32_t)readValue(k,"0").toInt();return t;}
void Storage::setTimer(uint8_t ch,const ChannelTimer&t){if(ch>=4)return;char k[12];snprintf(k,sizeof(k),"ta%u",ch);writeValue(k,t.active?"1":"0");snprintf(k,sizeof(k),"tt%u",ch);writeValue(k,t.target?"1":"0");snprintf(k,sizeof(k),"tr%u",ch);writeValue(k,String(t.remainingMs));}
void Storage::clearAll(){for(uint16_t i=0;i<EEPROM_BYTES;i++)EEPROM.write(i,0xFF);EEPROM.commit();for(uint8_t i=0;i<4;i++)relayState[i]=false;}
