#pragma once

#if __has_include("secrets.h")
#include "secrets.h"
#else
#warning "include/secrets.h not found. Please copy include/secrets.h.template to include/secrets.h"
#define WIFI_SSID ""
#define WIFI_PASSWORD ""
#define MQTT_USER ""
#define MQTT_PASSWORD ""
#endif

// MQTT Broker Configuration
// Hostname "aaeon-desktop" or IP "192.168.0.163"
#define MQTT_BROKER "aaeon-desktop"
#define MQTT_PORT 1883
#define MQTT_CLIENT_ID "ESP32-RemoteAlert"

// MQTT Topic Subscriptions
#define MQTT_TOPIC "alert"
#define MQTT_TOPIC_SUB "/#" //process all topics for cricket monitor network health
#define MQTT_TOPIC_TTS MQTT_TOPIC "/tts"
#define MQTT_TOPIC_DOORBELL MQTT_TOPIC "/doorbell"
#define MQTT_TOPIC_ALERT MQTT_TOPIC "/alert"
#define MQTT_TOPIC_BIRDSONG MQTT_TOPIC "/birdsong"
#define MQTT_TOPIC_CRICKET MQTT_TOPIC "/cricket"
#define MQTT_TOPIC_CHICKEN MQTT_TOPIC "/chicken"

// Cricket Sound & Temperature Emulation Configuration
#define CRICKET_AUTO_CHIRP_ENABLED true  // Enable random periodic chirping when connected
#define CRICKET_MIN_INTERVAL_SEC 30       // Minimum random interval between chirps (seconds)
#define CRICKET_MAX_INTERVAL_SEC 90       // Maximum random interval between chirps (seconds)
#define CRICKET_MIN_CHIRPS 2              // Minimum chirp count (for 0 to 1 min since last MQTT message)
#define CRICKET_MAX_CHIRPS 20             // Maximum chirp count cap (e.g. 20 minutes)
#define CRICKET_VOLUME 0.02f              // Output gain for cricket sound synthesis

// Cricket Temperature Scaling (Celsius)
// Normal ESP32 chip die runs ~30°C to ~65°C due to internal WiFi self-heating.
// Ambient heat increases this chip reading proportionally.
// Lower temp (sluggish): low carrier pitch (~3.9kHz), longer pulses (~22ms), long chirp gaps (~380ms).
// Higher temp (frantic): high carrier pitch (~4.9kHz), shorter pulses (~14ms), short chirp gaps (~140ms).
#define CRICKET_TEMP_MIN_C 50.0f
#define CRICKET_TEMP_MAX_C 65.0f
