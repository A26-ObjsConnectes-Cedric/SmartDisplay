#pragma once

#include "models/Message.h"

// Interface pour toute source de messages.
// Aujourd'hui : un bouton local (ButtonSource).
// Plus tard : une source MQTT, sans modifier la machine à états.
class IMessageSource {
 public:
  virtual ~IMessageSource() {}

  // Initialise la source (broches, connexion, etc.)
  virtual void begin() = 0;

  // Lecture non bloquante : retourne true et remplit 'message' si un nouveau
  // message est disponible, sinon retourne false.
  virtual bool readMessage(Message& message) = 0;
};
