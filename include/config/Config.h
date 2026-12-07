#pragma once

#include <Arduino.h>

// Configuration centrale du prototype : broches et constantes matérielles.
namespace Config {

// Broche du bouton qui simule la réception d'un message.
// ATTENTION : le GPIO 35 est une entrée seulement et n'a PAS de résistance
// pull-up/pull-down interne. Le bouton doit donc avoir une résistance externe
// (10 kΩ vers 3,3 V ou vers GND).
constexpr uint8_t BUTTON_PIN = 35;

// Durée (ms) pendant laquelle le niveau doit rester stable avant d'être validé (anti-rebond)
constexpr unsigned long BUTTON_DEBOUNCE_MS = 50;

// Broche de la DEL rouge d'alerte
constexpr uint8_t LED_PIN = 26;

// true : la broche à HIGH allume la DEL (broche -> résistance -> DEL -> GND)
// false : câblage inversé (3,3 V -> résistance -> DEL -> broche), HIGH éteint la DEL
constexpr bool LED_ACTIVE_HIGH = true;

// Écran OLED SSD1306 128x64 en I2C (broches I2C par défaut de l'ESP32)
constexpr uint8_t OLED_WIDTH = 128;
constexpr uint8_t OLED_HEIGHT = 64;
constexpr uint8_t OLED_I2C_ADDRESS = 0x3C;  // parfois 0x3D selon le module
constexpr uint8_t OLED_SDA_PIN = 21;
constexpr uint8_t OLED_SCL_PIN = 22;

// Durée d'affichage d'un message avant le retour à l'attente
constexpr unsigned long DISPLAY_DURATION_MS = 10000;  // valeur par défaut, modifiable par la configuration

// Durée d'affichage d'une erreur avant la réinitialisation vers l'attente
constexpr unsigned long ERROR_DURATION_MS = 3000;

// Luminosité de l'écran (en %) : valeur par défaut et limites de la configuration
constexpr uint8_t DEFAULT_BRIGHTNESS_PCT = 80;
constexpr uint8_t MAX_BRIGHTNESS_PCT = 100;

// Limites de la durée d'affichage reçue par la configuration (en secondes)
constexpr unsigned int MIN_DISPLAY_DURATION_S = 1;
constexpr unsigned int MAX_DISPLAY_DURATION_S = 300;

// Délai (ms) entre deux tentatives de connexion Wi-Fi tant que le réseau est indisponible
constexpr unsigned long WIFI_RETRY_INTERVAL_MS = 10000;

// Portail de configuration Wi-Fi (WiFiManager).
// Si le Wi-Fi mémorisé reste injoignable pendant ce délai (ms), l'ESP32 ouvre son propre
// réseau pour qu'on puisse saisir un autre réseau. 60 s laissent le temps à un routeur de redémarrer.
constexpr unsigned long WIFI_PORTAL_AFTER_MS = 60000;

// Nom du réseau ouvert par l'ESP32 pendant la configuration (son mot de passe est dans secrets.h)
constexpr const char* WIFI_PORTAL_AP_NAME = "SmartDisplay-AP";

// Durée (s) pendant laquelle le portail reste ouvert avant de réessayer le Wi-Fi mémorisé
constexpr unsigned long WIFI_PORTAL_TIMEOUT_S = 120;

// Adresse du portail (fixe pour WiFiManager), affichée sur l'écran
constexpr const char* WIFI_PORTAL_ADDRESS = "192.168.4.1";

// Appui long sur le bouton pour effacer le Wi-Fi mémorisé et rouvrir le portail
constexpr unsigned long WIFI_RESET_HOLD_MS = 3000;

// Niveau lu sur la broche quand le bouton est APPUYÉ (HIGH : bouton vers 3,3 V avec résistance
// vers GND ; LOW : bouton vers GND avec résistance vers 3,3 V). Si le niveau lu au démarrage est
// déjà « appuyé », la fonction d'effacement est désactivée jusqu'au prochain démarrage.
constexpr uint8_t BUTTON_PRESSED_LEVEL = HIGH;

// Broker MQTT (le VPS). L'utilisateur et le mot de passe sont dans secrets.h.
constexpr const char* MQTT_HOST = "mqtt.edwrdl-cedric.com";
constexpr uint16_t MQTT_PORT = 3005;
constexpr const char* MQTT_CLIENT_ID = "smartdisplay-esp32";

// Topics du projet : ariane/smartdisplay/{cmd,config,data,ack,state}
// cmd : commandes (messages à afficher) envoyées depuis Grafana via Node-RED
constexpr const char* MQTT_TOPIC_CMD = "ariane/smartdisplay/cmd";
// state : état du panneau (conservé par le broker : le dernier état est toujours disponible)
constexpr const char* MQTT_TOPIC_STATE = "ariane/smartdisplay/state";
// data : un message est publié chaque fois qu'un message est affiché
constexpr const char* MQTT_TOPIC_DATA = "ariane/smartdisplay/data";
// config : configuration reçue (durée d'affichage, luminosité)
constexpr const char* MQTT_TOPIC_CONFIG = "ariane/smartdisplay/config";
// ack : accusé de réception publié après l'affichage d'un message ou l'application d'une configuration
constexpr const char* MQTT_TOPIC_ACK = "ariane/smartdisplay/ack";

// Message « dernière volonté » : le broker le publie sur le topic state si l'ESP32
// disparaît sans se déconnecter proprement (coupure de courant, perte du Wi-Fi)
constexpr const char* MQTT_WILL_PAYLOAD = "{\"state\":\"OFFLINE\"}";

// Délai (ms) entre deux tentatives de connexion au broker tant qu'il est inaccessible
constexpr unsigned long MQTT_RECONNECT_INTERVAL_MS = 5000;

// Vitesse du moniteur série
constexpr unsigned long SERIAL_BAUD_RATE = 115200;

}  // namespace Config
