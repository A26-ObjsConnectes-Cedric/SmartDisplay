/*
 * SmartDisplay - Mandat 08 (projet Ariane)
 * main.cpp : point d'entrée du prototype.
 *
 * Ce fichier sert uniquement à créer les objets, à initialiser les
 * composantes et à coordonner l'application. Toute la logique est dans
 * les classes (voir include/).
 */

#include <Arduino.h>

#include "inputs/ConfigSourceMqtt.h"
#include "inputs/ResetButton.h"
#include "inputs/SourceMqtt.h"
#include "config/Config.h"
#include "config/secrets.h"
#include "outputs/Display.h"
#include "outputs/LedActuator.h"
#include "outputs/MqttPublisher.h"
#include "core/StateMachine.h"
#include "services/MqttService.h"
#include "services/WifiService.h"

Display display;
LedActuator led(Config::LED_PIN);
WifiService wifi(Config::WIFI_PORTAL_AP_NAME, Secrets::PORTAL_PASSWORD);

ResetButton resetButton(Config::BUTTON_PIN, Config::BUTTON_PRESSED_LEVEL, Config::WIFI_RESET_HOLD_MS);
MqttService mqtt(Config::MQTT_HOST, Config::MQTT_PORT, Config::MQTT_CLIENT_ID,
                 Secrets::MQTT_USER, Secrets::MQTT_PASSWORD);

SourceMqtt sourceMqtt(mqtt, Config::MQTT_TOPIC_CMD);
ConfigSourceMqtt configSource(mqtt, Config::MQTT_TOPIC_CONFIG);
StateMachine stateMachine(&sourceMqtt, &display, &led);

MqttPublisher publisher(mqtt, Config::MQTT_TOPIC_STATE, Config::MQTT_TOPIC_DATA,
                        Config::MQTT_TOPIC_ACK);

bool setupScreenShown = false;

void showWifiSetupScreen() {
  display.showWifiSetup(Config::WIFI_PORTAL_AP_NAME, Config::WIFI_PORTAL_ADDRESS);
  setupScreenShown = true;
}

void onWifiEvent(WifiService::Event event) {
  if (event == WifiService::Event::PORTAL_STARTED) {
    if (stateMachine.getState() == State::IDLE) {
      showWifiSetupScreen();
    }
  } else if (setupScreenShown) {
    setupScreenShown = false;
    display.showIdle();
  }
}

void setup() {
  Serial.begin(Config::SERIAL_BAUD_RATE);

  led.begin();
  if (!display.begin()) {
    Serial.println("Display initialization failed (check I2C wiring and address)");
  }
  stateMachine.begin();
  stateMachine.setPublisher(&publisher);
  stateMachine.setConfigSource(&configSource);
  resetButton.begin();
  wifi.setEventHandler(onWifiEvent);
  wifi.begin();

  mqtt.setWill(Config::MQTT_TOPIC_STATE, Config::MQTT_WILL_PAYLOAD);
  mqtt.setConnectHandler([]() { stateMachine.publishState(); });
  mqtt.begin();
  sourceMqtt.begin();
  configSource.begin();
}

void loop() {

  if (resetButton.update()) {
    wifi.resetCredentials();
    showWifiSetupScreen();
  }
  wifi.update();
  mqtt.update();
  stateMachine.update();
}
