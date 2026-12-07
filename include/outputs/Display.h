#pragma once

#include <Adafruit_SSD1306.h>

#include "models/Message.h"

// Affichage local du panneau.
// Responsabilité : afficher l'état (attente, message, erreur) sur l'écran OLED,
// avec une icône adaptée à chaque situation.
class Display {
 public:
  Display();

  // Initialise l'écran. Retourne false si l'écran ne répond pas sur le bus I2C.
  bool begin();

  void showIdle();
  void showMessage(const Message& message);
  void showError(const String& reason);

  // Écran du portail de configuration Wi-Fi : réseau à rejoindre et adresse de la page
  void showWifiSetup(const String& apName, const String& address);

  // Règle la luminosité de l'écran (0 à 100 %). Sans effet si l'écran n'est pas initialisé.
  void setBrightness(uint8_t percent);

 private:
  // Dessine l'icône 24x24 et le titre dans l'en-tête, puis la ligne de séparation
  void drawHeader(const unsigned char* icon, const char* title);

  // Écrit le texte du corps de l'écran sur 3 lignes maximum (coupure sur les espaces)
  void drawBody(const String& text);

  Adafruit_SSD1306 screen;
  bool ready;  // false tant que l'écran n'est pas initialisé : évite de dessiner dans le vide
};
