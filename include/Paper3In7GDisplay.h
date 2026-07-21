#pragma once

#include <Adafruit_GFX.h>

#include "EPD_3in7g.h"
#include "PaperScreenConfig.h"

class Paper3In7GDisplay : public Adafruit_GFX {
public:
  static constexpr int16_t nativeWidth = EPD_3IN7G_WIDTH;
  static constexpr int16_t nativeHeight = EPD_3IN7G_HEIGHT;
  static constexpr size_t bufferSize = ((nativeWidth + 3) / 4) * nativeHeight;

  Paper3In7GDisplay();

  void init();
  void setFullWindow();
  void firstPage();
  bool nextPage();
  void display();
  void hibernate();
  void powerOff();

  void setRotation(uint8_t r) override;
  void drawPixel(int16_t x, int16_t y, uint16_t color) override;
  void fillScreen(uint16_t color) override;

private:
  uint8_t frameBuffer[bufferSize];
  bool pagePending;
  bool ready;
  bool dirty;
  bool refreshing;
  uint8_t nativeRotation;

  uint8_t mapColor(uint16_t color) const;
  void setNativePixel(int16_t x, int16_t y, uint8_t color);
  void logicalToNative(int16_t x, int16_t y, int16_t &nx, int16_t &ny) const;
  void fillNative(uint8_t color);
};
