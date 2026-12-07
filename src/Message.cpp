#include "models/Message.h"

// Message vide par défaut : il est invalide tant qu'un texte n'est pas fourni
Message::Message() : id(""), text(""), type(MessageType::NORMAL) {}

Message::Message(const String& text, MessageType type, const String& id)
    : id(id), text(text), type(type) {}

const String& Message::getId() const { return id; }

const String& Message::getText() const { return text; }

MessageType Message::getType() const { return type; }

bool Message::isValid() const {
  return text.length() > 0 && text.length() <= MAX_TEXT_LENGTH;
}
