#pragma once

#include <Arduino.h>

// DEL d'alerte.
// Responsabilité : contrôler la sortie (allumer / éteindre la DEL).
class LedActuator {
 public:
  explicit LedActuator(uint8_t ledPin);

  // Configure la broche en sortie et éteint la DEL
  void begin();

  void turnOn();
  void turnOff();

  // Retourne l'état logique voulu de la DEL (true = allumée)
  bool isOn() const;

 private:
  // Écrit sur la broche en tenant compte du câblage (Config::LED_ACTIVE_HIGH)
  void apply(bool on);

  uint8_t ledPin;
  bool ledStatus;
};
