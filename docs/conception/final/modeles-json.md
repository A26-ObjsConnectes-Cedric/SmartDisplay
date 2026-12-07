# Modèles JSON du prototype final

Les noms de champs restent en anglais. Validation : Node-RED (HTTP) puis ESP32 (MessageParser, ConfigParser).

| Topic | Sens | Modèle | Règles |
|---|---|---|---|
| `ariane/smartdisplay/cmd` | Node-RED → ESP32 | `{"id":"msg-1","text":"Reunion a 14 h","type":"info"}` | id : 1 à 32 caractères ; text : 1 à 60 caractères ASCII imprimables (32 à 126) ; type : `info` ou `alert` |
| `ariane/smartdisplay/config` | Node-RED → ESP32 | `{"display_duration_s":5,"brightness_pct":50}` | durée : entier de 1 à 300 ; luminosité : entier de 0 à 100 ; au moins un champ connu |
| `ariane/smartdisplay/state` (retenu) | ESP32 → broker | `{"state":"IDLE","led":false,"uptime_s":120}` | state : IDLE, MESSAGE_RECEIVED, DISPLAYING, ACK_SENT, CONFIGURING, ERROR ou OFFLINE (testament) |
| `ariane/smartdisplay/data` | ESP32 → broker | `{"id":"msg-1","text":"Reunion a 14 h","type":"info"}` | Copie du message affiché |
| `ariane/smartdisplay/ack` | ESP32 → broker | `{"id":"msg-1","status":"displayed","type":"info"}` | status : `displayed` |
| `ariane/smartdisplay/ack` (configuration) | ESP32 → broker | `{"status":"configured","display_duration_s":5,"brightness_pct":50}` | Valeurs réellement appliquées |

Testament (LWT) : `{"state":"OFFLINE"}` sur `ariane/smartdisplay/state`, retenu, qualité de service 0.
