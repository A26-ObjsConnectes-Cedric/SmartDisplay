#include "inputs/ResetButton.h"

#include "config/Config.h"

ResetButton::ResetButton(uint8_t pin, uint8_t pressedLevel, unsigned long holdMs)
    : pin(pin),
      pressedLevel(pressedLevel),
      holdMs(holdMs),
      enabled(false),
      pressed(false),
      fired(false),
      pressedSince(0),
      releasing(false),
      releasingSince(0) {}

void ResetButton::begin() {
  // GPIO 35 : pas de pull-up interne, donc INPUT
  pinMode(pin, INPUT);

  enabled = (digitalRead(pin) != pressedLevel);
  if (!enabled) {
    Serial.println("[ResetButton] button reads pressed at startup: Wi-Fi erase disabled");
  }
}

bool ResetButton::update() {
  if (!enabled) {
    return false;
  }

  bool isPressed = (digitalRead(pin) == pressedLevel);
  unsigned long now = millis();

  if (isPressed) {
    releasing = false;  // un rebond court n'interrompt pas l'appui
    if (!pressed) {
      pressed = true;
      fired = false;
      pressedSince = now;
    }
    if (!fired && now - pressedSince >= holdMs) {
      fired = true;
      return true;
    }
    return false;
  }

  // Bouton relâché : l'appui n'est terminé qu'après un relâchement stable (anti-rebond)
  if (pressed) {
    if (!releasing) {
      releasing = true;
      releasingSince = now;
    } else if (now - releasingSince >= Config::BUTTON_DEBOUNCE_MS) {
      pressed = false;
      releasing = false;
    }
  }
  return false;
}
