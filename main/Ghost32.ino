#include <Wire.h>
#include <U8g2lib.h>
#include <SPI.h>

#include "ui.h"
#include "wifi_tools.h"

// ===========================================================
//                          SETUP
// ===========================================================
void setup()
{
  Serial.begin(115200);
  Wire.begin(OLED_SDA, OLED_SCL);

  u8g2.begin();
  u8g2.clearBuffer();
  u8g2.sendBuffer();

  initButtons();

  // Boot animation (will be quick if you keep skull arrays)
  showBootAnimation();

  needsRedraw = true;
  Serial.println("Ghost32 UI Ready!");
}

// ===========================================================
//                           LOOP
// ===========================================================
void loop()
{
  static unsigned long lastUIRedraw = 0;

  // === 1. Handle button inputs ===
  if (handleButtons())
    needsRedraw = true;

  // === 2. Redraw UI (if needed) ===
  unsigned long now = millis();
  if (needsRedraw && now - lastUIRedraw > 33) // ~30 FPS limit
  {
    u8g2.clearBuffer();
    drawUI();
    u8g2.sendBuffer();
    lastUIRedraw = now;
    needsRedraw = false;
  }
}
