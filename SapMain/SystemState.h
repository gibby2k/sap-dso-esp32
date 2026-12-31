#ifndef SYSTEM_STATE_H
#define SYSTEM_STATE_H

enum SystemState {
  STATE_IDLE = 0,           // Czuwanie
  STATE_PRE_ALARM = 1,      // T1 - Alarm Wstępny 
  STATE_VERIFICATION = 2,   // T2 - Weryfikacja 
  STATE_FIRE_ALARM = 3,     // POŻAR 
  STATE_MENU = 4            // Obsluga menu systemowego
};

#endif
