// Brzeczyk centrali: sygnaly alarmow, uszkodzen, klawiszy i testow (opis w BuzzerManager.h).
#include "BuzzerManager.h"
#include "EkranGlowny.h"
#include <Preferences.h>
#include "Config.h"
#include "SystemState.h"
#include "LiniaConfig.h"
#include "SensorManager.h"
#include "Testy.h"
#include "DsoManager.h"
#include "EventLogger.h"
extern EventLogger logger;
#include "SapLog.h"          // Serial -> takze konsola WWW (MQTT) - zawsze ostatni #include

extern SystemState currentState;

static bool opc[BUZ_OPCJI] = { true, true, true, false };          // ALARMY, USZKODZENIA, KLAWISZE, TESTOWE
static const char* const OPC_NAZWA[BUZ_OPCJI] = { "ALARMY", "USZKODZENIA", "DZWIEK KLAWISZY", "ALARMY TESTOWE" };
static const char* const OPC_KLUCZ[BUZ_OPCJI] = { "al", "us", "kl", "te" };
static bool gra = false;                   // czy teraz wysylany jest ton
static unsigned long klikDo = 0;           // koniec kliku klawisza
static unsigned long usterkaDo = 0;        // koniec sygnalu nowej usterki
static unsigned long testDo = 0;           // koniec sygnalu alarmu testowego
static bool wyciszonyPozar = false;        // A w ALARMIE II st. (do kasowania)
static SystemState ostStan = STATE_IDLE;
static int ostUsterki = 0;

static void ton(bool wl) {
  if (wl == gra) return;
  gra = wl;
  ledcWriteTone(PIN_BUZZER, wl ? BUZZER_HZ : 0);
}

void buzzerInit() {
  Preferences p; p.begin("sap_buz", true);
  for (int i = 0; i < BUZ_OPCJI; i++) opc[i] = p.getBool(OPC_KLUCZ[i], opc[i]);
  p.end();
  ledcAttach(PIN_BUZZER, BUZZER_HZ, 8);
  ledcWriteTone(PIN_BUZZER, 0);
  gra = false;
  Serial.printf("BuzzerManager: brzeczyk na GPIO %d (%d Hz), alarmy %s, uszkodzenia %s, klawisze %s, testowe %s\n",
                PIN_BUZZER, BUZZER_HZ, opc[0] ? "TAK" : "NIE", opc[1] ? "TAK" : "NIE", opc[2] ? "TAK" : "NIE", opc[3] ? "TAK" : "NIE");
  ton(true); delay(80); ton(false);        // krotki sygnal startu (test, czy brzeczyk dziala)
}

bool buzzerAlarmyWylaczone() { return !opc[BUZ_ALARMY]; }

void buzzerKlik() {
  // ton wlaczany OD RAZU - obsluga klawisza (rysowanie LCD po I2C) trwa dluzej niz sam klik
  if (opc[BUZ_KLAWISZE]) { klikDo = millis() + 40; ton(true); }
}

void buzzerKolejnyAlarm() {
  if (!opc[BUZ_ALARMY]) return;                 // ALARMY: NIE = blokowanie
  wyciszonyPozar = false;                       // jak w centralach komercyjnych: nowe zdarzenie zdejmuje wyciszenie
  testDo = millis() + 1000; ton(true);          // w T2 (cisza) - jeden sygnal 1 s
}

void buzzerAlarmTestowy() {
  if (opc[BUZ_TESTOWE]) { testDo = millis() + 300; ton(true); }
}

// ---- menu 8.BRZECZYK ----
static void bzLista(int k) {
  EkranListy& e = ekranListy;
  e.pytanie = false; e.przewijana = -1; e.naglowek = false; e.edycja = false;
  e.tytul = "BRZECZYK"; e.n = BUZ_OPCJI; e.kursor = k;
  for (int i = 0; i < BUZ_OPCJI; i++) {
    String s = String(OPC_NAZWA[i]) + ":";
    while (s.length() < 16) s += " ";
    e.w[i] = s + (opc[i] ? "TAK" : "NIE");
  }
  e.stopka = "#=TAK/NIE C=WROC";
  rysujEkranListy();
}
void buzzerMenuStart() { bzLista(0); }
bool buzzerMenuKlawisz(char key) {
  EkranListy& e = ekranListy;
  if (key == 'C') return false;
  if (key == '2' && e.kursor > 0) bzLista(e.kursor - 1);
  else if (key == '8' && e.kursor < BUZ_OPCJI - 1) bzLista(e.kursor + 1);
  else if (key == '#') {
    int i = e.kursor; opc[i] = !opc[i];
    Preferences p; p.begin("sap_buz", false); p.putBool(OPC_KLUCZ[i], opc[i]); p.end();
    char st[16]; snprintf(st, sizeof(st), "BRZ.%s", i == BUZ_ALARMY ? "ALARMY" : i == BUZ_USZKODZENIA ? "USZKODZ." : i == BUZ_KLAWISZE ? "KLAWISZE" : "TESTOWE");
    logger.addEvent(st, opc[i] ? "TAK" : "NIE");
    Serial.printf("BuzzerManager: %s -> %s\n", OPC_NAZWA[i], opc[i] ? "TAK" : "NIE");
    bzLista(i);
  }
  return true;
}

void buzzerWycisz() {
  if (currentState == STATE_FIRE_ALARM && !wyciszonyPozar) {
    wyciszonyPozar = true;
    Serial.println("BuzzerManager: brzeczyk wyciszony (A) - do kasowania");
  }
}

// ta sama lista usterek co dioda USZKODZENIE i ekran (linie, wejscia, DSO, zasilanie, pomiar szyny, siec)
static int ileUsterekBuz() { return liczbaUsterekLed(); }

void buzzerTick() {
  unsigned long now = millis();

  // zmiany stanu: nowy alarm II st. -> wyciszenie traci waznosc; koniec alarmu -> cisza
  if (currentState != ostStan) {
    if (currentState == STATE_FIRE_ALARM || currentState == STATE_IDLE) wyciszonyPozar = false;
    ostStan = currentState;
  }
  // nowa usterka (kazda z listy usterek): jeden sygnal 0,6 s
  int u = ileUsterekBuz();
  if (u > ostUsterki && opc[BUZ_USZKODZENIA]) usterkaDo = now + 600;
  ostUsterki = u;

  // TEST SYGNALIZACJI (menu TESTOWANIE): krotki sygnal co sekunde - test brzeczyka niezaleznie od trybu
  if (testSygnAktywny()) { ton((now % 1000) < 150); return; }
  bool wl = false;
  if (opc[BUZ_ALARMY]) {                                                                             // NIE = blokowanie
    if (currentState == STATE_PRE_ALARM)                         wl = (now % 1000) < 250;          // 1x na sekunde
    else if (currentState == STATE_FIRE_ALARM && !wyciszonyPozar) wl = (now % 400) < 200;           // szybko
  }
  if ((long)(testDo - now) > 0) wl = true;
  if ((long)(usterkaDo - now) > 0) wl = true;
  if ((long)(klikDo - now) > 0) wl = true;
  ton(wl);
}