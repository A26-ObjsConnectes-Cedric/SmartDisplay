#pragma once

#include "models/PanelConfig.h"

// Interface pour toute source de configuration (comme IMessageSource pour les messages).
class IConfigSource {
 public:
  virtual ~IConfigSource() {}

  // Prépare la source (abonnement au topic, par exemple)
  virtual void begin() = 0;

  // Lecture non bloquante : retourne true si une configuration (valide ou refusée)
  // est arrivée depuis la dernière lecture.
  virtual bool readConfig(PanelConfig& config) = 0;
};
