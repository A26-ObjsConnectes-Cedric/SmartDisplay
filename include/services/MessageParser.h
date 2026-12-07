#pragma once

#include <Arduino.h>

#include "models/Message.h"

// Analyse et validation d'un message JSON reçu par MQTT.
// Responsabilité : transformer le texte JSON en Message, ou expliquer pourquoi il est refusé.
//
// Format attendu (topic ariane/smartdisplay/cmd) :
//   {"id":"msg-001","text":"Meeting at 2 PM - Room B","type":"info"}
//
//   id   : texte obligatoire, de 1 à 32 caractères (repris dans l'accusé de réception)
//   text : texte obligatoire, de 1 à 60 caractères
//   type : texte obligatoire, "info" ou "alert" (en minuscules)
//
// Les champs supplémentaires sont ignorés.
class MessageParser {
 public:
  static constexpr size_t MAX_ID_LENGTH = 32;

  // Retourne true et remplit 'message' si le contenu est valide.
  // Sinon retourne false, 'message' n'est pas modifié et 'error' donne la raison.
  static bool parse(const char* payload, Message& message, String& error);
};
