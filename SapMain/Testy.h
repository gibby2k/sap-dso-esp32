#ifndef TESTY_H
#define TESTY_H

#include <Arduino.h>

// =====================================================================
//  TESTOWANIE: alarmy testowe, test STREF, test DSO, test wentylacji (oddymiania), test sygnalizacji (LED).
//  TEST DSO: ON = komunikat "rozpoczecie testow" x2, OFF = "zakonczenie testow" x2.
//  Komunikat "prace serwisowe" - tylko z panelu operatora DSO.
//  - Test trwa do recznego wylaczenia (OFF) - wyjscie z ekranu klawiszem C
//    go NIE przerywa.
//  - Alarm przerywa test DSO i wentylacji (bez komunikatu na ekranie,
//    tylko wpis w pamieci zdarzen).
//  - Strefa w tescie: zadzialanie czujki na KAZDEJ linii tej strefy nie
//    uruchamia procedury alarmowej - centrala pokazuje "ALARM TESTOWY / L:4 | S:01",
//    zapisuje wpis i dopisuje go do listy ALARMY TESTOWE. Alarm z innych stref dziala normalnie.
//    Test strefy nie jest pamietany po restarcie (bezpieczny kierunek).
// =====================================================================

void testyMenuStart();                            // wejscie do menu TESTOWANIE
bool testyMenuKlawisz(char key);       // false = wyjscie z TESTOWANIA

bool testWentAktywny();                           // trwa test ktoregos z wyjsc PK2-PK4
bool testSygnAktywny();                           // trwa test sygnalizacji (diody, brzeczyk)
bool strefaWTescie(int strefaNr);                 // strefa przelaczona w stan testowania
int  liczbaTestowAktywnych();                     // liczba trwajacych testow
int  listaTestow(String* out, int max); // np. "TEST DSO", "S01 BIURO"

void testyPrzerwijAlarm();               // alarm: koniec testu DSO i wentylacji (bez komunikatu)
void testStrefyZadzialanie(int idxWejscia, bool pokazKomunikat);   // czujka w strefie w tescie

#endif
