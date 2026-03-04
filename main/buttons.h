#ifndef BUTTONS_H
#define BUTTONS_H

#include <Arduino.h>

// ===================== BUTTON PINS =========================
#define BUTTON_TOP 25
#define BUTTON_BOTTOM 27
#define BUTTON_CENTER 33
#define BUTTON_LEFT 32
#define BUTTON_RIGHT 26

// ===================== FUNCTION DECLARATIONS ================
void initButtons();
bool isButtonPressed(int pin);
bool handleButtons();

#endif // BUTTONS_H
