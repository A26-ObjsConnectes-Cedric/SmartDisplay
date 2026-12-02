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

// Composantes du prototype (les constructeurs n'accèdent pas au matériel)
Display display;
LedActuator led(Config::LED_PIN);
// Le réseau Wi-Fi n'est plus dans le code : il est saisi dans le portail de configuration
WifiService wifi(Config::WIFI_PORTAL_AP_NAME, Secrets::PORTAL_PASSWORD);
// Appui long sur le bouton : efface le Wi-Fi mémorisé et rouvre le portail
ResetButton resetButton(Config::BUTTON_PIN, Config::BUTTON_PRESSED_LEVEL, Config::WIFI_RESET_HOLD_MS);
MqttService mqtt(Config::MQTT_HOST, Config::MQTT_PORT, Config::MQTT_CLIENT_ID,
                 Secrets::MQTT_USER, Secrets::MQTT_PASSWORD);
// La source MQTT remplace le bouton : la machine à états ne change pas
SourceMqtt sourceMqtt(mqtt, Config::MQTT_TOPIC_CMD);
ConfigSourceMqtt configSource(mqtt, Config::MQTT_TOPIC_CONFIG);
StateMachine stateMachine(&sourceMqtt, &display, &led);
// Publie l'état, les messages affichés et les accusés de réception sur MQTT
MqttPublisher publisher(mqtt, Config::MQTT_TOPIC_STATE, Config::MQTT_TOPIC_DATA,
                        Config::MQTT_TOPIC_ACK);

// Vrai tant que l'écran de configuration Wi-Fi est affiché
bool setupScreenShown = false;

void showWifiSetupScreen() {
  display.showWifiSetup(Config::WIFI_PORTAL_AP_NAME, Config::WIFI_PORTAL_ADDRESS);
  setupScreenShown = true;
}

// Réaction aux événements du Wi-Fi : le service ne connaît pas l'écran, c'est main qui les relie
void onWifiEvent(WifiService::Event event) {
  if (event == WifiService::Event::PORTAL_STARTED) {
    // On ne remplace jamais un message en cours d'affichage
    if (stateMachine.getState() == State::IDLE) {
      showWifiSetupScreen();
    }
  } else if (setupScreenShown) {
    // Portail fermé ou Wi-Fi connecté : retour à l'écran d'attente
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

  // Dernière volonté : le broker publie OFFLINE si l'ESP32 disparaît
  mqtt.setWill(Config::MQTT_TOPIC_STATE, Config::MQTT_WILL_PAYLOAD);
  // À chaque connexion, on republie l'état courant (il remplace OFFLINE)
  mqtt.setConnectHandler([]() { stateMachine.publishState(); });
  mqtt.begin();
  sourceMqtt.begin();
  configSource.begin();
}

void loop() {
  // Un seul appel par tour : aucune attente bloquante
  if (resetButton.update()) {
    wifi.resetCredentials();
    showWifiSetupScreen();
  }
  wifi.update();
  mqtt.update();
  stateMachine.update();
}
