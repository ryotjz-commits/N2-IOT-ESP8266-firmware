#pragma once
#include <Arduino.h>

class Button {
public:
  void begin();
  void update();
private:
  uint8_t rawMask = 0xFF;
  uint8_t stableMask = 0xFF;
  uint32_t changedAt = 0;
  uint32_t lastPoll = 0;
  uint32_t lastErrorLog = 0;
  bool detected = false;
};

extern Button button;
