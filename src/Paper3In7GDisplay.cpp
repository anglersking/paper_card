#include "PaperScreenConfig.h"

#include "Paper3In7GDisplay.h"

Paper3In7GDisplay::Paper3In7GDisplay()
  : Adafruit_GFX(PAPER_SCREEN_LOGICAL_WIDTH, PAPER_SCREEN_LOGICAL_HEIGHT),
    pagePending(false),
    ready(false),
    dirty(false),
    refreshing(false),
    nativeRotation(1) {
  fillNative(EPD_3IN7G_WHITE);
  dirty = false;
}

void Paper3In7GDisplay::init() {
  DEV_Module_Init();
  EPD_3IN7G_Init_Fast();
  ready = true;
}

void Paper3In7GDisplay::setFullWindow() {
}

void Paper3In7GDisplay::firstPage() {
  pagePending = true;
}

bool Paper3In7GDisplay::nextPage() {
  if (!pagePending) return false;
  display();
  pagePending = false;
  return false;
}

void Paper3In7GDisplay::display() {
  if (refreshing || !dirty) return;
  refreshing = true;
  if (!ready) {
    DEV_Module_Init();
    ready = true;
  }
  EPD_3IN7G_Display(frameBuffer);
  dirty = false;
  refreshing = false;
}

void Paper3In7GDisplay::hibernate() {
  if (!ready) return;
  EPD_3IN7G_Sleep();
  DEV_Module_Exit();
  ready = false;
}

void Paper3In7GDisplay::powerOff() {
  hibernate();
}

void Paper3In7GDisplay::setRotation(uint8_t r) {
  nativeRotation = r & 3;
  rotation = 0;
  _width = WIDTH;
  _height = HEIGHT;
}

void Paper3In7GDisplay::drawPixel(int16_t x, int16_t y, uint16_t color) {
  if ((x < 0) || (y < 0) || (x >= _width) || (y >= _height)) return;

  int16_t nx;
  int16_t ny;
  logicalToNative(x, y, nx, ny);
  setNativePixel(nx, ny, mapColor(color));
}

void Paper3In7GDisplay::fillScreen(uint16_t color) {
  fillNative(mapColor(color));
}

uint8_t Paper3In7GDisplay::mapColor(uint16_t color) const {
  switch (color) {
    case GxEPD_BLACK:
      return EPD_3IN7G_BLACK;
    case GxEPD_RED:
      return EPD_3IN7G_RED;
    case GxEPD_YELLOW:
      return EPD_3IN7G_YELLOW;
    default:
      return EPD_3IN7G_WHITE;
  }
}

void Paper3In7GDisplay::setNativePixel(int16_t x, int16_t y, uint8_t color) {
  if ((x < 0) || (y < 0) || (x >= nativeWidth) || (y >= nativeHeight)) return;

  const size_t index = (x / 4) + y * ((nativeWidth + 3) / 4);
  const uint8_t shift = (3 - (x & 3)) * 2;
  const uint8_t next = (frameBuffer[index] & ~(0x03 << shift)) | ((color & 0x03) << shift);
  if (frameBuffer[index] == next) return;
  frameBuffer[index] = next;
  dirty = true;
}

void Paper3In7GDisplay::logicalToNative(int16_t x, int16_t y, int16_t &nx, int16_t &ny) const {
  int16_t canvasWidth = nativeWidth;
  int16_t canvasHeight = nativeHeight;
  if (nativeRotation == 1 || nativeRotation == 3) {
    canvasWidth = nativeHeight;
    canvasHeight = nativeWidth;
  }

  const int16_t lx = x + (canvasWidth - WIDTH) / 2;
  const int16_t ly = y + (canvasHeight - HEIGHT) / 2;

  switch (nativeRotation) {
    case 1:
      nx = nativeWidth - 1 - ly;
      ny = lx;
      break;
    case 2:
      nx = nativeWidth - 1 - lx;
      ny = nativeHeight - 1 - ly;
      break;
    case 3:
      nx = ly;
      ny = nativeHeight - 1 - lx;
      break;
    default:
      nx = lx;
      ny = ly;
      break;
  }
}

void Paper3In7GDisplay::fillNative(uint8_t color) {
  const uint8_t packed = ((color & 0x03) << 6) | ((color & 0x03) << 4) | ((color & 0x03) << 2) | (color & 0x03);
  memset(frameBuffer, packed, sizeof(frameBuffer));
  dirty = true;
}
