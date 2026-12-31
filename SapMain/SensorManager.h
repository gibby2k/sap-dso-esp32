#ifndef SENSOR_MANAGER_H
#define SENSOR_MANAGER_H

#include <Arduino.h>
#include "LiniaConfig.h"   // miejsceLinii(), strefaNazwa(), liniaNr(), ...

void initSensors();          // ustawia piny aktywnych wejsc (wywolywane tez po zmianie konfiguracji)
void checkSensors();                              // z petli glownej: ocena stanu linii i wejsc, zglaszanie alarmow i usterek
void resetSensorLatches();                        // kasowanie pamieci alarmow i czujek (odciecie zasilania linii)
bool isLineBlocked();        // czy jakakolwiek linia jest zablokowana

// linie analogowe DOR-40 (GPIO 35 i 39) i kasowanie czujek odcieciem zasilania linii (PK1, GPIO 15)
void  kasujZasilanieLinii();      // wywolywane przy kasowaniu alarmu (resetSensorLatches) i na starcie
float pradLiniiKanalu(int k);     // [mA] prad linii analogowej (0 = GPIO 35, 1 = GPIO 39) - diagnostyka
bool  szynaMierzona();            // pomiar szyny 12 V jest wiarygodny
bool  liniaWAlarmie(int idx);     // pamiec alarmu linii (do skasowania) - wizualizacja
bool  liniaZwarta(int idx);       // usterka ZWARCIE na wejsciu analogowym
float napiecieSzyny();           // [V] szyna 12 V (PIN_ZASILANIE) albo nominalne 12,7 V
bool  liniaPrzerwana(int idx);    // usterka PRZERWA / BRAK CZUJKI (EOL odciety)
bool  wejscieWUsterce(int idx);   // wejscie typu SYGNAL USTERKI aktywne
bool  wejscieAktywneTeraz(int idx); // biezacy stan wejscia nie-alarmowego (wizualizacja)

void  sensoryWatchdog();          // dopisanie zadania pomiarowego do watchdoga (z setupWatchdog)
int   diagSensorsJson(char* b, int size, int czesc);   // 0 = szyna i linie, 1 = wejscia WE   // strona diagnostyczna

#endif
