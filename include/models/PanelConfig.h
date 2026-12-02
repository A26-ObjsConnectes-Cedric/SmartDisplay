#pragma once

// Configuration reçue par MQTT. Les deux champs sont optionnels :
// 'hasDuration' et 'hasBrightness' indiquent lesquels sont présents.
// Une configuration refusée (JSON invalide, valeur hors limites) a valid = false.
struct PanelConfig {
  bool valid = false;

  bool hasDuration = false;
  unsigned int displayDurationS = 0;

  bool hasBrightness = false;
  unsigned int brightnessPct = 0;
};
