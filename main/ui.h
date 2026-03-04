#ifndef UI_H
#define UI_H

#include <Arduino.h>
#include <U8g2lib.h>

// ===================== DISPLAY CONFIG ======================
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C
#define OLED_SDA 21
#define OLED_SCL 22

extern U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2;

// ===================== BUTTON INITIALIZATION ========================
#include "buttons.h"

// ===================== UI STRUCTURES =======================
enum Screen
{
  HOME,
  WIFI_MENU,
  SCAN_WIFI
};

struct UIState
{
  Screen currentScreen;
  int selectedIndex;
  int topIndex;
};

extern UIState ui;
extern volatile bool needsRedraw;

// ===================== MENU DATA ===========================
extern const char *wifiMenu[];
extern const int wifiMenuSize;

extern const int lineHeight;
extern const int visibleRows;
extern const int textMargin;

// ===================== FUNCTION DECLARATIONS ================
bool handleButtons();
void showBootAnimation();
void drawUI();
void drawMenu(const char **items, int total);

#endif // UI_H
