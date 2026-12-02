#include "services/WifiService.h"

#include <WiFi.h>

#include "config/Config.h"

WifiService::WifiService(const char* apName, const char* apPassword)
    : apNameText(apName),
      apPasswordText(apPassword),
      manager(),
      handler(),
      phase(Phase::CONNECTING),
      phaseStartedAt(0),
      lastAttemptAt(0) {}

void WifiService::setEventHandler(std::function<void(Event)> newHandler) {
  handler = newHandler;
}

void WifiService::notify(Event event) {
  if (handler) {
    handler(event);
  }
}

void WifiService::begin() {
  // Mode station : l'ESP32 se connecte à un routeur
  WiFi.mode(WIFI_STA);

  // Le portail ne doit jamais bloquer loop() : on l'alimente avec process() à chaque tour
  manager.setConfigPortalBlocking(false);
  manager.setConfigPortalTimeout(Config::WIFI_PORTAL_TIMEOUT_S);

  if (manager.getWiFiIsSaved()) {
    startConnecting();
  } else {
    // Première utilisation : aucun réseau mémorisé, on ouvre directement le portail
    Serial.println("[Wifi] no saved network");
    startPortal();
  }
}

void WifiService::startConnecting() {
  phase = Phase::CONNECTING;
  phaseStartedAt = millis();
  lastAttemptAt = phaseStartedAt;

  Serial.println("[Wifi] connecting to the saved network");
  // Sans paramètre : l'ESP32 utilise le réseau mémorisé
  WiFi.disconnect();
  WiFi.begin();
}

void WifiService::startPortal() {
  phase = Phase::PORTAL;
  phaseStartedAt = millis();

  Serial.print("[Wifi] configuration portal: join '");
  Serial.print(apNameText);
  Serial.print("' then open http://");
  Serial.println(Config::WIFI_PORTAL_ADDRESS);

  manager.startConfigPortal(apNameText, apPasswordText);
  notify(Event::PORTAL_STARTED);
}

void WifiService::resetCredentials() {
  Serial.println("[Wifi] saved network erased");
  manager.resetSettings();
  WiFi.disconnect();
  startPortal();
}

void WifiService::update() {
  bool connected = isConnected();

  switch (phase) {
    case Phase::CONNECTING:
      if (connected) {
        phase = Phase::CONNECTED;
        Serial.print("[Wifi] connected, IP ");
        Serial.println(localIp());
        notify(Event::CONNECTED);
      } else if (millis() - phaseStartedAt >= Config::WIFI_PORTAL_AFTER_MS) {
        // Réseau introuvable depuis trop longtemps : on propose de le reconfigurer
        startPortal();
      } else if (millis() - lastAttemptAt >= Config::WIFI_RETRY_INTERVAL_MS) {
        lastAttemptAt = millis();
        Serial.println("[Wifi] retrying");
        WiFi.disconnect();
        WiFi.begin();
      }
      break;

    case Phase::CONNECTED:
      if (!connected) {
        // Après une perte, la reconnexion est immédiate (pas d'attente de l'intervalle)
        Serial.println("[Wifi] connection lost");
        startConnecting();
      }
      break;

    case Phase::PORTAL:
      manager.process();
      if (connected) {
        // Un réseau a été saisi dans le portail (ou le réseau mémorisé est revenu)
        if (manager.getConfigPortalActive()) {
          manager.stopConfigPortal();
        }
        phase = Phase::CONNECTED;
        Serial.print("[Wifi] connected, IP ");
        Serial.println(localIp());
        notify(Event::PORTAL_CLOSED);
        notify(Event::CONNECTED);
      } else if (!manager.getConfigPortalActive()) {
        // Délai du portail écoulé sans configuration : on réessaie le réseau mémorisé
        Serial.println("[Wifi] portal closed (timeout)");
        notify(Event::PORTAL_CLOSED);
        if (manager.getWiFiIsSaved()) {
          startConnecting();
        } else {
          startPortal();
        }
      }
      break;
  }
}

bool WifiService::isConnected() const { return WiFi.status() == WL_CONNECTED; }

bool WifiService::isPortalActive() const { return phase == Phase::PORTAL; }

const char* WifiService::apName() const { return apNameText; }

String WifiService::localIp() const {
  if (!isConnected()) return String("");
  return WiFi.localIP().toString();
}
