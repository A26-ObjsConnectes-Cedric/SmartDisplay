#pragma once

#include <Arduino.h>
#include <WiFiManager.h>

#include <functional>

class WifiService {
 public:
  enum class Event 
  { 
    PORTAL_STARTED, 
    PORTAL_CLOSED, 
    CONNECTED 
  };

  WifiService(const char* apName, const char* apPassword);

  void setEventHandler(std::function<void(Event)> handler);

  void begin();

  void update();

  void resetCredentials();

  bool isConnected() const;
  bool isPortalActive() const;
  const char* apName() const;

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
  unsigned long phaseStartedAt;  
  unsigned long lastAttemptAt;  
};
