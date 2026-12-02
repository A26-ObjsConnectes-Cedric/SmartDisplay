#pragma once

#include "interfaces/IConfigSource.h"
#include "interfaces/IEventPublisher.h"
#include "interfaces/IMessageSource.h"
#include "models/Message.h"
#include "outputs/Display.h"
#include "outputs/LedActuator.h"

// États du panneau.
//
//   IDLE             attente d'un message ou d'une configuration
//   MESSAGE_RECEIVED le message vient d'arriver ; il est validé
//   DISPLAYING       le message vient d'être affiché ; l'accusé de réception est publié
//   ACK_SENT         accusé publié ; le message reste affiché jusqu'à la fin de la durée
//   CONFIGURING      une configuration reçue est appliquée
//   ERROR            message ou configuration invalide
enum class State { IDLE, MESSAGE_RECEIVED, DISPLAYING, ACK_SENT, CONFIGURING, ERROR };

// Logique applicative du panneau.
// Responsabilité : coordonner la source, l'affichage et la DEL selon l'état courant.
// La machine à états ne connaît que des interfaces (IMessageSource, IConfigSource,
// IEventPublisher), jamais le bouton ni MQTT directement.
class StateMachine {
 public:
  StateMachine(IMessageSource* source, Display* display, LedActuator* led);

  void begin();

  // À appeler à chaque tour de loop() : reste non bloquant (aucun delay()).
  void update();

  State getState() const;

  // Optionnel : sans éditeur, rien n'est publié.
  void setPublisher(IEventPublisher* publisher);

  // Optionnel : sans source de configuration, la configuration n'est jamais modifiée.
  void setConfigSource(IConfigSource* configSource);

  // Publie l'état courant (utilisé à la connexion au broker)
  void publishState();

  // Valeurs en vigueur (modifiables par la configuration)
  unsigned long getDisplayDurationMs() const;
  uint8_t getBrightnessPct() const;

 private:
  // Un gestionnaire par état, appelé par update()
  void handleIdle();
  void handleMessageReceived();
  void handleDisplaying();
  void handleAckSent();
  void handleConfiguring();
  void handleError();

  // Change d'état, mémorise l'instant d'entrée et journalise la transition
  void changeState(State newState);

  static const char* stateName(State state);

  State currentState;
  Message currentMessage;
  PanelConfig pendingConfig;
  IMessageSource* source;
  IConfigSource* configSource;
  Display* display;
  LedActuator* led;
  IEventPublisher* publisher;
  unsigned long stateEnteredAt;
  unsigned long displayStartedAt;  // instant où le message a été affiché
  unsigned long displayDurationMs;
  uint8_t brightnessPct;
};
