#ifndef SECRETS_H
#define SECRETS_H

// =====================================================================
//  WZOR PLIKU Secrets.h - skopiowac jako Secrets.h i wpisac wlasne dane.
//  Plik Secrets.h jest wykluczony z repozytorium (.gitignore).
// =====================================================================

// --- Wi-Fi ---
#define WIFI_SSID     "WPISZ_SSID"
#define WIFI_PASSWORD "WPISZ_HASLO_WIFI"

// --- Prywatny broker MQTT (EMQX Serverless, TLS) ---
#define MQTT_SERVER   "WPISZ_ADRES_BROKERA"                 // adres brokera (EMQX: Overview -> Address)
#define MQTT_PORT     8883                                // MQTT po TLS
#define MQTT_USER     "sap-esp32"                         // poswiadczenie centrali
#define MQTT_PASSWORD "WPISZ_HASLO_SAP_ESP32"

// Tematy: sap/out/... = centrala -> swiat, sap/in/... = swiat -> centrala
#define MQTT_TOPIC_TELEMETRY "sap/out/telemetry"
#define MQTT_TOPIC_ALARMS    "sap/out/alarms"
#define MQTT_TOPIC_LOGS      "sap/out/logs"
#define MQTT_TOPIC_STATUS    "sap/out/status"     // ONLINE/OFFLINE (LWT)
#define MQTT_TOPIC_CONTROL   "sap/in/control"     // komendy KEY:x (tylko z przekaznika WWW)

// --- API Cloudflare Worker (D1) ---
#define CLOUD_API_BASE "WPISZ_ADRES"                        // adres skryptu Worker pamieci zdarzen (https://...)
#define CLOUD_API_KEY  "WPISZ_KLUCZ_API_KEY"

// --- Poczatkowe kody dostepu do centrali (same cyfry, 3-8 znakow, rozne od siebie) ---
#define PIN_P1 "WPISZ_PIN_P1"
#define PIN_P2 "WPISZ_PIN_P2"
#define PIN_P3 "WPISZ_PIN_P3"

// --- Haslo do wgrywania programu przez Wi-Fi (OTA, Arduino IDE -> port sieciowy) ---
#define OTA_HASLO "WPISZ_HASLO_OTA"

#endif
