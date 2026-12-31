#ifndef BUZZER_MANAGER_H
#define BUZZER_MANAGER_H
#include <Arduino.h>
// =====================================================================
//  Brzeczyk centrali (GPIO 13, sygnal PWM - brzeczyk bez generatora)
//   - ALARM I STOPNIA: przerywany sygnal do potwierdzenia (A)
//   - WERYFIKACJA (T2): cisza
//   - ALARM II STOPNIA: szybki sygnal; klawisz A na klawiaturze centrali wycisza (do kasowania)
//   - nowe uszkodzenie: jeden sygnal 0,6 s
//   - klik przy kazdym klawiszu FIZYCZNEJ klawiatury (z panelu WWW cisza)
//   - alarm testowy (linia w tescie zadzialala): krotki sygnal
//   - TEST SYGNALIZ. (menu TESTOWANIE): krotki sygnal co sekunde, niezaleznie od ustawien
//  menu 8.BRZECZYK - lista TAK/NIE (pamietana w NVS), tylko z klawiatury centrali.
//  ALARMY: NIE = blokowanie (lista blokad, dioda BLOKOWANIE).
// =====================================================================
enum BuzzerOpcja { BUZ_ALARMY = 0, BUZ_USZKODZENIA, BUZ_KLAWISZE, BUZ_TESTOWE, BUZ_OPCJI };
void buzzerInit();                                // konfiguracja PWM brzeczyka (GPIO 13)
void buzzerTick();                 // z petli glownej
void buzzerKlik();                 // klawisz fizycznej klawiatury
void buzzerWycisz();               // klawisz A na klawiaturze centrali w ALARMIE II st. - cisza do kasowania
void buzzerAlarmTestowy();         // linia w tescie zadzialala
void buzzerKolejnyAlarm();         // kolejna linia w trakcie alarmu - sygnal 1 s, zdjecie wyciszenia (A)
bool buzzerAlarmyWylaczone();      // ALARMY: NIE (blokowanie)
void buzzerMenuStart();            // menu 8.BRZECZYK (ekran listy)
bool buzzerMenuKlawisz(char key);  // false = wyjscie z podmenu
#endif
