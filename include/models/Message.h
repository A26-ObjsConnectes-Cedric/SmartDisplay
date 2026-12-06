#pragma once

#include <Arduino.h>

// Type d'un message : information normale ou alerte (allume la DEL)
enum class MessageType 
{ 
  NORMAL, 
  ALERT 
};

// Représente un message à afficher sur le panneau.
// Responsabilité : contenir l'identifiant, le texte et le type, et savoir si le message est valide.
class Message {
 public:
  // Longueur maximale du texte : l'écran OLED 128x64 n'affiche que quelques lignes
  // et le défilement des longs textes est hors portée du mandat.
  static constexpr size_t MAX_TEXT_LENGTH = 60;

  Message();
  // L'identifiant relie un message à son accusé de réception (vide pour un message local)
  Message(const String& text, MessageType type, const String& id = "");

  const String& getId() const;
  const String& getText() const;
  MessageType getType() const;

  // Un message est valide s'il n'est pas vide et ne dépasse pas MAX_TEXT_LENGTH
  bool isValid() const;

 private:
  String id;
  String text;
  MessageType type;
};
