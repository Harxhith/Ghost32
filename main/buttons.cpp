#include "buttons.h"
#include "ui.h"

// ===========================================================
//                     BUTTON INITIALIZATION
// ===========================================================
void initButtons()
{
  pinMode(BUTTON_TOP, INPUT_PULLUP);
  pinMode(BUTTON_BOTTOM, INPUT_PULLUP);
  pinMode(BUTTON_CENTER, INPUT_PULLUP);
  pinMode(BUTTON_LEFT, INPUT_PULLUP);
  pinMode(BUTTON_RIGHT, INPUT_PULLUP);
}

// ===========================================================
//                     BUTTON READING
// ===========================================================
bool isButtonPressed(int pin)
{
  return digitalRead(pin) == LOW;
}

// returns true when the UI state changed and needs redraw
bool handleButtons()
{
  static unsigned long lastDebounce = 0;
  static unsigned long lastPressTime = 0;
  unsigned long now = millis();

  // Basic global debounce (100 ms)
  if (now - lastDebounce < 100)
    return false;
  lastDebounce = now;

  bool topPressed = isButtonPressed(BUTTON_TOP);
  bool bottomPressed = isButtonPressed(BUTTON_BOTTOM);
  bool centerPressed = isButtonPressed(BUTTON_CENTER);
  bool leftPressed = isButtonPressed(BUTTON_LEFT);
  bool rightPressed = isButtonPressed(BUTTON_RIGHT);

  bool changed = false;

  // --- Per-button press cooldown (prevents double press across screens) ---
  const unsigned long pressCooldown = 300; // 300 ms after each valid press
  static unsigned long lastTopPress = 0;
  static unsigned long lastBottomPress = 0;
  static unsigned long lastCenterPress = 0;
  static unsigned long lastLeftPress = 0;
  static unsigned long lastRightPress = 0;

  auto canPress = [&](unsigned long &lastTime) -> bool
  {
    if (now - lastTime >= pressCooldown)
    {
      lastTime = now;
      return true;
    }
    return false;
  };

  switch (ui.currentScreen)
  {
  case HOME:
    if (centerPressed && canPress(lastCenterPress))
    {
      ui.currentScreen = WIFI_MENU;
      ui.selectedIndex = 0;
      ui.topIndex = 0;
      changed = true;
    }
    break;
  case WIFI_MENU:
    if (topPressed && canPress(lastTopPress))
    {
      ui.selectedIndex = max(0, ui.selectedIndex - 1);
      changed = true;
    }
    if (bottomPressed && canPress(lastBottomPress))
    {
      ui.selectedIndex = min(wifiMenuSize - 1, ui.selectedIndex + 1);
      changed = true;
    }
    if (centerPressed && canPress(lastCenterPress))
    {
      if (strcmp(wifiMenu[ui.selectedIndex], "Scan Networks") == 0)
      {
        ui.currentScreen = SCAN_WIFI;
        ui.selectedIndex = 0;
        ui.topIndex = 0;
        changed = true;
      }
    }
    if (leftPressed && canPress(lastLeftPress))
    {
      ui.currentScreen = HOME;
      ui.selectedIndex = 0;
      ui.topIndex = 0;
      changed = true;
    }
    break;

  case SCAN_WIFI:
    // This page handles its own buttons in drawUI
    changed = true;
    break;

  } // end switch

  return changed;
}
