#ifndef ACCESS_MANAGER_H
#define ACCESS_MANAGER_H

#include <Arduino.h>

// Definicja poziomów
enum AccessLevel {
    LEVEL_GUEST = 1, // P1
    LEVEL_USER  = 2, // P2
    LEVEL_ADMIN = 3  // P3
};

class AccessManager {
private:
    AccessLevel currentLevel;
    String inputBuffer;       
    unsigned long lastActivityTime; 
    const unsigned long LOGOUT_TIMEOUT = 600000; // Auto-wylogowanie po 10 minutach bezczynnosci
    bool isLoggingIn; 

    // --- Bledne kody: BEZ blokady (w stresie podczas alarmu trzeba moc probowac dalej),
    //     ale co 3 kolejne bledy zostaje slad w pamieci zdarzen ---
    const uint8_t FAILED_LOG_EVERY = 3;
    uint8_t failedAttempts;
    String kodP2, kodP3;      // kody P2/P3 z NVS (domyslnie z Secrets.h), zmiana w menu 9 (P3)

public:
    AccessManager();                              // poziom P1, brak wpisywanego kodu
    void begin();                                 // odczyt kodow P2/P3 z NVS (domyslnie z Secrets.h)

    // Obsługa wprowadzania
    void addDigit(char digit);
    bool tryLogin();                              // sprawdza wpisany kod; true = podniesiono poziom dostepu
    int  sprawdzKod(const String& kod);   // poziom 1..3 dla poprawnego kodu, 0 = bledny (bez logowania)
    // zmiana kodu P2 albo P3 (3-8 cyfr, rozny od pozostalych). Zwraca pusty napis albo powod odmowy.
    String zmienKod(int poziom, const String& nowy);
    void logout();                                // powrot do poziomu P1
    void removeLastDigit();                       // klawisz C: usuwa ostatnia cyfre wpisywanego kodu
    bool loop();     // true = automatyczne wylogowanie
    void resetTimer();                            // kazdy klawisz odsuwa automatyczne wylogowanie


    // Uprawnienia
    bool canReset(); 
    bool canAck();                                // potwierdzenie alarmu - kazdy poziom (P1-P3)


    
    // Gettery
    AccessLevel getLevel();
    String getBufferMasked();                     // wpisany kod jako gwiazdki (LCD i panel WWW)
    bool isLoginInProgress();                     // otwarty ekran wpisywania kodu

    void startLoginSequence();                    // otwiera ekran wpisywania kodu
    void stopLoginSequence();                     // zamyka ekran kodu bez logowania
};

#endif
