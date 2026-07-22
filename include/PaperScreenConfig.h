#pragma once

// Waveshare 3.7inch e-Paper HAT+ (G), four-color panel.
// Reassigned for ESP32-S3 N16R8 boards that do not expose GPIO25/26/27.
#ifndef PIN_CLK
#define PIN_CLK 8
#endif

#ifndef PIN_MOSI
#define PIN_MOSI 9
#endif

#ifndef PIN_CS
#define PIN_CS 7
#endif

#ifndef PIN_DC
#define PIN_DC 6
#endif

#ifndef PIN_RST
#define PIN_RST 5
#endif

#ifndef PIN_BUSY
#define PIN_BUSY 4
#endif

#ifndef PIN_PWR
#define PIN_PWR 10
#endif

#ifndef BTN_NEXT
#define BTN_NEXT 0
#endif

#ifndef PAPER_SCREEN_ROTATION
#define PAPER_SCREEN_ROTATION 1
#endif

#ifndef GxEPD_BLACK
#define GxEPD_BLACK 0x0000
#define GxEPD_WHITE 0xFFFF
#define GxEPD_RED 0xF800
#define GxEPD_YELLOW 0xFFE0
#endif

#ifndef PAPER_SCREEN_LOGICAL_WIDTH
#define PAPER_SCREEN_LOGICAL_WIDTH 416
#endif

#ifndef PAPER_SCREEN_LOGICAL_HEIGHT
#define PAPER_SCREEN_LOGICAL_HEIGHT 240
#endif
