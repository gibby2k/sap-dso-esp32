# System alarmowy pożaru zintegrowany z dźwiękowym systemem ostrzegawczym

Kod źródłowy prototypu do pracy inżynierskiej (Politechnika Bydgoska, kierunek Teleinformatyka).
Autor: Igor Gabrych.

| Katalog | Zawartość | Wersja |
|---|---|---|
| `SapMain/` | program centrali SAP z DSO (ESP32, Arduino) | 5.0 |
| `panel/` | aplikacja webowa: strony i część serwerowa (Cloudflare Pages + Worker, baza D1) | 3.0 |
| `worker-logs/` | skrypt Cloudflare Worker zapisujący pamięć zdarzeń centrali w tabeli `logs` | – |

Dane dostępowe (hasła, klucze, adresy usług) nie są częścią repozytorium.

## Centrala (`SapMain/`)

1. Skopiować `Secrets.example.h` jako `Secrets.h` i wpisać dane Wi-Fi, brokera MQTT, adres i klucz API Workera `worker-logs`, początkowe kody dostępu i hasło OTA.
2. Otworzyć `SapMain.ino` w Arduino IDE i wgrać program na płytkę ESP32 Dev Module.

Użyte oprogramowanie:

| Element | Wersja |
|---|---|
| Pakiet ESP32 dla Arduino (Espressif) | 4.0.0 |
| PubSubClient | 2.8 |
| DFRobotDFPlayerMini | 1.0.6 |
| LiquidCrystal I2C | 1.1.2 |
| Adafruit NeoPixel | 1.16.0 |

Przy zasilaniu stanowiska najpierw podłączyć zasilanie 12 V, a dopiero potem USB.

## Aplikacja webowa (`panel/`)

Projekt Cloudflare Pages: pliki HTML oraz `_worker.js` (część serwerowa, adresy `/api/...`, logowanie i role).
Wymagane ustawienia w Pages → Settings:

- powiązanie D1: `DB`,
- zmienne: `MQTT_HOST`, opcjonalnie `MQTT_WS_PORT` (domyślnie 8084),
- sekrety: `MQTT_WEB_USER`, `MQTT_WEB_PASS`, `MQTT_RELAY_USER`, `MQTT_RELAY_PASS`.

Przeglądarka łączy się z brokerem przez bibliotekę Eclipse Paho JavaScript 1.0.1.

## Zapis pamięci zdarzeń (`worker-logs/`)

Osobny Worker przyjmujący od centrali `POST /log` (nowy wpis) i `DELETE /clear` (czyszczenie po resecie pamięci).
Oba żądania wymagają nagłówka `X-API-Key`. Wymagane ustawienia: powiązanie D1 `DB` (ta sama baza co panel) i sekret `API_KEY`.

## Broker MQTT

Broker EMQX Cloud (Serverless, EMQX 5), połączenia wyłącznie szyfrowane: MQTT over TLS (port 8883) i WebSocket over TLS (port 8084).
Centrala używa MQTT 3.1.1 (biblioteka PubSubClient). Konta i reguły dostępu (ACL):

| Konto | Kto go używa | Publikuje | Subskrybuje | Połączenie |
|---|---|---|---|---|
| `sap-esp32` | centrala | `sap/out/#` | `sap/in/#` | TLS, port 8883 |
| `sap-web` | przeglądarka | – | `sap/out/#` | WebSocket z TLS, port 8084 |
| `sap-relay` | część serwerowa aplikacji | `sap/#` | – | TLS, port 8883 |

Ostatnia reguła zabrania wszystkim użytkownikom dostępu do tematu `#`, więc dozwolone jest tylko to, co wymieniono w tabeli.
