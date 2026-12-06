#pragma once

#include "interfaces/IMessageSource.h"

// Source de messages locale : un bouton qui fait défiler des messages de test
// (NORMAL et ALERT) pour simuler la réception d'une commande.
// Responsabilité : acquisition de l'entrée (lecture du bouton avec anti-rebond).
class ButtonSource : public IMessageSource {
 public:
  explicit ButtonSource(uint8_t buttonPin);

  void begin() override;

  bool readMessage(Message& message) override;

 private:
  bool wasPressed();

  uint8_t buttonPin;
  int messageIndex;
  int idleLevel;                // niveau lu quand le bouton n'est pas appuyé
  int lastReading;              // dernière lecture brute
  int stableLevel;              // dernier niveau validé par l'anti-rebond
  unsigned long lastChangeTime; // instant du dernier changement de lecture brute
};
