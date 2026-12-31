// Poziomy dostepu P1-P3: logowanie kodem, automatyczne wylogowanie, zmiana kodow P2/P3.
#include <Preferences.h>
#include "AccessManager.h"
#include "EventLogger.h"
#include "Secrets.h"
#include "Config.h"          // KODY_RESET
#include "SapLog.h"          // Serial -> takze konsola WWW (MQTT) - zawsze ostatni #include

extern EventLogger logger;

AccessManager::AccessManager() {
    currentLevel = LEVEL_GUEST;
    inputBuffer = "";
    lastActivityTime = 0;
    isLoggingIn = false;
    failedAttempts = 0;
}

void AccessManager::begin() {
    lastActivityTime = millis();
#if KODY_RESET
    { Preferences r; r.begin("sap_kody", false); r.clear(); r.end();
      Serial.println("AccessManager: KODY_RESET=1 - przywrocono kody P2/P3 z Secrets.h"); }
#endif
    Preferences p; p.begin("sap_kody", true);
    kodP2 = p.getString("p2", PIN_P2);
    kodP3 = p.getString("p3", PIN_P3);
    p.end();
    Serial.println("AccessManager: Start (Poziom P1).");
}

void AccessManager::addDigit(char digit) {
    lastActivityTime = millis(); 
    if (isLoggingIn && inputBuffer.length() < 8) {   // kody 3-8 cyfr 
        inputBuffer += digit;
    }
}

bool AccessManager::tryLogin() {
    lastActivityTime = millis();

    bool success = false;
    // Kody pochodza z Secrets.h (poza repozytorium). Pusty bufor nigdy nie pasuje.
    if (inputBuffer.length() > 0) {
        if (inputBuffer == PIN_P1) {
            currentLevel = LEVEL_GUEST;
            success = true;
        } else if (inputBuffer == kodP2) {
            currentLevel = LEVEL_USER;
            success = true;
        } else if (inputBuffer == kodP3) {
            currentLevel = LEVEL_ADMIN;
            success = true;
        }
    }

    if (success) {
        Serial.print("AccessManager: Zalogowano na P"); Serial.println((int)currentLevel);
        failedAttempts = 0;
        isLoggingIn = false;
        inputBuffer = "";
        return true;
    }

    failedAttempts++;
    Serial.printf("AccessManager: Bledne haslo! (kolejne: %d)\n", failedAttempts);
    if (failedAttempts % FAILED_LOG_EVERY == 0) {
        logger.addEvent("BLEDNY", "PIN x" + String(failedAttempts));   // slad, bez blokady
    }
    inputBuffer = "";
    return false;
}

int AccessManager::sprawdzKod(const String& kod) {
    lastActivityTime = millis();
    if (kod.length() > 0) {
        if (kod == kodP3) { failedAttempts = 0; return LEVEL_ADMIN; }
        if (kod == kodP2) { failedAttempts = 0; return LEVEL_USER; }
        if (kod == PIN_P1) return LEVEL_GUEST;
    }
    failedAttempts++;
    if (failedAttempts % FAILED_LOG_EVERY == 0) logger.addEvent("BLEDNY", "PIN x" + String(failedAttempts));
    return 0;
}

String AccessManager::zmienKod(int poziom, const String& nowy) {
    if (poziom != 2 && poziom != 3) return "ZLY POZIOM";
    if (nowy.length() < 3 || nowy.length() > 8) return "KOD 3-8 CYFR";
    for (unsigned i = 0; i < nowy.length(); i++) if (nowy[i] < '0' || nowy[i] > '9') return "TYLKO CYFRY";
    if (nowy == PIN_P1 || (poziom == 2 && nowy == kodP3) || (poziom == 3 && nowy == kodP2)) return "KOD JUZ ZAJETY";
    Preferences p; p.begin("sap_kody", false);
    bool ok = p.putString(poziom == 2 ? "p2" : "p3", nowy) > 0;
    p.end();
    if (!ok) return "BLAD ZAPISU";
    if (poziom == 2) kodP2 = nowy; else kodP3 = nowy;
    logger.addEvent("ZMIANA KODU", "P" + String(poziom));
    return "";
}

bool AccessManager::canReset() {
    return (currentLevel >= LEVEL_USER); // P2 i P3 mogą
}

bool AccessManager::canAck() {
    return (currentLevel >= LEVEL_GUEST); // Wszyscy mogą
}

AccessLevel AccessManager::getLevel() {
    return currentLevel;
}

String AccessManager::getBufferMasked() {
    String masked = "";
    for (unsigned int i = 0; i < inputBuffer.length(); i++) {
        masked += "*";
    }
    return masked;
}

bool AccessManager::isLoginInProgress() {
    return isLoggingIn;
}

void AccessManager::startLoginSequence() {
    isLoggingIn = true;
    inputBuffer = "";
    lastActivityTime = millis();
}

void AccessManager::stopLoginSequence() {
    isLoggingIn = false;
    inputBuffer = "";
}

void AccessManager::removeLastDigit() {
    lastActivityTime = millis();
    if (inputBuffer.length() > 0) {
        inputBuffer.remove(inputBuffer.length() - 1); // Usuwa ostatni znak
    }
}

void AccessManager::resetTimer() {
    lastActivityTime = millis();
}

bool AccessManager::loop() {
    // ekran logowania na poziomie P1 zamyka sie po 30 s bez klawisza
    if (isLoggingIn && currentLevel == LEVEL_GUEST && millis() - lastActivityTime > 30000UL) {
        isLoggingIn = false;
        inputBuffer = "";
        Serial.println("AccessManager: ekran logowania zamkniety po 30 s.");
        return true;
    }
    if (currentLevel > LEVEL_GUEST) {
        if (millis() - lastActivityTime > LOGOUT_TIMEOUT) {
            currentLevel = LEVEL_GUEST;
            isLoggingIn = false;
            inputBuffer = "";
            logger.addEvent("WYLOG.", "(AUTO)");
            Serial.println("AccessManager: AUTO-WYLOGOWANIE do P1.");
            return true; // Zwracamy informację, że system kogoś wylogował
        }
    }
    return false;
}

void AccessManager::logout() {
    currentLevel = LEVEL_GUEST;
    isLoggingIn = false;
    inputBuffer = "";
}
