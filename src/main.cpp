#include <Arduino.h>
#include <esp_system.h>
#include <math.h>
#include <Fonts/FreeSansBold18pt7b.h>
#include <Fonts/FreeSansBold24pt7b.h>
#include <Fonts/FreeSansBoldOblique12pt7b.h>

#include "PaperScreenConfig.h"
#include "Paper3In7GDisplay.h"

Paper3In7GDisplay display;

static constexpr uint16_t PAPER_ACCENT = GxEPD_RED;
static constexpr uint16_t PAPER_WARM = GxEPD_YELLOW;

// 120x32 monochrome bitmap rendered from "口袋先知".
static const uint8_t zhPocketProphet[480] PROGMEM = {
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x03, 0x07, 0x18, 0x00, 0x00, 0x3C, 0x00, 0x00, 0x80, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x03, 0x87, 0x38, 0x00, 0x1C, 0x38, 0x00, 0x00, 0xE0, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x07, 0x07, 0x1C, 0x00, 0x1C, 0x38, 0x00, 0x00, 0xE0, 0x00, 0x00,
  0x07, 0xFF, 0xFF, 0x80, 0x06, 0x03, 0x00, 0x80, 0x1C, 0x38, 0x00, 0x01, 0xC0, 0x0F, 0xFC,
  0x07, 0xFF, 0xFF, 0x80, 0x0E, 0x03, 0x0F, 0x80, 0x38, 0x38, 0x00, 0x01, 0xE0, 0x0F, 0xF8,
  0x07, 0x00, 0x03, 0x80, 0x1E, 0x03, 0xFF, 0x80, 0x3F, 0xFF, 0xF8, 0x01, 0xFF, 0xCC, 0x18,
  0x07, 0x00, 0x03, 0x80, 0x3E, 0x3F, 0xF8, 0x00, 0x7F, 0xFF, 0xF8, 0x03, 0xFF, 0xCC, 0x18,
  0x07, 0x00, 0x03, 0x80, 0x7E, 0xFF, 0x80, 0x00, 0x70, 0x38, 0x00, 0x03, 0x1C, 0x0C, 0x18,
  0x07, 0x00, 0x03, 0x80, 0x6E, 0xE0, 0xC0, 0x00, 0xE0, 0x38, 0x00, 0x07, 0x1C, 0x0C, 0x18,
  0x07, 0x00, 0x03, 0x80, 0x0E, 0x00, 0xE1, 0x00, 0x00, 0x38, 0x00, 0x06, 0x18, 0x0C, 0x18,
  0x07, 0x00, 0x03, 0x80, 0x0E, 0x0C, 0x71, 0x80, 0x00, 0x38, 0x00, 0x02, 0x18, 0x0C, 0x18,
  0x07, 0x00, 0x03, 0x80, 0x0E, 0x1C, 0x3F, 0x80, 0x00, 0x38, 0x00, 0x00, 0x18, 0x0C, 0x18,
  0x07, 0x00, 0x03, 0x80, 0x0E, 0x0E, 0x1F, 0x83, 0xFF, 0xFF, 0xFF, 0x00, 0x18, 0x0C, 0x18,
  0x07, 0x00, 0x03, 0x80, 0x00, 0x08, 0x07, 0x03, 0xFF, 0xFF, 0xFF, 0x07, 0xFF, 0xCC, 0x18,
  0x07, 0x00, 0x03, 0x80, 0x7F, 0xFF, 0xFF, 0xC0, 0x03, 0x8E, 0x00, 0x07, 0xFF, 0xCC, 0x18,
  0x07, 0x00, 0x03, 0x80, 0x7F, 0xFF, 0xFF, 0xC0, 0x03, 0x8E, 0x00, 0x00, 0x18, 0x0C, 0x18,
  0x07, 0x00, 0x03, 0x80, 0x00, 0x76, 0x00, 0x00, 0x03, 0x8E, 0x00, 0x00, 0x38, 0x0C, 0x18,
  0x07, 0x00, 0x03, 0x80, 0x00, 0xE7, 0x08, 0x00, 0x03, 0x8E, 0x00, 0x00, 0x38, 0x0C, 0x18,
  0x07, 0x00, 0x03, 0x80, 0x03, 0xC3, 0x1C, 0x00, 0x03, 0x8E, 0x00, 0x00, 0x3C, 0x0C, 0x18,
  0x07, 0x00, 0x03, 0x80, 0x07, 0xC1, 0xF8, 0x00, 0x07, 0x0E, 0x00, 0x00, 0x7F, 0x0C, 0x18,
  0x07, 0xFF, 0xFF, 0x80, 0x1F, 0xC1, 0xE0, 0x00, 0x07, 0x0E, 0x06, 0x00, 0x67, 0x8C, 0x18,
  0x07, 0xFF, 0xFF, 0x80, 0x7D, 0xC0, 0xF0, 0x00, 0x0E, 0x0E, 0x07, 0x00, 0xE3, 0xCF, 0xF8,
  0x07, 0x00, 0x03, 0x80, 0x71, 0xC8, 0x7C, 0x00, 0x1E, 0x0E, 0x07, 0x01, 0xC1, 0xCF, 0xFC,
  0x07, 0x00, 0x03, 0x80, 0x21, 0xFC, 0x1F, 0xC0, 0x7C, 0x0E, 0x0E, 0x03, 0xC0, 0xCC, 0x1C,
  0x07, 0x00, 0x00, 0x00, 0x01, 0xF8, 0x07, 0x81, 0xF8, 0x07, 0xFE, 0x07, 0x80, 0x0C, 0x1C,
  0x00, 0x00, 0x00, 0x00, 0x01, 0xE0, 0x01, 0x81, 0xE0, 0x07, 0xFC, 0x07, 0x00, 0x1C, 0x1C,
  0x00, 0x00, 0x00, 0x00, 0x03, 0x80, 0x00, 0x00, 0x80, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};

enum ZhGlyphIndex : uint8_t {
  ZH_TOU, ZH_ZI, ZH_LIU, ZH_YAO, ZH_SUAN, ZH_MING,
  ZH_XING, ZH_ZUO, ZH_YUN, ZH_SHI, ZH_TIAN, ZH_QI,
  ZH_WEN, ZH_BU
};

static const uint8_t zhGlyphs[][72] PROGMEM = {
  { // 骰
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1F, 0xC7, 0xE0, 0x10, 0x46, 0x60,
    0x10, 0x44, 0x60, 0x13, 0xC4, 0x60, 0x12, 0x44, 0x60, 0x12, 0x44, 0x60,
    0x12, 0x4C, 0x78, 0x7F, 0xFC, 0x00, 0x60, 0x30, 0x00, 0x60, 0x3F, 0xF0,
    0x1F, 0xCF, 0xF0, 0x18, 0xC4, 0x20, 0x1F, 0xC6, 0x60, 0x18, 0xC6, 0xC0,
    0x18, 0xC3, 0xC0, 0x1F, 0xC3, 0x80, 0x18, 0xC3, 0xC0, 0x18, 0xCE, 0xF8,
    0x19, 0xFC, 0x38, 0x19, 0x90, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
  },
  { // 子
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0F, 0xFF, 0xE0, 0x0F, 0xFF, 0xE0,
    0x00, 0x01, 0xC0, 0x00, 0x07, 0x00, 0x00, 0x0E, 0x00, 0x00, 0x18, 0x00,
    0x00, 0x18, 0x00, 0x00, 0x18, 0x00, 0x3F, 0xFF, 0xF8, 0x3F, 0xFF, 0xF8,
    0x00, 0x18, 0x00, 0x00, 0x18, 0x00, 0x00, 0x18, 0x00, 0x00, 0x18, 0x00,
    0x00, 0x18, 0x00, 0x00, 0x18, 0x00, 0x00, 0x38, 0x00, 0x00, 0xF0, 0x00,
    0x00, 0xE0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
  },
  { // 六
    0x00, 0x00, 0x00, 0x00, 0x30, 0x00, 0x00, 0x30, 0x00, 0x00, 0x38, 0x00,
    0x00, 0x38, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3F, 0xFF, 0xF8,
    0x3F, 0xFF, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x83, 0x00,
    0x01, 0xC3, 0x00, 0x01, 0x83, 0x80, 0x03, 0x81, 0x80, 0x03, 0x01, 0xC0,
    0x07, 0x00, 0xE0, 0x06, 0x00, 0x60, 0x0C, 0x00, 0x70, 0x1C, 0x00, 0x30,
    0x38, 0x00, 0x38, 0x10, 0x00, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
  },
  { // 爻
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x06, 0x01, 0xC0,
    0x07, 0x87, 0x80, 0x01, 0xEE, 0x00, 0x00, 0x7C, 0x00, 0x00, 0x7E, 0x00,
    0x01, 0xC7, 0x80, 0x0F, 0x81, 0xC0, 0x1E, 0x00, 0xF0, 0x00, 0x00, 0x20,
    0x03, 0x01, 0xC0, 0x03, 0x83, 0x80, 0x01, 0x83, 0x00, 0x00, 0xC6, 0x00,
    0x00, 0x7C, 0x00, 0x00, 0x3C, 0x00, 0x00, 0xFF, 0x00, 0x07, 0xC7, 0xF8,
    0x3F, 0x00, 0xF8, 0x38, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
  },
  { // 算
    0x00, 0x00, 0x00, 0x06, 0x02, 0x00, 0x06, 0x07, 0x00, 0x0C, 0x06, 0x08,
    0x1F, 0xFF, 0xF8, 0x39, 0x98, 0xC0, 0x31, 0x08, 0x00, 0x07, 0xFF, 0xC0,
    0x04, 0x00, 0x40, 0x04, 0x00, 0x40, 0x07, 0xFF, 0xC0, 0x04, 0x00, 0x40,
    0x07, 0xFF, 0xC0, 0x04, 0x00, 0x40, 0x04, 0x00, 0x40, 0x07, 0xFF, 0xE0,
    0x01, 0x81, 0x00, 0x7F, 0xFF, 0xFC, 0x01, 0x81, 0x00, 0x03, 0x01, 0x00,
    0x1E, 0x01, 0x00, 0x1C, 0x01, 0x80, 0x18, 0x00, 0x00, 0x00, 0x00, 0x00
  },
  { // 命
    0x00, 0x00, 0x00, 0x00, 0x30, 0x00, 0x00, 0x38, 0x00, 0x00, 0x7C, 0x00,
    0x00, 0xCE, 0x00, 0x01, 0x83, 0x80, 0x03, 0x01, 0xF0, 0x0F, 0xFF, 0x7C,
    0x19, 0xFF, 0x18, 0x70, 0x00, 0x00, 0x20, 0x00, 0x00, 0x1F, 0xCF, 0xF0,
    0x0F, 0xCF, 0xE0, 0x08, 0x4C, 0x20, 0x08, 0x4C, 0x20, 0x08, 0x4C, 0x20,
    0x08, 0x4C, 0x20, 0x0F, 0xCC, 0x20, 0x0F, 0xCC, 0x60, 0x08, 0x4C, 0xE0,
    0x18, 0x4C, 0xC0, 0x08, 0x0C, 0x00, 0x00, 0x0C, 0x00, 0x00, 0x00, 0x00
  },
  { // 星
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0F, 0xFF, 0xE0,
    0x0F, 0xFF, 0xE0, 0x0C, 0x00, 0x60, 0x0F, 0xFF, 0xE0, 0x0C, 0x00, 0x60,
    0x0C, 0x00, 0x60, 0x0F, 0xFF, 0xE0, 0x00, 0x18, 0x00, 0x06, 0x18, 0x00,
    0x0F, 0xFF, 0xF0, 0x0F, 0xFF, 0xF0, 0x18, 0x18, 0x00, 0x30, 0x18, 0x00,
    0x07, 0xFF, 0xE0, 0x07, 0xFF, 0xE0, 0x00, 0x18, 0x00, 0x3F, 0xFF, 0xF8,
    0x3F, 0xFF, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
  },
  { // 座
    0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x1C, 0x00, 0x00, 0x0C, 0x00,
    0x1F, 0xFF, 0xF8, 0x1F, 0xFF, 0xF8, 0x18, 0x06, 0x00, 0x18, 0xC4, 0x70,
    0x18, 0xC4, 0x60, 0x19, 0x84, 0x60, 0x19, 0xC4, 0xE0, 0x19, 0x64, 0xF8,
    0x1B, 0x35, 0x98, 0x1A, 0x07, 0x80, 0x18, 0x04, 0x00, 0x19, 0xFF, 0xF0,
    0x19, 0xFF, 0xF0, 0x18, 0x04, 0x00, 0x30, 0x04, 0x00, 0x30, 0x04, 0x00,
    0x73, 0xFF, 0xFC, 0x23, 0xFF, 0xFC, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
  },
  { // 运
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x18, 0x00, 0x00, 0x18, 0x7F, 0xF0,
    0x0C, 0x00, 0x00, 0x0C, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0xFF, 0xFC, 0x3C, 0x0C, 0x00, 0x0C, 0x0C, 0x00, 0x0C, 0x18, 0x80,
    0x0C, 0x18, 0xC0, 0x0C, 0x18, 0x60, 0x0C, 0x30, 0x60, 0x0C, 0x37, 0xF0,
    0x0C, 0xFF, 0xF8, 0x0C, 0x40, 0x00, 0x1E, 0x00, 0x00, 0x3F, 0xC0, 0x18,
    0x70, 0xFF, 0xF8, 0x20, 0x0F, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
  },
  { // 势
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x06, 0x02, 0x00, 0x06, 0x06, 0x00,
    0x3F, 0x9F, 0xE0, 0x06, 0x06, 0x60, 0x06, 0x06, 0x60, 0x06, 0x16, 0x60,
    0x3F, 0x9E, 0x60, 0x3E, 0x0F, 0x60, 0x06, 0x1B, 0xE8, 0x1E, 0x31, 0x6C,
    0x0C, 0x70, 0x38, 0x00, 0x30, 0x00, 0x00, 0x30, 0x20, 0x1F, 0xFF, 0xE0,
    0x00, 0x60, 0x60, 0x00, 0xE0, 0x60, 0x01, 0xC0, 0xE0, 0x07, 0x81, 0xC0,
    0x3E, 0x07, 0xC0, 0x18, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
  },
  { // 天
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0F, 0xFF, 0xE0, 0x0F, 0xFF, 0xE0,
    0x00, 0x38, 0x00, 0x00, 0x38, 0x00, 0x00, 0x30, 0x00, 0x00, 0x30, 0x00,
    0x00, 0x30, 0x00, 0x3F, 0xFF, 0xF8, 0x3F, 0xFF, 0xF8, 0x00, 0x38, 0x00,
    0x00, 0x6C, 0x00, 0x00, 0x6C, 0x00, 0x00, 0x66, 0x00, 0x00, 0xC7, 0x00,
    0x01, 0xC3, 0x80, 0x07, 0x81, 0xE0, 0x1F, 0x00, 0xF8, 0x3C, 0x00, 0x78,
    0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
  },
  { // 气
    0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x03, 0x80, 0x00, 0x07, 0x00, 0x00,
    0x07, 0xFF, 0xF8, 0x0F, 0xFF, 0xF8, 0x1C, 0x00, 0x00, 0x3B, 0xFF, 0xC0,
    0x73, 0xFF, 0xC0, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1F, 0xFF, 0xC0,
    0x1F, 0xFF, 0xC0, 0x00, 0x00, 0xC0, 0x00, 0x00, 0xC0, 0x00, 0x00, 0xC0,
    0x00, 0x00, 0xC0, 0x00, 0x00, 0xC0, 0x00, 0x00, 0x48, 0x00, 0x00, 0x6C,
    0x00, 0x00, 0x7C, 0x00, 0x00, 0x38, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00
  },
  { // 问
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x06, 0x3F, 0xF0,
    0x07, 0x3F, 0xF0, 0x03, 0x00, 0x30, 0x00, 0x00, 0x30, 0x18, 0x00, 0x30,
    0x18, 0x00, 0x30, 0x19, 0xFE, 0x30, 0x19, 0xFE, 0x30, 0x19, 0x82, 0x30,
    0x19, 0x82, 0x30, 0x19, 0x82, 0x30, 0x19, 0x82, 0x30, 0x19, 0xFE, 0x30,
    0x19, 0xFE, 0x30, 0x18, 0x00, 0x30, 0x18, 0x00, 0x30, 0x18, 0x00, 0x30,
    0x18, 0x00, 0xF0, 0x18, 0x00, 0xE0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
  },
  { // 卜
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0x00, 0x00, 0x06, 0x00, 0x00,
    0x06, 0x00, 0x00, 0x06, 0x00, 0x00, 0x06, 0x00, 0x00, 0x06, 0x00, 0x00,
    0x07, 0x80, 0x00, 0x07, 0xC0, 0x00, 0x06, 0x70, 0x00, 0x06, 0x38, 0x00,
    0x06, 0x1E, 0x00, 0x06, 0x0F, 0x00, 0x06, 0x03, 0xC0, 0x06, 0x01, 0x80,
    0x06, 0x00, 0x00, 0x06, 0x00, 0x00, 0x06, 0x00, 0x00, 0x06, 0x00, 0x00,
    0x06, 0x00, 0x00, 0x06, 0x00, 0x00, 0x07, 0x00, 0x00, 0x00, 0x00, 0x00
  },
};

// ===================== 8x13 像素字体 =====================
static const unsigned char f8[][13] PROGMEM = {
  {0,0,0,0,0,0,0,0,0,0,0,0,0},
  {0,8,8,8,8,8,8,0,8,0,0,0,0},
  {0,20,20,20,0,0,0,0,0,0,0,0,0},
  {0,20,20,62,20,40,124,40,40,0,0,0,0},
  {0,8,30,40,28,10,60,8,8,0,0,0,0},
  {0,66,164,72,16,32,72,148,8,0,0,0,0},
  {0,16,40,40,16,42,68,68,58,0,0,0,0},
  {0,8,8,8,0,0,0,0,0,0,0,0,0},
  {0,4,8,16,16,16,16,16,8,4,0,0,0},
  {0,32,16,8,8,8,8,8,16,32,0,0,0},
  {0,0,8,42,28,42,8,0,0,0,0,0,0},
  {0,0,0,8,8,62,8,8,0,0,0,0,0},
  {0,0,0,0,0,0,0,24,8,16,0,0,0},
  {0,0,0,0,0,62,0,0,0,0,0,0,0},
  {0,0,0,0,0,0,0,0,8,0,0,0,0},
  {0,2,4,8,8,16,16,32,64,0,0,0,0},
  {0,28,34,38,42,50,34,34,28,0,0,0,0},
  {0,8,24,40,8,8,8,8,62,0,0,0,0},
  {0,28,34,2,4,8,16,32,62,0,0,0,0},
  {0,62,4,8,28,2,2,34,28,0,0,0,0},
  {0,4,12,20,36,68,126,4,4,0,0,0,0},
  {0,62,32,60,2,2,2,34,28,0,0,0,0},
  {0,28,34,32,60,34,34,34,28,0,0,0,0},
  {0,62,2,4,8,16,16,32,32,0,0,0,0},
  {0,28,34,34,28,34,34,34,28,0,0,0,0},
  {0,28,34,34,34,30,2,34,28,0,0,0,0},
  {0,0,0,8,0,0,0,8,0,0,0,0,0},
  {0,0,0,8,0,0,0,24,8,16,0,0,0},
  {0,0,2,12,48,48,12,2,0,0,0,0,0},
  {0,0,0,0,62,0,62,0,0,0,0,0,0},
  {0,0,32,24,6,6,24,32,0,0,0,0,0},
  {0,28,34,2,4,8,8,0,8,0,0,0,0},
  {0,28,34,74,86,76,32,30,0,0,0,0,0},
  {0,8,20,34,34,62,34,34,34,0,0,0,0},
  {0,60,34,34,60,34,34,34,60,0,0,0,0},
  {0,28,34,32,32,32,32,34,28,0,0,0,0},
  {0,60,34,34,34,34,34,34,60,0,0,0,0},
  {0,62,32,32,60,32,32,32,62,0,0,0,0},
  {0,62,32,32,60,32,32,32,32,0,0,0,0},
  {0,28,34,32,32,46,34,34,30,0,0,0,0},
  {0,34,34,34,62,34,34,34,34,0,0,0,0},
  {0,28,8,8,8,8,8,8,28,0,0,0,0},
  {0,14,4,4,4,4,4,36,24,0,0,0,0},
  {0,34,36,40,48,40,36,34,34,0,0,0,0},
  {0,32,32,32,32,32,32,32,62,0,0,0,0},
  {0,34,54,42,42,34,34,34,34,0,0,0,0},
  {0,34,50,42,38,34,34,34,34,0,0,0,0},
  {0,28,34,34,34,34,34,34,28,0,0,0,0},
  {0,60,34,34,60,32,32,32,32,0,0,0,0},
  {0,28,34,34,34,42,36,34,30,0,0,0,0},
  {0,60,34,34,60,40,36,34,34,0,0,0,0},
  {0,28,34,32,28,2,34,34,28,0,0,0,0},
  {0,62,8,8,8,8,8,8,8,0,0,0,0},
  {0,34,34,34,34,34,34,34,28,0,0,0,0},
  {0,34,34,34,20,20,20,8,8,0,0,0,0},
  {0,34,34,34,42,42,54,34,34,0,0,0,0},
  {0,34,34,20,8,20,34,34,34,0,0,0,0},
  {0,34,34,20,8,8,8,8,8,0,0,0,0},
  {0,62,2,4,8,16,32,32,62,0,0,0,0},
  {0,28,16,16,16,16,16,16,28,0,0,0,0},
  {0,64,32,16,16,8,8,4,2,0,0,0,0},
  {0,28,4,4,4,4,4,4,28,0,0,0,0},
  {0,8,20,34,0,0,0,0,0,0,0,0,0},
  {0,0,0,0,0,0,0,0,0,0,62,0,0},
  {0,16,8,4,0,0,0,0,0,0,0,0,0},
  {0,0,0,28,2,30,34,34,30,0,0,0,0},
  {0,32,32,60,34,34,34,34,60,0,0,0,0},
  {0,0,0,28,34,32,32,34,28,0,0,0,0},
  {0,2,2,30,34,34,34,34,30,0,0,0,0},
  {0,0,0,28,34,62,32,34,28,0,0,0,0},
  {0,4,10,8,30,8,8,8,8,0,0,0,0},
  {0,0,0,30,34,30,2,28,34,28,0,0,0},
  {0,32,32,60,34,34,34,34,34,0,0,0,0},
  {0,8,0,24,8,8,8,8,28,0,0,0,0},
  {0,4,0,12,4,4,4,4,36,24,0,0,0},
  {0,32,32,34,36,56,36,34,34,0,0,0,0},
  {0,24,8,8,8,8,8,8,28,0,0,0,0},
  {0,0,0,54,42,42,34,34,34,0,0,0,0},
  {0,0,0,60,34,34,34,34,34,0,0,0,0},
  {0,0,0,28,34,34,34,34,28,0,0,0,0},
  {0,0,0,60,34,34,60,32,32,0,0,0,0},
  {0,0,0,30,34,34,30,2,3,0,0,0,0},
  {0,0,0,46,50,32,32,32,32,0,0,0,0},
  {0,0,0,30,32,28,2,34,28,0,0,0,0},
  {0,8,30,8,8,8,8,10,4,0,0,0,0},
  {0,0,0,34,34,34,34,34,30,0,0,0,0},
  {0,0,0,34,34,34,20,20,8,0,0,0,0},
  {0,0,0,34,34,42,42,54,34,0,0,0,0},
  {0,0,0,34,20,8,20,34,34,0,0,0,0},
  {0,0,0,34,34,30,2,34,28,0,0,0,0},
  {0,0,0,62,4,8,16,32,62,0,0,0,0},
  {0,6,8,8,48,8,8,8,6,0,0,0,0},
  {0,8,8,8,8,8,8,8,8,0,0,0,0},
  {0,48,8,8,6,8,8,8,48,0,0,0,0},
  {0,48,72,6,0,0,0,0,0,0,0,0,0},
};

void drawStr(int16_t x, int16_t y, const char *s, uint16_t color = GxEPD_BLACK) {
  while (*s) {
    char c = *s;
    if (c >= 32 && c <= 126) {
      for (int8_t r = 0; r < 13; r++) {
        uint8_t b = pgm_read_byte(&f8[c-32][r]);
        for (int8_t col = 0; col < 8; col++)
          if (b & (0x80 >> col)) display.drawPixel(x+col, y+r, color);
      }
    }
    x += 10; s++;
  }
}

void drawBig(int16_t x, int16_t y, char c, int s, uint16_t color = GxEPD_BLACK) {
  if (c < 32 || c > 126) return;
  for (int8_t r = 0; r < 13; r++) {
    uint8_t b = pgm_read_byte(&f8[c-32][r]);
    for (int8_t col = 0; col < 8; col++)
      if (b & (0x80 >> col)) display.fillRect(x+col*s, y+r*s, s, s, color);
  }
}

void drawStrBig(int16_t x, int16_t y, const char *s, int scale, uint16_t color = GxEPD_BLACK) {
  for (const char *p = s; *p; p++) {
    drawBig(x, y, *p, scale, color);
    x += 8*scale + 2;
  }
}

// ===================== 地球线框装饰 =====================
void drawGlobe(int16_t cx, int16_t cy, int16_t r, uint16_t color = GxEPD_BLACK) {
  // 外圈
  display.drawCircle(cx, cy, r, color);
  // 经线（4条弧，用像素近似）
  for (int16_t angle = -80; angle <= 80; angle += 40) {
    float rad = angle * 3.14159 / 180.0;
    for (int16_t y1 = cy - r; y1 <= cy + r; y1++) {
      int16_t dy = y1 - cy;
      if (dy*dy > r*r) continue;
      int16_t x1 = cx + (int16_t)(cos(rad) * sqrt(r*r - dy*dy));
      display.drawPixel(x1, y1, color);
    }
  }
  // 纬线（4条横弧）
  for (int16_t lat = -60; lat <= 60; lat += 40) {
    float rad = lat * 3.14159 / 180.0;
    int16_t yy = cy + (int16_t)(r * sin(rad));
    int16_t r2 = (int16_t)(r * cos(rad));
    display.drawFastHLine(cx - r2, yy, r2*2 + 1, color);
  }
}

void drawThickCircle(int16_t cx, int16_t cy, int16_t r, int8_t weight, uint16_t color) {
  for (int8_t i = 0; i < weight; i++) {
    display.drawCircle(cx, cy, r + i, color);
    if (i > 0) display.drawCircle(cx, cy, r - i, color);
  }
}

void drawPocketProphetRings() {
  drawThickCircle(100, -7, 84, 2, GxEPD_WHITE);
  drawThickCircle(100, -7, 52, 2, GxEPD_WHITE);
  drawThickCircle(61, -5, 54, 2, GxEPD_WHITE);
  drawThickCircle(139, -5, 54, 2, GxEPD_WHITE);
  drawThickCircle(100, 48, 39, 2, GxEPD_WHITE);
}

void drawGfxText(int16_t x, int16_t baseline, const GFXfont *font, const char *text, uint16_t color) {
  display.setFont(font);
  display.setTextColor(color);
  display.setCursor(x, baseline);
  display.print(text);
  display.setFont(NULL);
}

void drawCenteredGfxText(int16_t baseline, const GFXfont *font, const char *text, uint16_t color) {
  int16_t x1, y1;
  uint16_t w, h;
  display.setFont(font);
  display.getTextBounds(text, 0, baseline, &x1, &y1, &w, &h);
  display.setTextColor(color);
  display.setCursor((display.width() - w) / 2 - x1, baseline);
  display.print(text);
  display.setFont(NULL);
}

void drawZhText(int16_t x, int16_t y, const uint8_t *glyphs, uint8_t glyphCount, uint16_t color) {
  for (uint8_t i = 0; i < glyphCount; i++) {
    display.drawBitmap(x + i * 26, y, zhGlyphs[glyphs[i]], 24, 24, color);
  }
}

void drawPageTitle(const uint8_t *glyphs, uint8_t glyphCount, const char *english) {
  drawZhText(12, 10, glyphs, glyphCount, PAPER_ACCENT);
  drawGfxText(12, 52, &FreeSansBoldOblique12pt7b, english, PAPER_WARM);
  display.drawFastHLine(12, 60, 176, PAPER_WARM);
}

void drawDiePip(int16_t x, int16_t y) {
  display.fillCircle(x, y, 5, GxEPD_BLACK);
}

void drawDieFace(int16_t x, int16_t y, int16_t size, uint8_t value) {
  display.fillRoundRect(x, y, size, size, 10, GxEPD_WHITE);
  display.drawRoundRect(x, y, size, size, 10, GxEPD_WHITE);

  int16_t left = x + size / 4;
  int16_t mid = x + size / 2;
  int16_t right = x + size * 3 / 4;
  int16_t top = y + size / 4;
  int16_t center = y + size / 2;
  int16_t bottom = y + size * 3 / 4;

  if (value == 1 || value == 3 || value == 5) drawDiePip(mid, center);
  if (value >= 2) {
    drawDiePip(left, top);
    drawDiePip(right, bottom);
  }
  if (value >= 4) {
    drawDiePip(right, top);
    drawDiePip(left, bottom);
  }
  if (value == 6) {
    drawDiePip(left, center);
    drawDiePip(right, center);
  }
}

uint8_t castYao() {
  uint8_t sum = 0;
  for (uint8_t i = 0; i < 3; i++) sum += random(0, 2) ? 3 : 2;
  return sum;
}

void drawYaoLine(int16_t x, int16_t y, int16_t w, uint8_t value) {
  bool yang = (value == 7 || value == 9);
  if (yang) {
    display.fillRect(x, y, w, 6, GxEPD_WHITE);
  } else {
    display.fillRect(x, y, w / 2 - 8, 6, GxEPD_WHITE);
    display.fillRect(x + w / 2 + 8, y, w / 2 - 8, 6, GxEPD_WHITE);
  }
  if (value == 6 || value == 9) display.drawCircle(x + w + 18, y + 3, 5, GxEPD_WHITE);
}

void drawConstellation(uint8_t seed) {
  int16_t lastX = -1, lastY = -1;
  for (uint8_t i = 0; i < 6; i++) {
    int16_t x = 34 + ((i * 31 + seed * 9) % 132);
    int16_t y = 74 + ((i * 17 + seed * 11) % 48);
    if (lastX >= 0) display.drawLine(lastX, lastY, x, y, GxEPD_WHITE);
    display.fillCircle(x, y, i % 2 ? 2 : 3, GxEPD_WHITE);
    lastX = x;
    lastY = y;
  }
}

void drawWeatherIcon() {
  display.drawCircle(55, 93, 16, GxEPD_WHITE);
  display.drawLine(55, 66, 55, 74, GxEPD_WHITE);
  display.drawLine(55, 112, 55, 120, GxEPD_WHITE);
  display.drawLine(28, 93, 36, 93, GxEPD_WHITE);
  display.drawLine(74, 93, 82, 93, GxEPD_WHITE);
  display.fillCircle(102, 106, 18, GxEPD_WHITE);
  display.fillCircle(124, 99, 24, GxEPD_WHITE);
  display.fillCircle(149, 108, 17, GxEPD_WHITE);
  display.fillRect(91, 108, 71, 18, GxEPD_WHITE);
}

static const char *astroSigns[] = {
  "ARIES", "TAURUS", "GEMINI", "CANCER", "LEO", "VIRGO",
  "LIBRA", "SCORPIO", "SAGITT", "CAPRIC", "AQUARI", "PISCES"
};

static const char *astroNotes[] = {
  "GOOD TIMING", "STAY QUIET", "TRY THE DOOR",
  "CALL IT LUCK", "CLEAR SIGNAL", "SMALL YES"
};

static const uint8_t deepseekUsageBars[] = {22, 35, 48, 44, 62, 59, 73};

float normDeg(float angle) {
  while (angle < 0) angle += 360.0f;
  while (angle >= 360.0f) angle -= 360.0f;
  return angle;
}

bool angleInSweep(float angle, float start, float sweep) {
  const float delta = normDeg(angle - start);
  return delta <= sweep;
}

void drawDonutSegment(int16_t cx, int16_t cy, int16_t outerR, int16_t innerR, float startDeg, float sweepDeg, uint16_t color) {
  startDeg = normDeg(startDeg);
  if (sweepDeg >= 360.0f) sweepDeg = 359.9f;

  const int16_t outerSq = outerR * outerR;
  const int16_t innerSq = innerR * innerR;
  for (int16_t y = cy - outerR; y <= cy + outerR; y++) {
    for (int16_t x = cx - outerR; x <= cx + outerR; x++) {
      const int16_t dx = x - cx;
      const int16_t dy = y - cy;
      const int16_t distSq = dx * dx + dy * dy;
      if (distSq < innerSq || distSq > outerSq) continue;

      const float angle = normDeg(atan2f((float)dy, (float)dx) * 180.0f / PI + 90.0f);
      if (angleInSweep(angle, startDeg, sweepDeg)) display.drawPixel(x, y, color);
    }
  }
}

void drawDonutGauge(int16_t cx, int16_t cy, uint8_t percent) {
  drawDonutSegment(cx, cy, 34, 20, 0.0f, 360.0f, GxEPD_WHITE);
  drawDonutSegment(cx, cy, 34, 20, 0.0f, percent * 3.6f, PAPER_ACCENT);
  display.fillCircle(cx, cy, 18, GxEPD_BLACK);

  char percentText[8];
  snprintf(percentText, sizeof(percentText), "%u%%", percent);
  drawStr(cx - 14, cy - 5, percentText, GxEPD_WHITE);
}

void drawBarChart(int16_t x, int16_t y, int16_t w, int16_t h, const uint8_t *values, uint8_t count) {
  display.drawFastHLine(x, y + h, w, GxEPD_WHITE);
  const int16_t gap = 3;
  const int16_t barW = (w - gap * (count - 1)) / count;

  for (uint8_t i = 0; i < count; i++) {
    const int16_t barH = (h * values[i]) / 100;
    uint16_t color = GxEPD_WHITE;
    if (values[i] > 60) color = PAPER_ACCENT;
    else if (values[i] > 40) color = PAPER_WARM;
    display.fillRect(x + i * (barW + gap), y + h - barH, barW, barH, color);
  }
}

void drawCalendarDay(int16_t x, int16_t y, uint8_t day, bool today) {
  char dayText[3];
  snprintf(dayText, sizeof(dayText), "%u", day);

  if (today) {
    display.fillRoundRect(x - 7, y - 5, 31, 22, 5, PAPER_ACCENT);
    drawStr(x + (day < 10 ? 5 : 0), y, dayText, GxEPD_WHITE);
  } else {
    drawStr(x + (day < 10 ? 5 : 0), y, dayText, GxEPD_BLACK);
  }
}

void drawSunCloud(int16_t x, int16_t y) {
  display.fillCircle(x + 20, y + 19, 16, PAPER_WARM);
  for (uint8_t i = 0; i < 8; i++) {
    const float angle = i * PI / 4.0f;
    display.drawLine(x + 20 + cosf(angle) * 22, y + 19 + sinf(angle) * 22,
                     x + 20 + cosf(angle) * 28, y + 19 + sinf(angle) * 28, PAPER_WARM);
  }
  display.fillCircle(x + 38, y + 30, 13, GxEPD_WHITE);
  display.fillCircle(x + 54, y + 25, 18, GxEPD_WHITE);
  display.fillCircle(x + 72, y + 32, 12, GxEPD_WHITE);
  display.drawCircle(x + 38, y + 30, 13, GxEPD_BLACK);
  display.drawCircle(x + 54, y + 25, 18, GxEPD_BLACK);
  display.drawCircle(x + 72, y + 32, 12, GxEPD_BLACK);
  display.fillRect(x + 34, y + 31, 43, 15, GxEPD_WHITE);
  display.drawFastHLine(x + 34, y + 46, 43, GxEPD_BLACK);
}

void drawPageChrome(const char *section, const char *pageNumber) {
  drawStr(16, 12, "POCKET DESK", GxEPD_BLACK);
  drawStr(160, 12, section, PAPER_ACCENT);
  drawStr(348, 12, pageNumber, GxEPD_BLACK);
  display.drawFastHLine(16, 31, 384, GxEPD_BLACK);
  display.fillRect(16, 29, 68, 4, PAPER_WARM);
}

void pageCalendar() {
  static const char *weekdays[] = {"S", "M", "T", "W", "T", "F", "S"};
  static constexpr uint8_t daysInMonth = 31;
  static constexpr uint8_t firstWeekday = 3; // July 1, 2026 is Wednesday.
  static constexpr uint8_t today = 21;

  display.setFullWindow();
  display.firstPage();
  do {
    display.fillScreen(GxEPD_WHITE);

    drawPageChrome("CALENDAR", "02 / 04");
    drawGfxText(16, 67, &FreeSansBold18pt7b, "JULY", GxEPD_BLACK);
    drawGfxText(111, 67, &FreeSansBoldOblique12pt7b, "2026", PAPER_ACCENT);
    drawGfxText(300, 68, &FreeSansBold18pt7b, "09:42", GxEPD_BLACK);
    drawStr(300, 75, "TUE / BEIJING", PAPER_ACCENT);

    display.fillRoundRect(286, 96, 114, 95, 8, GxEPD_BLACK);
    drawSunCloud(302, 105);
    drawGfxText(302, 172, &FreeSansBold18pt7b, "24C", GxEPD_WHITE);
    drawStr(353, 155, "SUNNY", PAPER_WARM);
    drawStr(302, 178, "18 / 27C", GxEPD_WHITE);

    for (uint8_t column = 0; column < 7; column++) {
      uint16_t color = (column == 0 || column == 6) ? PAPER_ACCENT : GxEPD_BLACK;
      drawStr(27 + column * 36, 84, weekdays[column], color);
    }
    display.drawFastHLine(16, 101, 252, PAPER_WARM);

    for (uint8_t day = 1; day <= daysInMonth; day++) {
      const uint8_t cell = firstWeekday + day - 1;
      const uint8_t column = cell % 7;
      const uint8_t row = cell / 7;
      drawCalendarDay(20 + column * 36, 110 + row * 22, day, day == today);
    }

    display.fillRoundRect(16, 218, 384, 15, 3, PAPER_WARM);
    drawStr(24, 219, "TODAY / TUE 21", GxEPD_BLACK);
    drawStr(206, 219, "NO EVENTS", GxEPD_BLACK);
    drawStr(328, 219, "WEEK 30", GxEPD_BLACK);
  } while (display.nextPage());
}

// ===================== 口袋先知主页 =====================
void pageMain() {
  display.setFullWindow();
  display.firstPage();
  do {
    display.fillScreen(GxEPD_WHITE);

    drawPageChrome("HOME", "01 / 04");
    drawGfxText(16, 78, &FreeSansBold24pt7b, "Hello.", GxEPD_BLACK);
    drawGfxText(18, 108, &FreeSansBoldOblique12pt7b, "Make something", PAPER_ACCENT);
    drawGfxText(18, 135, &FreeSansBoldOblique12pt7b, "useful today.", PAPER_ACCENT);
    drawStr(18, 151, "TUESDAY / JULY 21, 2026", GxEPD_BLACK);

    // Geometric desk-scene illustration using the panel's four native colors.
    display.fillCircle(318, 91, 50, PAPER_WARM);
    display.fillCircle(318, 91, 31, GxEPD_WHITE);
    display.fillTriangle(234, 187, 316, 69, 396, 187, PAPER_ACCENT);
    display.fillTriangle(265, 187, 316, 111, 368, 187, GxEPD_BLACK);
    display.fillCircle(316, 150, 12, PAPER_WARM);
    display.fillRect(220, 187, 180, 5, GxEPD_BLACK);

    display.drawRoundRect(16, 178, 178, 46, 6, GxEPD_BLACK);
    drawStr(28, 187, "09:42", GxEPD_BLACK);
    drawStr(98, 187, "24C SUNNY", PAPER_ACCENT);
    drawStr(28, 205, "AI SERVICES / 3", GxEPD_BLACK);
    display.fillCircle(174, 207, 5, PAPER_WARM);

  } while (display.nextPage());
}

void pageDice() {
  uint8_t title[] = {ZH_TOU, ZH_ZI};
  uint8_t value = random(1, 7);
  char rollText[12];
  snprintf(rollText, sizeof(rollText), "ROLL %u", value);

  display.setFullWindow();
  display.firstPage();
  do {
    display.fillScreen(GxEPD_BLACK);
    drawPageTitle(title, 2, "DICE");
    drawDieFace(64, 76, 72, value);
    drawCenteredGfxText(184, &FreeSansBold18pt7b, rollText, GxEPD_WHITE);
  } while (display.nextPage());
}

void pageLiuYao() {
  uint8_t title[] = {ZH_LIU, ZH_YAO, ZH_SUAN, ZH_MING};
  uint8_t yao[6];
  uint8_t moving = 0;
  for (uint8_t i = 0; i < 6; i++) {
    yao[i] = castYao();
    if (yao[i] == 6 || yao[i] == 9) moving++;
  }
  char movingText[16];
  snprintf(movingText, sizeof(movingText), "MOVING %u", moving);

  display.setFullWindow();
  display.firstPage();
  do {
    display.fillScreen(GxEPD_BLACK);
    drawPageTitle(title, 4, "LIU YAO");
    for (uint8_t i = 0; i < 6; i++) drawYaoLine(31, 158 - i * 17, 118, yao[i]);
    drawStr(58, 184, movingText, GxEPD_WHITE);
  } while (display.nextPage());
}

void pageAstro() {
  uint8_t title[] = {ZH_XING, ZH_ZUO, ZH_YUN, ZH_SHI};
  uint8_t signIndex = random(0, 12);
  uint8_t noteIndex = random(0, 6);

  display.setFullWindow();
  display.firstPage();
  do {
    display.fillScreen(GxEPD_BLACK);
    drawPageTitle(title, 4, "ASTRO");
    drawConstellation(signIndex);
    drawCenteredGfxText(151, &FreeSansBold18pt7b, astroSigns[signIndex], GxEPD_WHITE);
    drawStr(38, 176, astroNotes[noteIndex], GxEPD_WHITE);
  } while (display.nextPage());
}

void pageWeather() {
  uint8_t title[] = {ZH_TIAN, ZH_QI};
  const char *tempText = "24C";

  display.setFullWindow();
  display.firstPage();
  do {
    display.fillScreen(GxEPD_BLACK);
    drawPageTitle(title, 2, "WEATHER");
    drawWeatherIcon();
    drawCenteredGfxText(165, &FreeSansBold24pt7b, tempText, GxEPD_WHITE);
    drawStr(34, 184, "LOCAL / API SLOT", GxEPD_WHITE);
  } while (display.nextPage());
}

void pageAI() {
  uint8_t title[] = {ZH_WEN, ZH_BU};

  display.setFullWindow();
  display.firstPage();
  do {
    display.fillScreen(GxEPD_BLACK);
    drawZhText(12, 10, title, 2, GxEPD_WHITE);
    drawGfxText(70, 33, &FreeSansBoldOblique12pt7b, "AI ORACLE", GxEPD_WHITE);
    display.drawFastHLine(12, 48, 176, GxEPD_WHITE);

    display.fillRoundRect(24, 72, 152, 70, 9, PAPER_WARM);
    display.fillTriangle(70, 141, 92, 141, 74, 160, PAPER_WARM);
    drawCenteredGfxText(122, &FreeSansBold24pt7b, "ASK", GxEPD_BLACK);

    drawStr(42, 172, "MODEL SLOT READY", GxEPD_WHITE);
    drawStr(62, 186, "OFFLINE UI", GxEPD_WHITE);
  } while (display.nextPage());
}

struct AIService {
  const char *name;
  const char *value;
  const char *detail;
  uint8_t percent;
  uint16_t color;
  bool enabled;
};

static const AIService aiServices[] = {
  {"DEEPSEEK", "36.80 CNY", "BALANCE / USED 61%", 61, PAPER_ACCENT, true},
  {"CODEX", "43% WEEKLY", "RESET IN 3D 12H", 43, GxEPD_BLACK, true},
  {"CLAUDE", "18% SESSION", "RESET AT 14:00", 18, PAPER_WARM, true},
};

void drawAIServiceRow(int16_t y, const AIService &service) {
  drawStr(22, y, service.name, service.color);
  drawStr(125, y, service.value, GxEPD_BLACK);
  drawStr(286, y, service.detail, GxEPD_BLACK);

  display.drawRoundRect(22, y + 18, 372, 12, 5, GxEPD_BLACK);
  const int16_t fillWidth = (368 * service.percent) / 100;
  if (fillWidth > 0) display.fillRoundRect(24, y + 20, fillWidth, 8, 4, service.color);
}

void pageAIUsage() {
  display.setFullWindow();
  display.firstPage();
  do {
    display.fillScreen(GxEPD_WHITE);

    drawPageChrome("AI USAGE", "03 / 04");
    drawGfxText(16, 67, &FreeSansBold18pt7b, "Your models", GxEPD_BLACK);
    drawStr(290, 51, "UPDATED / 09:40", PAPER_ACCENT);

    uint8_t visible = 0;
    for (const AIService &service : aiServices) {
      if (!service.enabled) continue;
      drawAIServiceRow(82 + visible * 47, service);
      visible++;
    }

    display.fillRect(16, 218, 384, 15, GxEPD_BLACK);
    drawStr(24, 219, "7D TOKENS 1.28M", GxEPD_WHITE);
    drawStr(226, 219, "REQUESTS 186", PAPER_WARM);
  } while (display.nextPage());
}

void pageFriday() {
  static constexpr uint8_t weekday = 2; // Tuesday, 0 = Sunday.
  static const char *weekdayNames[] = {"SUNDAY", "MONDAY", "TUESDAY", "WEDNESDAY", "THURSDAY", "FRIDAY", "SATURDAY"};
  const bool isFriday = weekday == 5;
  const uint8_t daysToFriday = (5 + 7 - weekday) % 7;

  display.setFullWindow();
  display.firstPage();
  do {
    display.fillScreen(GxEPD_WHITE);
    drawPageChrome("FRIDAY CHECK", "04 / 04");

    display.fillCircle(341, 131, 70, PAPER_WARM);
    display.fillCircle(341, 131, 46, GxEPD_WHITE);
    display.fillTriangle(288, 189, 341, 73, 396, 189, PAPER_ACCENT);
    display.fillTriangle(311, 189, 341, 122, 374, 189, GxEPD_BLACK);

    drawStr(18, 51, "IS IT FRIDAY?", PAPER_ACCENT);
    if (isFriday) {
      drawGfxText(16, 112, &FreeSansBold24pt7b, "YES.", PAPER_ACCENT);
      drawGfxText(16, 154, &FreeSansBold18pt7b, "IT'S FRIDAY.", GxEPD_BLACK);
      drawStr(18, 174, "LEAVE ON TIME.", GxEPD_BLACK);
    } else {
      drawGfxText(16, 112, &FreeSansBold24pt7b, "NOT YET.", GxEPD_BLACK);
      char countdown[24];
      snprintf(countdown, sizeof(countdown), "%u DAYS TO GO.", daysToFriday);
      drawGfxText(18, 154, &FreeSansBoldOblique12pt7b, countdown, PAPER_ACCENT);
      drawStr(18, 174, weekdayNames[weekday], GxEPD_BLACK);
    }

    display.fillRect(16, 218, 384, 15, PAPER_WARM);
    drawStr(24, 219, "JULY 21 / WEEK 30", GxEPD_BLACK);
    drawStr(320, 219, "09:42", GxEPD_BLACK);
  } while (display.nextPage());
}

void pageOracle() {
  display.setFullWindow();
  display.firstPage();
  do {
    display.fillScreen(GxEPD_WHITE);

    // 背景装饰：地球线框
    drawGlobe(100, 80, 70);

    drawStr(10, 60, "YOUR");
    drawStrBig(10, 76, "OMEN", 3);
    drawStr(10, 120, "TODAY IS");

    // 大号卦名
    // 从 EEPROM / 模拟数据读取
    drawStrBig(10, 136, "HEAVEN", 3);

    // 小字卦辞
    drawStr(10, 180, "The sky above. Go big.");

  } while (display.nextPage());
}

void pageAbout() {
  display.setFullWindow();
  display.firstPage();
  do {
    display.fillScreen(GxEPD_WHITE);
    drawGlobe(100, 60, 60);
    drawStr(10, 30, "POCKET PROPHET");
    drawStr(10, 50, "VERSION 1.0");
    drawStr(10, 80, "A LITTLE VOICE");
    drawStr(10, 94, "FROM THE FUTURE.");
    drawStr(10, 120, "PRESS THE BUTTON");
    drawStr(10, 134, "TO RECEIVE YOUR");
    drawStr(10, 148, "DAILY OMEN.");
    drawStrBig(10, 170, ">", 2);
  } while (display.nextPage());
}

uint8_t currentPage = 0;
void (*pages[])() = {pageMain, pageCalendar, pageAIUsage, pageFriday};
const char *pageNames[] = {"HOME", "CALENDAR", "AI_USAGE", "FRIDAY_CHECK"};
const uint8_t pageCount = sizeof(pages) / sizeof(pages[0]);

void showCurrentPage() {
  Serial.printf("Rendering page %u/%u: %s\r\n", currentPage + 1, pageCount, pageNames[currentPage]);
  pages[currentPage]();
  Serial.printf("Page settled: %s\r\n", pageNames[currentPage]);
}

void nextPage() {
  currentPage = (currentPage + 1) % pageCount;
  showCurrentPage();
}

void waitForButtonRelease() {
  const unsigned long start = millis();
  while (digitalRead(BTN_NEXT) == LOW && millis() - start < 8000) {
    delay(20);
  }
  delay(120);
}

bool rawButtonLast = HIGH;
bool stableButton = HIGH;
bool buttonArmed = true;
unsigned long buttonChangedAt = 0;
unsigned long lastPageAt = 0;

void setup() {
  Serial.begin(115200); delay(100);
  pinMode(BTN_NEXT, INPUT_PULLUP);
  display.init();
  display.setRotation(PAPER_SCREEN_ROTATION);
  randomSeed(esp_random() ^ micros());
  showCurrentPage();
}

void loop() {
  const bool rawButton = digitalRead(BTN_NEXT);
  const unsigned long now = millis();

  if (rawButton != rawButtonLast) {
    rawButtonLast = rawButton;
    buttonChangedAt = now;
  }

  if (now - buttonChangedAt >= 80 && rawButton != stableButton) {
    stableButton = rawButton;
    if (stableButton == HIGH) {
      buttonArmed = true;
    } else if (buttonArmed && now - lastPageAt > 1200) {
      buttonArmed = false;
      lastPageAt = now;
      nextPage();
      waitForButtonRelease();
      rawButtonLast = HIGH;
      stableButton = HIGH;
      buttonChangedAt = millis();
    }
  }

  delay(20);
}
