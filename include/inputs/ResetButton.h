#pragma once

#include <Arduino.h>

// Bouton d'effacement du Wi-Fi : un appui long (Config::WIFI_RESET_HOLD_MS) demande
// d'effacer le réseau mémorisé et de rouvrir le portail de configuration.
// Responsabilité : détecter l'appui long, sans jamais bloquer le programme.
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
  bool pressed;               // appui en cours
  bool fired;                 // l'appui long a déjà été signalé
  unsigned long pressedSince;
  bool releasing;             // relâchement en cours de validation (anti-rebond)
  unsigned long releasingSince;
};
