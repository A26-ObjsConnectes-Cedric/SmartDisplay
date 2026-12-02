#pragma once

#include <Arduino.h>
#include <WiFiManager.h>

#include <functional>

// Service de connexion Wi-Fi avec portail de configuration (WiFiManager).
// Responsabilité : connecter l'ESP32 au réseau mémorisé, le reconnecter automatiquement
// après une perte, et ouvrir un portail de configuration quand le réseau est introuvable
// ou n'a jamais été saisi. Aucun appel ne bloque le programme.
//
// Phases :
//   CONNECTING : tentative avec le réseau mémorisé (nouvelle tentative toutes les
//                Config::WIFI_RETRY_INTERVAL_MS)
//   CONNECTED  : réseau disponible
//   PORTAL     : l'ESP32 ouvre son réseau Config::WIFI_PORTAL_AP_NAME ; la page de
//                configuration est sur Config::WIFI_PORTAL_ADDRESS
class WifiService {
 public:
  // Événements signalés à l'extérieur (l'écran, par exemple), sans que ce service connaisse l'écran
  enum class Event { PORTAL_STARTED, PORTAL_CLOSED, CONNECTED };

  // apPassword : mot de passe du réseau de configuration (8 caractères minimum, ou texte vide = réseau ouvert)
  WifiService(const char* apName, const char* apPassword);

  void setEventHandler(std::function<void(Event)> handler);

  // Démarre la connexion (retourne tout de suite)
  void begin();

  // À appeler à chaque tour de loop()
  void update();

  // Efface le réseau mémorisé et ouvre tout de suite le portail de configuration
  void resetCredentials();

  bool isConnected() const;
  bool isPortalActive() const;
  const char* apName() const;

  // Adresse IP obtenue (texte vide si non connecté)
  String localIp() const;

 private:
  enum class Phase { CONNECTING, CONNECTED, PORTAL };

  void startConnecting();
  void startPortal();
  void notify(Event event);

  const char* apNameText;
  const char* apPasswordText;
  WiFiManager manager;
  std::function<void(Event)> handler;
  Phase phase;
  unsigned long phaseStartedAt;  // début de la phase courante
  unsigned long lastAttemptAt;   // dernière tentative de connexion (phase CONNECTING)
};
