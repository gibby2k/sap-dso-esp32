#ifndef LED_MANAGER_H
#define LED_MANAGER_H

#include <Arduino.h>

// =====================================================================
//  Listwa LED WS2812B-8 (panel sygnalizacyjny centrali), nr 1 na gorze, nr 8 na dole
//   nr  kolor       napis                   swieci ciagle                         miga
//   1   czerwony    ALARM POZAROWY          T2 (po potwierdzeniu), alarm II st.   alarm I st. przed potwierdzeniem
//   2   niebieski   PERSONEL OBECNY         personel obecny                       -
//   3   zolty       USZKODZENIE             usterka potwierdzona (klawisz A)      usterka niepotwierdzona
//   4   zolty       BLOKOWANIE              blokada linii/wejscia, brzeczyk, DSO  -
//   5   zolty       TESTOWANIE              dowolny test (strefa, DSO, PK, syg.)  -
//   6   fioletowy   KOMUNIKAT DSO           DSO odtwarza                          -
//   7   zielony     POLACZENIE              Wi-Fi i MQTT OK                       - (zgaszona + usterka)
//   8   zielony     ZASILANIE               szyna 12 V w normie                   szyna poza norma (+ usterka)
//  Listwa jest zamontowana odwrotnie (LED_ODWROCONA): fizyczna dioda 0 = nr 8 (dol).
//  Po starcie: test listwy (nr 1..8 od gory po kolei na bialo, potem cala listwa R, G, B) - ok. 3,5 s.
//  Menu TESTOWANIE -> TEST SYGNALIZ.: wszystkie diody swieca w swoich kolorach.
// =====================================================================

void ledInit();     // po initVent()
void ledTick();                                   // z petli glownej: odswieza listwe tylko przy zmianie
const char* ledStany();          // "21000011" - 0 zgaszona, 1 swieci, 2 miga (kolejnosc jak na listwie)
bool ledStanyZmienione();        // true raz po kazdej zmianie (wymusza telemetrie)     // z petli glownej (odswieza listwe tylko przy zmianie, ok. co 50 ms)

#endif
