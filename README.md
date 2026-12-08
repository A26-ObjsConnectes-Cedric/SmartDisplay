# SmartDisplay — Tableau d'affichage MQTT

Prototype d'objet connecté réalisé dans le cadre du cours Objets connectés — Mandat 08 du cahier des charges **Projet Ariane**.
Un message écrit dans un formulaire Grafana traverse Node-RED et un broker MQTT, s'affiche sur l'écran OLED d'un ESP32, allume une DEL s'il s'agit d'une alerte, puis est confirmé par un accusé de réception. Tous les événements sont enregistrés dans InfluxDB et consultables dans Grafana.

**Version livrée : v1.0.0** — Auteur : Cedric Tresor (projet individuel) — Enseignant : Alain Dubé

## Architecture

```
Grafana (formulaires) --HTTP + clé d'API--> Node-RED --cmd/config--> Broker MQTT --> ESP32 (OLED, DEL, bouton)
Grafana <--Flux-- InfluxDB <--écriture-- Node-RED <--state/data/ack-- Broker MQTT <-- ESP32
```

| Élément | Port | Rôle |
|---|---|---|
| Broker MQTT (Mosquitto) | 3005 | Échange des messages |
| Grafana | 3000 | Tableau de bord et formulaires |
| Node-RED | 3001 | Passerelle HTTP vers MQTT, MQTT vers InfluxDB |
| InfluxDB 2.x | 3002 | Historique (organisation `ariane`, bucket `smartdisplay`) |

Les schémas (classes, machine à états, séquence MQTT, architecture) et les modèles JSON sont dans `docs/conception/final/`. Le rapport final est dans `docs/rapport/`.

## Topics MQTT

| Topic | Sens | Contenu |
|---|---|---|
| `ariane/smartdisplay/cmd` | Node-RED → ESP32 | `{"id":"msg-1","text":"Bonjour","type":"info"}` (`type` : `info` ou `alert`) |
| `ariane/smartdisplay/config` | Node-RED → ESP32 | `{"display_duration_s":5,"brightness_pct":50}` |
| `ariane/smartdisplay/state` | ESP32 → broker (retenu) | `{"state":"IDLE","led":false,"uptime_s":120}` |
| `ariane/smartdisplay/data` | ESP32 → broker | Copie du message affiché |
| `ariane/smartdisplay/ack` | ESP32 → broker | `{"id":"msg-1","status":"displayed","type":"info"}` |

Règles : `id` de 1 à 32 caractères ; `text` de 1 à 60 caractères ASCII imprimables ; durée de 1 à 300 s ; luminosité de 0 à 100 %. Testament (LWT) : `{"state":"OFFLINE"}` sur le topic `state`.

## Installation

### 1. Matériel requis
- Carte ESP32 DevKit V1 (`esp32doit-devkit-v1`) et câble USB
- Écran OLED SSD1306 128×64, I2C (adresse 0x3C)
- 1 DEL rouge et sa résistance de limitation (220 Ω typique)
- 1 bouton poussoir et une résistance de rappel de 10 kΩ
- Une plaque d'essai et des fils

### 2. Branchements

| Composant | Broche ESP32 |
|---|---|
| OLED SDA | GPIO 21 |
| OLED SCL | GPIO 22 |
| OLED VCC / GND | 3V3 / GND |
| DEL rouge (anode, via la résistance) | GPIO 26 (cathode au GND) |
| Bouton | entre 3V3 et GPIO 35 |
| Résistance de rappel 10 kΩ | entre GPIO 35 et GND |

La broche 35 n'a pas de résistance interne : sans la résistance de rappel externe, la lecture flotte lorsque le bouton est débranché. Les broches sont modifiables dans `include/config/Config.h`.

### 3. Logiciels et bibliothèques
- [PlatformIO](https://platformio.org/) (extension VS Code). Les bibliothèques s'installent seules à la compilation (`platformio.ini`) :
  - `adafruit/Adafruit SSD1306@^2.5.17` et `adafruit/Adafruit GFX Library@^1.11.9`
  - `knolleary/PubSubClient@^2.8`
  - `bblanchon/ArduinoJson@^7.2.2`
  - `tzapu/WiFiManager@^2.0.17`

### 4. Paramètres à configurer
1. Copier `include/config/secrets.h.example` vers `include/config/secrets.h` (fichier ignoré par Git, **ne jamais le publier**) :
   ```cpp
   namespace Secrets {
   constexpr const char* PORTAL_PASSWORD = "mot-de-passe-du-portail";   // 8 caractères minimum
   constexpr const char* MQTT_USER = "smartdisplay";
   constexpr const char* MQTT_PASSWORD = "mot-de-passe-mqtt";
   }
   ```
2. Adapter si besoin `include/config/Config.h` : adresse et port du broker (`MQTT_HOST`, `MQTT_PORT`), nom du réseau de configuration (`WIFI_PORTAL_AP_NAME`), broches, durées.
3. Le réseau Wi-Fi n'est **pas** dans le code : il se saisit dans le portail de configuration (voir Mise en service).
4. Compiler et téléverser : `pio run -t upload`, puis `pio device monitor` (115200 bauds).

### 5. Serveur (broker, Node-RED, InfluxDB, Grafana)
1. **Mosquitto** : écoute sur le port 3005, avec le compte `smartdisplay` (mot de passe identique à `secrets.h`).
2. **InfluxDB 2.x** (port 3002) : organisation `ariane`, bucket `smartdisplay`, un jeton d'écriture (Node-RED) et un jeton de lecture (Grafana).
3. **Node-RED** (port 3001) : définir la variable d'environnement `SMARTDISPLAY_API_KEY` (clé de l'API HTTP), autoriser Grafana dans `settings.js` (`httpNodeCors` avec l'adresse de Grafana), importer `docs/node-red/flows.json`, puis ressaisir les identifiants du broker et le jeton InfluxDB (non inclus dans l'export), et déployer.
4. **Grafana** (port 3000) : installer le plugin *Business Forms* (`volkovlabs-form-panel`), ajouter la source de données InfluxDB (langage Flux, organisation `ariane`, bucket par défaut `smartdisplay`), importer `docs/grafana/SmartDisplay_Dashboard.json`.

## Mise en service et tests préopérationnels

1. **Vérifications au démarrage** : alimenter la carte. L'écran affiche d'abord le portail (premier démarrage) ou READY. Le moniteur série indique `[Wifi]`, `[Mqtt] connected` et `subscribed to …`.
2. **Connexion Wi-Fi** : au premier démarrage, se connecter au réseau `SmartDisplay-AP` (mot de passe `PORTAL_PASSWORD`), ouvrir `192.168.4.1`, choisir le réseau et saisir son mot de passe. L'ESP32 le mémorise. Série : `[Wifi] connected, IP …`.
3. **Connexion MQTT** : série `[Mqtt] connected` ; le topic `ariane/smartdisplay/state` contient l'état `IDLE` (visible avec MQTT Explorer).
4. **Lecture des entrées** : appui de 3 s sur le bouton = effacement du Wi-Fi mémorisé et retour au portail (écran WIFI). Ne pas le faire pendant la démonstration.
5. **Fonctionnement des sorties** : envoyer un message `alert` : écran ALERT avec cadre, DEL allumée ; un message `info` : écran INFO, DEL éteinte.
6. **Réception des commandes** : publier à la main `{"id":"t1","text":"Test","type":"info"}` sur `ariane/smartdisplay/cmd` ; le message s'affiche et l'accusé arrive sur `ack`.
7. **Enregistrement InfluxDB** : dans Data Explorer, la mesure `panel_message` contient le message.
8. **Affichage Grafana** : le tableau de bord « SmartDisplay » montre l'état, l'historique et l'accusé ; les formulaires « Envoyer Message » et « Configurer l'affichage » fonctionnent avec la clé d'API.

### Dépannage de base

| Symptôme | Cause probable | Solution |
|---|---|---|
| Écran noir | Adresse ou câblage I2C | Vérifier SDA 21, SCL 22, adresse 0x3C ; série : « Display initialization failed » |
| Le portail `SmartDisplay-AP` apparaît | Réseau inconnu ou introuvable depuis 60 s | Se connecter au portail et ressaisir le réseau |
| `[Mqtt] connection failed, rc=…` | Broker, port 3005 ou identifiants | Contrôler `Config.h`, `secrets.h` et l'état du broker |
| Rien dans Grafana | Source de données ou organisation | Organisation `ariane`, bucket `smartdisplay`, jeton de lecture |
| Le formulaire répond 401 | Clé d'API incorrecte | Utiliser la valeur de `SMARTDISPLAY_API_KEY` |
| Le formulaire répond 503 | Clé non définie sur le serveur | Définir la variable d'environnement et redémarrer Node-RED |
| Le formulaire est bloqué (CORS) | `httpNodeCors` absent | Autoriser l'adresse de Grafana dans `settings.js` |
| Message avec accent : écran ERROR | Texte non ASCII envoyé au broker | Passer par Grafana (accents retirés) ou écrire sans accent |

## Structure du dépôt

```
include/{config,core,inputs,interfaces,models,outputs,services}   en-têtes
src/                                                               implantation
docs/analyse, docs/conception, docs/conception/final               documents de conception
docs/node-red/flows.json, docs/grafana/SmartDisplay_Dashboard.json exports
docs/rapport/                                                      rapport final, fiches, journal
```

## Tests
Les fiches de tests fonctionnels et de robustesse (Annexe E), la revue de code (Annexe F) et le journal des versions (Annexe G) sont dans le rapport final (`docs/rapport/`). Sept suites de tests automatisés sur PC (analyseurs JSON, service Wi-Fi, bouton, écran, séquence complète) ont servi de test de régression.

## Journal des versions
Voir `CHANGELOG.md` (résumé) et l'Annexe G dans `docs/rapport/` (détail avec tests et commits).

## Limites connues
Latence variable (connexion MQTT bloquante 2 à 3 s au maximum) ; un seul message en attente à la fois ; messages perdus pendant une coupure (QoS 0) ; configuration non mémorisée au redémarrage (10 s, 80 %) ; MQTT et HTTP non chiffrés ; écran limité à l'ASCII.

## Auteur
Cédric Trésor

## Enseignant responsable de la supervision
Alain Dubé