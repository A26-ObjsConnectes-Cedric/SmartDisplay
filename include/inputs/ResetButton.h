#pragma once

#include <Arduino.h>

class ResetButton {
 public:
  ResetButton(uint8_t pin, uint8_t pressedLevel, unsigned long holdMs);


  void begin();

  bool update();

 private:
  uint8_t pin;
  uint8_t pressedLevel;
  unsigned long holdMs;
  bool enabled;
  bool pressed;             
  bool fired;                 
  unsigned long pressedSince;
  bool releasing;          
  unsigned long releasingSince;
};
