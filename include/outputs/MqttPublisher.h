#pragma once

#include "interfaces/IEventPublisher.h"
#include "services/MqttService.h"

// Publication MQTT des événements du panneau (au format JSON).
// Responsabilité : transformer un état ou un message en JSON et le publier.
//
//   topic state (conservé) : {"state":"DISPLAYING","led":true,"uptime_s":123}
//   topic data             : {"id":"msg-001","text":"Meeting at 2 PM","type":"info"}
//   topic ack (message)    : {"id":"msg-001","status":"displayed","type":"info"}
//   topic ack (config)     : {"status":"configured","display_duration_s":10,"brightness_pct":80}
//
// Si le broker est inaccessible, l'événement est perdu : l'état est de toute façon
// republié à la reconnexion.
class MqttPublisher : public IEventPublisher {
 public:
  MqttPublisher(MqttService& mqtt, const char* stateTopic, const char* dataTopic,
                const char* ackTopic);

  void publishState(const char* stateName, bool ledOn) override;
  void publishMessage(const Message& message) override;
  void publishAck(const Message& message) override;
  void publishConfigAck(unsigned int displayDurationS, unsigned int brightnessPct) override;

 private:
  void send(const char* topic, const char* payload, bool retained);

  MqttService& mqtt;
  const char* stateTopic;
  const char* dataTopic;
  const char* ackTopic;
};
