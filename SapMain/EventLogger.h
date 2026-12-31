#ifndef EVENT_LOGGER_H
#define EVENT_LOGGER_H

#include <Arduino.h>
#include <Preferences.h>

#define MAX_EVENTS 50   // 50 wpisow (99 - za malo zapasu w NVS wspolnej z konfiguracja)

// Struktura pojedynczego zdarzenia (zoptymalizowana pod pamięć)
struct LogEvent {
    uint32_t id;         // Globalny numer zdarzenia (np. 123)
    char state[16];      // Opis zdarzenia, np. "AL.I STOPNIA" (max 13 znakow - miesci sie na LCD po "NN.")
    char zone[20];       // Miejsce / szczegoly, np. "S:STREFA 1 | L:1" (max 16 znakow)
    char timestamp[18];  // Np. "14:32 23.02.26"
};

class EventLogger {
private:
    Preferences preferences;
    LogEvent events[MAX_EVENTS];
    uint32_t totalEvents; // Ciągły licznik (nigdy się nie zeruje)
    uint8_t headIndex;    // Wskazuje na najnowsze zdarzenie (0..MAX_EVENTS-1)
    uint8_t eventCount;   // Ile zdarzeń jest aktualnie w pamięci (max MAX_EVENTS)

    void saveToMemory();                          // zapis naglowka bufora (licznik, indeks) w NVS
    String getCurrentDateTime();                  // data i godzina wpisu (zegar NTP albo ustawiony recznie)

public:
    EventLogger();
    void begin();                                 // odczyt pamieci zdarzen z NVS
    void addEvent(String state, String zone);     // nowy wpis: NVS, temat MQTT i kolejka do bazy danych
    static const uint8_t STATE_MAX = 13;   // "NN." + 13 znakow = 16 (1. linia LCD)
    static const uint8_t ZONE_MAX  = 16;
    
    // Pobiera zdarzenie po indeksie (0 = najnowsze, 1 = starsze, itd.)
    bool getEvent(uint8_t index, LogEvent &outEvent);
    uint8_t getCount(); // Zwraca ilość zapisanych zdarzeń
    uint32_t getTotal() { return totalEvents; }   // diagnostyka
    void clearLogs();                             // czysci pamiec zdarzen i (w tle) jej kopie w bazie
};

#endif
