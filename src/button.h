#pragma once
#include <Arduino.h>
class Button { public: void begin(); void update(); private: uint8_t rawMask=0xFF,stableMask=0xFF;uint32_t changedAt=0;};
extern Button button;
