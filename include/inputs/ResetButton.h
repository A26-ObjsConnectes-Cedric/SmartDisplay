#pragma once

#include <Arduino.h>

// Bouton d'effacement du Wi-Fi : un appui long (Config::WIFI_RESET_HOLD_MS) demande
// d'effacer le réseau mémorisé et de rouvrir le portail de configuration.
// Responsabilité : détecter l'appui long, sans jamais bloquer le programme.
class ResetButton {
 public:
  // pressedLevel : niveau lu sur la broche quand le bouton est appuyé
  ResetButton(uint8_t pin, uint8_t pressedLevel, unsigned long holdMs);

  // Configure la broche. Si le bouton est déjà « appuyé » au démarrage (appui volontaire ou
  // niveau mal réglé dans Config::BUTTON_PRESSED_LEVEL), la fonction est désactivée jusqu'au
  // prochain démarrage : un mauvais réglage ne peut donc jamais effacer le Wi-Fi tout seul.
  void begin();

  // À appeler à chaque tour de loop(). Retourne true une seule fois par appui long.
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
