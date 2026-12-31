#ifndef SYSTEM_CONTROLLER_H
#define SYSTEM_CONTROLLER_H

#include <Arduino.h>
#include "SystemState.h"
#include "AccessManager.h"

// Czasy alarmowania dwustopniowego (ustawiane w menu KONFIGURACJA)
extern uint16_t timeT1; // czas w sekundach
extern uint16_t timeT2; // czas w sekundach

#define PIN_BUILTIN_LED 2

int menuPozEkranu(int idx);   // zdefiniowane w LcdManager.cpp
class SystemController {
  private:
    unsigned long timerStart;
    unsigned long lastBlink;
    bool ledState;
    int detectedLineId;

// --- ZMIENNE DO MENU ---
    int menuCursorIndex;
    int menuScrollOffset;
    bool inSubMenu;
    int subMenuCursor; 
    const int MENU_MAX_ITEMS = 10; // pozycje menu glownego

    void activateFireAlarm();                     // przejscie w stan POZAR: wentylatory, komunikat ewakuacyjny, zdarzenie
    void resetSystem();                           // skasowanie alarmu: kasowanie czujek, po alarmie II st. komunikat odwolujacy, czuwanie

    // --- METODY DO MENU ---
    void enterMenu();
    void executeMenuAction();                     // wejscie w wybrana pozycje menu

    bool isEditingConfig;
    bool ewakKod = false;       // T2 -> klawisz 5 -> kod P2/P3 -> # = ewakuacja (alarm II st.)
    bool ewakReczny = false;    // ekran kodu ALARM RECZNY (klawisz 5 w czuwaniu)
    int kzEtap = 0, kzPoziom = 2; String kzNowy, kzBuf;   // zmiana kodow (0 wybor, 1 nowy, 2 powtorz)
    void kzEkran();                               // ekran ZMIANA KODOW
    bool kzKlawisz(char key);                     // klawisz na ekranie ZMIANA KODOW (false = wyjscie)
    void alarmReczny();                           // ALARM RECZNY: od razu alarm II stopnia
    String ewakBuf;
    unsigned long ewakOd = 0;
    void ewakEkran();                             // ekran kodu (ewakuacja w T2 z panelu WWW lub ALARM RECZNY)
    void ewakKlawisz(char key);                   // klawisz na ekranie kodu
    bool alarmBlokMenu = false; // lista blokad otwarta w trakcie alarmu (D, P2)

    int editHour = 12;
    int editMinute = 0;
    int clockPartIndex = 0; // 0 = godziny, 1 = minuty

  public:
    SystemController();
    void begin();                                 // dioda na plytce, komunikat startowy
    void loop();                                  // odliczanie T1/T2, odswiezanie ekranow
    void onSensorSignal(int lineId);              // zadzialanie linii lub wejscia alarmowego
    void onAckPressed();                          // klawisz A: potwierdzenie alarmu (T1 -> T2) lub usterek
    void onResetPressed();                        // klawisz B: skasowanie alarmu (P2/P3)
    void handleInput(char key);                   // klawisz z centrali albo z panelu WWW
    int getRemainingTime();                       // sekundy do konca T1 lub T2 (0 poza odliczaniem)
    void exitMenu();                              // wyjscie z menu do czuwania
    
    // --- SYSTEM POPUP DLA WIZUALIZACJI ---
    void showPopup(String line1, String line2, unsigned long ms = 1500);   // komunikat na LCD i WWW
    bool ewakAktywne() { return ewakKod; }                  // ekran kodu recznej ewakuacji
    int  ewakDlugosc() { return ewakBuf.length(); }
    bool ewakRecznyAktywny() { return ewakReczny; }        // klawisz 5 w czuwaniu (ALARM RECZNY)
    bool getPopupActive() { return popupActive; }
    int getDetectedLine() { return detectedLineId; }
    String getPopupL1() { return popupL1; }
    String getPopupL2() { return popupL2; }

    // --- POBIERANIE DANYCH DLA JSON ---
    int getMenuSubCursor() { return subMenuCursor; }
    int getEditHour() { return editHour; }
    int getEditMinute() { return editMinute; }
    int getClockPartIndex() { return clockPartIndex; }

    int getMenuCursor() { 
        if (inSubMenu) return subMenuCursor + 1; 
        return menuPozEkranu(menuCursorIndex);   // 0 = ALARM RECZNY, 1..8 = pozycje 1..8
    } 
    
    // Zmiana stanu alarmu (np. T1 -> pozar, kasowanie) zamyka liste blokad otwarta w alarmie
    void zamknijNakladke() { alarmBlokMenu = false; }

    int getMenuPage() { 
        extern SystemState currentState;
        if (alarmBlokMenu) return 2;   // lista blokad w alarmie
        if (currentState == STATE_IDLE) return 20;   // ekran glowny czuwania (lista z kursorem)
        if (!inSubMenu) return 0; 
        if (menuCursorIndex == 0) return 12;  // KONFIGURACJA: ekran listy (wejscia, T1/T2, pytania)
        if (menuCursorIndex == 1) return 2;   // lista blokad (ekran listy)
        if (menuCursorIndex == 2) return 12;  // TESTOWANIE: ekran listy
        if (menuCursorIndex == 3) return 4; 
        if (menuCursorIndex == 4) return 40; 
        if (menuCursorIndex == 5) return isEditingConfig ? 51 : 5; 
        if (menuCursorIndex == 6) return 6; 
        if (menuCursorIndex == 7) return 12;  // BRZECZYK - ekran listy TAK/NIE
        if (menuCursorIndex == 9) return 32;  // ZMIANA KODOW (tylko na centrali)
        return 99; 
    }

  private:
    bool popupActive = false;
    String popupL1 = "";
    String popupL2 = "";
};
#endif
