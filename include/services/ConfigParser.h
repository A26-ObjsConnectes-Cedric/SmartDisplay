#pragma once

#include <Arduino.h>

#include "models/PanelConfig.h"

// Analyse et validation d'une configuration JSON reçue par MQTT.
//
// Format attendu (topic ariane/smartdisplay/config), tous les champs sont optionnels :
//   {"display_duration_s":10,"brightness_pct":80}
//
//   display_duration_s : entier de Config::MIN_DISPLAY_DURATION_S à MAX_DISPLAY_DURATION_S
//   brightness_pct     : entier de 0 à Config::MAX_BRIGHTNESS_PCT
//
// Au moins un des deux champs doit être présent. Les autres champs sont ignorés.
class ConfigParser {
 public:
  // Retourne true et remplit 'config' (valid = true) si le contenu est valide.
  // Sinon retourne false, 'config' n'est pas modifié et 'error' donne la raison.
  static bool parse(const char* payload, PanelConfig& config, String& error);
};
