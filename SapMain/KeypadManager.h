#ifndef KEYPAD_MANAGER_H
#define KEYPAD_MANAGER_H

#include <Arduino.h>

// Klawiatura membranowa 4x4 odczytywana przez ekspander PCF8575 (I2C)
void initKeypad();
void checkKeypad();                               // odczyt klawiatury, przekazanie klawisza do SystemController

#endif
