#pragma once

#include "models/Message.h"

// Interface pour tout éditeur d'événements du panneau.
// La machine à états ne connaît que cette interface, pas MQTT : elle reste
// testable sans réseau.
class IEventPublisher {
 public:
  virtual ~IEventPublisher() {}

  // Appelée à chaque changement d'état (et à la connexion au broker)
  virtual void publishState(const char* stateName, bool ledOn) = 0;

  // Appelée quand un message valide est affiché
  virtual void publishMessage(const Message& message) = 0;

  // Accusé de réception : appelée une fois que le message est affiché
  virtual void publishAck(const Message& message) = 0;

  // Accusé de réception d'une configuration appliquée (valeurs en vigueur après application)
  virtual void publishConfigAck(unsigned int displayDurationS, unsigned int brightnessPct) = 0;
};
