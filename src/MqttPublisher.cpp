#include "outputs/MqttPublisher.h"

#include <ArduinoJson.h>

namespace {
// Taille du tampon JSON. Le pire cas (texte de 60 caractères tous échappés par
// ArduinoJson, plus l'identifiant) reste largement en dessous.
const size_t JSON_BUFFER_SIZE = 384;
}  // namespace

MqttPublisher::MqttPublisher(MqttService& mqtt, const char* stateTopic, const char* dataTopic,
                             const char* ackTopic)
    : mqtt(mqtt), stateTopic(stateTopic), dataTopic(dataTopic), ackTopic(ackTopic) {}

void MqttPublisher::publishState(const char* stateName, bool ledOn) {
  JsonDocument doc;
  doc["state"] = stateName;
  doc["led"] = ledOn;
  doc["uptime_s"] = millis() / 1000;

  char buffer[JSON_BUFFER_SIZE];
  serializeJson(doc, buffer, sizeof(buffer));
  // L'état est conservé par le broker : un nouvel abonné (Node-RED) reçoit le dernier état
  send(stateTopic, buffer, true);
}

void MqttPublisher::publishMessage(const Message& message) {
  JsonDocument doc;
  doc["id"] = message.getId().c_str();
  doc["text"] = message.getText().c_str();
  doc["type"] = message.getType() == MessageType::ALERT ? "alert" : "info";

  char buffer[JSON_BUFFER_SIZE];
  serializeJson(doc, buffer, sizeof(buffer));
  send(dataTopic, buffer, false);
}

void MqttPublisher::publishAck(const Message& message) {
  JsonDocument doc;
  doc["id"] = message.getId().c_str();
  doc["status"] = "displayed";
  doc["type"] = message.getType() == MessageType::ALERT ? "alert" : "info";

  char buffer[JSON_BUFFER_SIZE];
  serializeJson(doc, buffer, sizeof(buffer));
  send(ackTopic, buffer, false);
}

void MqttPublisher::publishConfigAck(unsigned int displayDurationS, unsigned int brightnessPct) {
  JsonDocument doc;
  doc["status"] = "configured";
  doc["display_duration_s"] = displayDurationS;
  doc["brightness_pct"] = brightnessPct;

  char buffer[JSON_BUFFER_SIZE];
  serializeJson(doc, buffer, sizeof(buffer));
  send(ackTopic, buffer, false);
}

void MqttPublisher::send(const char* topic, const char* payload, bool retained) {
  if (mqtt.publish(topic, payload, retained)) {
    Serial.print("[Mqtt] published ");
    Serial.print(topic);
    Serial.print(" ");
    Serial.println(payload);
  } else {
    // Broker injoignable : la publication est perdue (QoS 0), on le signale dans le moniteur série
    Serial.print("[Mqtt] publish skipped (not connected) ");
    Serial.println(topic);
  }
}
