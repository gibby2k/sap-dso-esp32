#ifndef LCD_MANAGER_H
#define LCD_MANAGER_H

#include <LiquidCrystal_I2C.h>
#include "Config.h"
#include "SystemState.h"
#include "EventLogger.h"

// =====================================================================
//  LCD 20x4
//   wiersz 0 : pasek zegara   "16:46:53  09.12.2026"  (rysuje tickZegar())
//   wiersze 1-3: tresc ekranu
//  Kazdy ekran nadpisuje cale wiersze 1-3 (dopelnione spacjami) - bez
//  lcd.clear(), wiec nic nie miga, a pasek zegara zostaje na miejscu.
// =====================================================================
#define LCD_TRESC 3          // liczba wierszy tresci (menu i listy pokazuja 3 pozycje)

class LcdManager {
  private:
    LiquidCrystal_I2C lcd;
    int ostSekunda = -1;     // pamiec paska zegara (rysowany tylko przy zmianie)
    bool podswietlone = true;
    unsigned long ostAktywnosc = 0;
    void wiersz(int r, const String& s);                 // wiersz dopelniony do 20 znakow
    void tresc(const String& a, const String& b, const String& c);  // wiersze 1-3

  public:
    LcdManager();
    void begin();                                 // inicjalizacja LCD (I2C, adres LCD_ADDR)
    void showStartup();                           // ekran startowy z wersja programu (0,5 s)
    void tickZegar();        // pasek zegara (wiersz 0) - wolac czesto z petli glownej
    // wygaszanie podswietlenia (LCD_WYGASZANIE_MS bez klawisza; alarm/usterka = zawsze swieci)
    void aktywnosc();                         // klawisz / nowe zdarzenie -> podswietlenie wlaczone, odliczanie od nowa
    bool uspiony();                           // podswietlenie zgaszone (pierwszy klawisz tylko budzi)
    void tickPodswietlenie(bool wymuszone);   // z petli glownej

    void updateStatus(SystemState state, int level); // odrysowanie ekranu dla biezacego stanu centrali
    // Ekran stanu (alarm) rysowany bez czyszczenia LCD - mozna odswiezac co 0,5 s
    void renderStatus(SystemState state, int level, int remainingSec, String miejsce, bool lineBlocked);

    void showLoginScreen(String maskedPass);      // ekran wpisywania kodu dostepu
    void showInfo(String line1, String line2);    // komunikat chwilowy (popup)
    void showRows(String line1, String line2, String line3 = "");   // BEZ czyszczenia (bez migania)

    void showMenu(int cursorIndex, int scrollOffset); // menu glowne z kursorem
    void showInfoNetwork(int page, String ip, long rssi, bool wifiOk, bool mqttOk); // zakladka SYSTEM: wersja, siec, czas pracy (przewijana)

    void showResetConfirm(int cursor);            // potwierdzenie kasowania pamieci zdarzen (NIE/TAK)

    void showZegarMenu(int cursor, bool ntpOk, int h, int m); // menu ZEGAR: NTP albo reczne ustawienie
    void showClockEdit(int cursor, int h, int m); // edycja godziny (cursor 0 = godziny, 1 = minuty)

    void showEventLog(LogEvent event, int currentIndex, int totalCount); // jeden wpis pamieci zdarzen

};

// Rozwiniecie skrotow tylko na LCD (panel WWW dostaje teksty pelne).
// Zwraca rozwiniety tekst, jesli miesci sie w maxLen znakach, inaczej oryginal.
String lcdRozwin(const String& s, int maxLen = LCD_COLS);
int menuPozEkranu(int idx);   // indeks pozycji menu -> pozycja na ekranie (ALARM RECZNY = 0)
int menuIdxZPoz(int poz);                         // pozycja na ekranie menu -> indeks pozycji

#endif
