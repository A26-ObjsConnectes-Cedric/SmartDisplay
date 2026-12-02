#pragma once

#include <Arduino.h>

namespace Config {

constexpr unsigned long SERIAL_BAUD_RATE = 115200;

constexpr uint8_t BUTTON_PIN = 35;
constexpr uint8_t LED_PIN = 26;
constexpr bool LED_ACTIVE_HIGH = true;

constexpr unsigned long BUTTON_DEBOUNCE_MS = 50;

constexpr uint8_t OLED_WIDTH = 128;
constexpr uint8_t OLED_HEIGHT = 64;
constexpr uint8_t OLED_I2C_ADDRESS = 0x3C; 
constexpr uint8_t OLED_SDA_PIN = 21;
constexpr uint8_t OLED_SCL_PIN = 22;

constexpr unsigned long DISPLAY_DURATION_MS = 10000;

constexpr unsigned long ERROR_DURATION_MS = 3000;

constexpr uint8_t DEFAULT_BRIGHTNESS_PCT = 80;
constexpr uint8_t MAX_BRIGHTNESS_PCT = 100;

constexpr unsigned int MIN_DISPLAY_DURATION_S = 1;
constexpr unsigned int MAX_DISPLAY_DURATION_S = 300;

constexpr unsigned long WIFI_RETRY_INTERVAL_MS = 10000;
constexpr unsigned long WIFI_PORTAL_AFTER_MS = 60000;
constexpr const char* WIFI_PORTAL_AP_NAME = "SmartDisplay-AP";
constexpr unsigned long WIFI_PORTAL_TIMEOUT_S = 120;

constexpr const char* WIFI_PORTAL_ADDRESS = "192.168.4.1";

constexpr unsigned long WIFI_RESET_HOLD_MS = 3000;

constexpr uint8_t BUTTON_PRESSED_LEVEL = HIGH;

constexpr const char* MQTT_HOST = "mqtt.edwrdl-cedric.com";
constexpr uint16_t MQTT_PORT = 3005;
constexpr const char* MQTT_CLIENT_ID = "smartdisplay-esp32";
constexpr unsigned long MQTT_RECONNECT_INTERVAL_MS = 5000;

constexpr const char* MQTT_TOPIC_CMD = "ariane/smartdisplay/cmd";
constexpr const char* MQTT_TOPIC_STATE = "ariane/smartdisplay/state";
constexpr const char* MQTT_TOPIC_DATA = "ariane/smartdisplay/data";
constexpr const char* MQTT_TOPIC_CONFIG = "ariane/smartdisplay/config";
constexpr const char* MQTT_TOPIC_ACK = "ariane/smartdisplay/ack";

constexpr const char* MQTT_WILL_PAYLOAD = "{\"state\":\"OFFLINE\"}";

}  // namespace Config
