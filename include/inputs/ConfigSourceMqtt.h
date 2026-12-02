#pragma once

#include "interfaces/IConfigSource.h"
#include "services/MqttService.h"

// Source de configuration MQTT.
// Responsabilité : transformer un message JSON reçu sur le topic de configuration
// en PanelConfig (l'analyse est faite par ConfigParser).
//
// Une configuration refusée est transmise avec valid = false : la machine à états
// passe alors à l'état ERROR. La raison du refus est écrite dans le moniteur série.
class ConfigSourceMqtt : public IConfigSource {
 public:
  ConfigSourceMqtt(MqttService& mqtt, const char* configTopic);

  void begin() override;

  // Lecture non bloquante : retourne la dernière configuration reçue, une seule fois
  bool readConfig(PanelConfig& config) override;

 private:
  void onPayload(const char* payload);

  MqttService& mqtt;
  const char* configTopic;
  bool hasPending;
  PanelConfig pendingConfig;
};
