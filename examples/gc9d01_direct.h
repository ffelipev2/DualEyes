#pragma once

#include <Arduino.h>
#include <SPI.h>
#include <pgmspace.h>

static const uint8_t DIRECT_LCD_MOSI = 4;
static const uint8_t DIRECT_LCD_SCLK = 7;
static const uint8_t DIRECT_TFT_A_CS = 6;
static const uint8_t DIRECT_TFT_B_CS = 2;
static const uint8_t DIRECT_LCD_DC = 9;
static const uint8_t DIRECT_TFT_A_RST = 8;
static const uint8_t DIRECT_TFT_B_RST = 5;
static const uint8_t DIRECT_BL1 = 1;
static const uint8_t DIRECT_BL2 = 3;

static const uint8_t DIRECT_ROT_A = 1;
static const uint8_t DIRECT_ROT_B = 3;
static const uint16_t DIRECT_LCD_WIDTH = 160;
static const uint16_t DIRECT_LCD_HEIGHT = 160;
static const uint16_t DIRECT_IMAGE_CHUNK_PIXELS = 512;

static SPISettings directLcdSpi(27000000, MSBFIRST, SPI_MODE0);

static const uint8_t directFont5x7[][5] PROGMEM = {
  {0x00,0x00,0x00,0x00,0x00},{0x00,0x00,0x5F,0x00,0x00},{0x00,0x07,0x00,0x07,0x00},{0x14,0x7F,0x14,0x7F,0x14},
  {0x24,0x2A,0x7F,0x2A,0x12},{0x23,0x13,0x08,0x64,0x62},{0x36,0x49,0x55,0x22,0x50},{0x00,0x05,0x03,0x00,0x00},
  {0x00,0x1C,0x22,0x41,0x00},{0x00,0x41,0x22,0x1C,0x00},{0x14,0x08,0x3E,0x08,0x14},{0x08,0x08,0x3E,0x08,0x08},
  {0x00,0x50,0x30,0x00,0x00},{0x08,0x08,0x08,0x08,0x08},{0x00,0x60,0x60,0x00,0x00},{0x20,0x10,0x08,0x04,0x02},
  {0x3E,0x51,0x49,0x45,0x3E},{0x00,0x42,0x7F,0x40,0x00},{0x42,0x61,0x51,0x49,0x46},{0x21,0x41,0x45,0x4B,0x31},
  {0x18,0x14,0x12,0x7F,0x10},{0x27,0x45,0x45,0x45,0x39},{0x3C,0x4A,0x49,0x49,0x30},{0x01,0x71,0x09,0x05,0x03},
  {0x36,0x49,0x49,0x49,0x36},{0x06,0x49,0x49,0x29,0x1E},{0x00,0x36,0x36,0x00,0x00},{0x00,0x56,0x36,0x00,0x00},
  {0x08,0x14,0x22,0x41,0x00},{0x14,0x14,0x14,0x14,0x14},{0x00,0x41,0x22,0x14,0x08},{0x02,0x01,0x51,0x09,0x06},
  {0x32,0x49,0x79,0x41,0x3E},{0x7E,0x11,0x11,0x11,0x7E},{0x7F,0x49,0x49,0x49,0x36},{0x3E,0x41,0x41,0x41,0x22},
  {0x7F,0x41,0x41,0x22,0x1C},{0x7F,0x49,0x49,0x49,0x41},{0x7F,0x09,0x09,0x09,0x01},{0x3E,0x41,0x49,0x49,0x7A},
  {0x7F,0x08,0x08,0x08,0x7F},{0x00,0x41,0x7F,0x41,0x00},{0x20,0x40,0x41,0x3F,0x01},{0x7F,0x08,0x14,0x22,0x41},
  {0x7F,0x40,0x40,0x40,0x40},{0x7F,0x02,0x0C,0x02,0x7F},{0x7F,0x04,0x08,0x10,0x7F},{0x3E,0x41,0x41,0x41,0x3E},
  {0x7F,0x09,0x09,0x09,0x06},{0x3E,0x41,0x51,0x21,0x5E},{0x7F,0x09,0x19,0x29,0x46},{0x46,0x49,0x49,0x49,0x31},
  {0x01,0x01,0x7F,0x01,0x01},{0x3F,0x40,0x40,0x40,0x3F},{0x1F,0x20,0x40,0x20,0x1F},{0x3F,0x40,0x38,0x40,0x3F},
  {0x63,0x14,0x08,0x14,0x63},{0x07,0x08,0x70,0x08,0x07},{0x61,0x51,0x49,0x45,0x43},{0x00,0x7F,0x41,0x41,0x00},
  {0x02,0x04,0x08,0x10,0x20},{0x00,0x41,0x41,0x7F,0x00},{0x04,0x02,0x01,0x02,0x04},{0x40,0x40,0x40,0x40,0x40},
  {0x00,0x01,0x02,0x04,0x00},{0x20,0x54,0x54,0x54,0x78},{0x7F,0x48,0x44,0x44,0x38},{0x38,0x44,0x44,0x44,0x20},
  {0x38,0x44,0x44,0x48,0x7F},{0x38,0x54,0x54,0x54,0x18},{0x08,0x7E,0x09,0x01,0x02},{0x0C,0x52,0x52,0x52,0x3E},
  {0x7F,0x08,0x04,0x04,0x78},{0x00,0x44,0x7D,0x40,0x00},{0x20,0x40,0x44,0x3D,0x00},{0x7F,0x10,0x28,0x44,0x00},
  {0x00,0x41,0x7F,0x40,0x00},{0x7C,0x04,0x18,0x04,0x78},{0x7C,0x08,0x04,0x04,0x78},{0x38,0x44,0x44,0x44,0x38},
  {0x7C,0x14,0x14,0x14,0x08},{0x08,0x14,0x14,0x18,0x7C},{0x7C,0x08,0x04,0x04,0x08},{0x48,0x54,0x54,0x54,0x20},
  {0x04,0x3F,0x44,0x40,0x20},{0x3C,0x40,0x40,0x20,0x7C},{0x1C,0x20,0x40,0x20,0x1C},{0x3C,0x40,0x30,0x40,0x3C},
  {0x44,0x28,0x10,0x28,0x44},{0x0C,0x50,0x50,0x50,0x3C},{0x44,0x64,0x54,0x4C,0x44},{0x00,0x08,0x36,0x41,0x00},
  {0x00,0x00,0x7F,0x00,0x00},{0x00,0x41,0x36,0x08,0x00},{0x10,0x08,0x08,0x10,0x08},{0x00,0x00,0x00,0x00,0x00}
};

static uint16_t directColor565(uint8_t r, uint8_t g, uint8_t b)
{
  return ((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3);
}

static void directDeselectDisplays()
{
  digitalWrite(DIRECT_TFT_A_CS, HIGH);
  digitalWrite(DIRECT_TFT_B_CS, HIGH);
}

static void directSelectDisplay(uint8_t cs)
{
  directDeselectDisplays();
  digitalWrite(cs, LOW);
}

static void directSelectBothDisplays()
{
  digitalWrite(DIRECT_TFT_A_CS, LOW);
  digitalWrite(DIRECT_TFT_B_CS, LOW);
}

static void directWriteCommand(uint8_t cmd)
{
  digitalWrite(DIRECT_LCD_DC, LOW);
  SPI.transfer(cmd);
  digitalWrite(DIRECT_LCD_DC, HIGH);
}

static void directWriteData(uint8_t data)
{
  digitalWrite(DIRECT_LCD_DC, HIGH);
  SPI.transfer(data);
}

static void directWriteData16(uint16_t data)
{
  directWriteData(data >> 8);
  directWriteData(data & 0xFF);
}

static void directResetDisplays()
{
  digitalWrite(DIRECT_TFT_A_RST, HIGH);
  digitalWrite(DIRECT_TFT_B_RST, HIGH);
  delay(10);
  digitalWrite(DIRECT_TFT_A_RST, LOW);
  digitalWrite(DIRECT_TFT_B_RST, LOW);
  delay(20);
  digitalWrite(DIRECT_TFT_A_RST, HIGH);
  digitalWrite(DIRECT_TFT_B_RST, HIGH);
  delay(150);
}

static void directGc9d01Init()
{
  directWriteCommand(0xFE);
  directWriteCommand(0xEF);

  for (uint8_t cmd = 0x80; cmd <= 0x8F; cmd++) {
    directWriteCommand(cmd);
    directWriteData(0xFF);
  }

  directWriteCommand(0x3A);
  directWriteData(0x05);
  directWriteCommand(0xEC);
  directWriteData(0x01);

  directWriteCommand(0x74);
  directWriteData(0x02);
  directWriteData(0x0E);
  directWriteData(0x00);
  directWriteData(0x00);
  directWriteData(0x00);
  directWriteData(0x00);
  directWriteData(0x00);

  directWriteCommand(0x98);
  directWriteData(0x3E);
  directWriteCommand(0x99);
  directWriteData(0x3E);

  directWriteCommand(0xB5);
  directWriteData(0x0D);
  directWriteData(0x0D);

  directWriteCommand(0x60);
  directWriteData(0x38);
  directWriteData(0x0F);
  directWriteData(0x79);
  directWriteData(0x67);
  directWriteCommand(0x61);
  directWriteData(0x38);
  directWriteData(0x11);
  directWriteData(0x79);
  directWriteData(0x67);

  directWriteCommand(0x64);
  directWriteData(0x38);
  directWriteData(0x17);
  directWriteData(0x71);
  directWriteData(0x5F);
  directWriteData(0x79);
  directWriteData(0x67);
  directWriteCommand(0x65);
  directWriteData(0x38);
  directWriteData(0x13);
  directWriteData(0x71);
  directWriteData(0x5B);
  directWriteData(0x79);
  directWriteData(0x67);

  directWriteCommand(0x6A);
  directWriteData(0x00);
  directWriteData(0x00);
  directWriteCommand(0x6C);
  directWriteData(0x22);
  directWriteData(0x02);
  directWriteData(0x22);
  directWriteData(0x02);
  directWriteData(0x22);
  directWriteData(0x22);
  directWriteData(0x50);

  directWriteCommand(0x6E);
  directWriteData(0x03);
  directWriteData(0x03);
  directWriteData(0x01);
  directWriteData(0x01);
  directWriteData(0x00);
  directWriteData(0x00);
  directWriteData(0x0F);
  directWriteData(0x0F);
  directWriteData(0x0D);
  directWriteData(0x0D);
  directWriteData(0x0B);
  directWriteData(0x0B);
  directWriteData(0x09);
  directWriteData(0x09);
  directWriteData(0x00);
  directWriteData(0x00);
  directWriteData(0x00);
  directWriteData(0x00);
  directWriteData(0x0A);
  directWriteData(0x0A);
  directWriteData(0x0C);
  directWriteData(0x0C);
  directWriteData(0x0E);
  directWriteData(0x0E);
  directWriteData(0x10);
  directWriteData(0x10);
  directWriteData(0x00);
  directWriteData(0x00);
  directWriteData(0x02);
  directWriteData(0x02);
  directWriteData(0x04);
  directWriteData(0x04);

  directWriteCommand(0xBF);
  directWriteData(0x01);
  directWriteCommand(0xF9);
  directWriteData(0x40);
  directWriteCommand(0x9B);
  directWriteData(0x3B);
  directWriteCommand(0x93);
  directWriteData(0x33);
  directWriteData(0x7F);
  directWriteData(0x00);
  directWriteCommand(0x7E);
  directWriteData(0x30);

  directWriteCommand(0x70);
  directWriteData(0x0D);
  directWriteData(0x02);
  directWriteData(0x08);
  directWriteData(0x0D);
  directWriteData(0x02);
  directWriteData(0x08);
  directWriteCommand(0x71);
  directWriteData(0x0D);
  directWriteData(0x02);
  directWriteData(0x08);
  directWriteCommand(0x91);
  directWriteData(0x0E);
  directWriteData(0x09);

  directWriteCommand(0xC3);
  directWriteData(0x19);
  directWriteCommand(0xC4);
  directWriteData(0x19);
  directWriteCommand(0xC9);
  directWriteData(0x3C);

  directWriteCommand(0xF0);
  directWriteData(0x53);
  directWriteData(0x15);
  directWriteData(0x0A);
  directWriteData(0x04);
  directWriteData(0x00);
  directWriteData(0x3E);
  directWriteCommand(0xF2);
  directWriteData(0x53);
  directWriteData(0x15);
  directWriteData(0x0A);
  directWriteData(0x04);
  directWriteData(0x00);
  directWriteData(0x3A);
  directWriteCommand(0xF1);
  directWriteData(0x56);
  directWriteData(0xA8);
  directWriteData(0x7F);
  directWriteData(0x33);
  directWriteData(0x34);
  directWriteData(0x5F);
  directWriteCommand(0xF3);
  directWriteData(0x52);
  directWriteData(0xA4);
  directWriteData(0x7F);
  directWriteData(0x33);
  directWriteData(0x34);
  directWriteData(0xDF);

  directWriteCommand(0x36);
  directWriteData(0x00);
  directWriteCommand(0x11);
  delay(200);
  directWriteCommand(0x29);
}

static void directSetRotation(uint8_t rotation)
{
  directWriteCommand(0x36);

  switch (rotation & 3) {
    case 1:
      directWriteData(0xF0);
      break;
    case 2:
      directWriteData(0x50);
      break;
    case 3:
      directWriteData(0x30);
      break;
    case 0:
    default:
      directWriteData(0x00);
      break;
  }
}

static void directSetEyeRotations()
{
  directSelectDisplay(DIRECT_TFT_A_CS);
  directSetRotation(DIRECT_ROT_A);
  directSelectDisplay(DIRECT_TFT_B_CS);
  directSetRotation(DIRECT_ROT_B);
  directDeselectDisplays();
}

static void directSetAddrWindow(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1)
{
  directWriteCommand(0x2A);
  directWriteData16(x0);
  directWriteData16(x1);
  directWriteCommand(0x2B);
  directWriteData16(y0);
  directWriteData16(y1);
  directWriteCommand(0x2C);
}

static void directPushPixels(const uint16_t *pixels, uint32_t count)
{
  digitalWrite(DIRECT_LCD_DC, HIGH);
  SPI.writePixels(pixels, count * 2);
}

static void directFillRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color)
{
  if ((x >= DIRECT_LCD_WIDTH) || (y >= DIRECT_LCD_HEIGHT) || (w <= 0) || (h <= 0)) return;
  if (x < 0) {
    w += x;
    x = 0;
  }
  if (y < 0) {
    h += y;
    y = 0;
  }
  if ((x + w) > DIRECT_LCD_WIDTH) w = DIRECT_LCD_WIDTH - x;
  if ((y + h) > DIRECT_LCD_HEIGHT) h = DIRECT_LCD_HEIGHT - y;
  if ((w <= 0) || (h <= 0)) return;

  directSetAddrWindow(x, y, x + w - 1, y + h - 1);
  uint8_t pattern[2] = { (uint8_t)(color >> 8), (uint8_t)(color & 0xFF) };
  digitalWrite(DIRECT_LCD_DC, HIGH);
  SPI.writePattern(pattern, 2, (uint32_t)w * h);
}

static void directFillScreenSelected(uint16_t color)
{
  directFillRect(0, 0, DIRECT_LCD_WIDTH, DIRECT_LCD_HEIGHT, color);
}

static void directFillScreen(uint8_t cs, uint8_t rotation, uint16_t color)
{
  directSelectDisplay(cs);
  directSetRotation(rotation);
  directFillScreenSelected(color);
  directDeselectDisplays();
}

static void directDrawPixel(int16_t x, int16_t y, uint16_t color)
{
  directFillRect(x, y, 1, 1, color);
}

static void directDrawFastHLine(int16_t x, int16_t y, int16_t w, uint16_t color)
{
  directFillRect(x, y, w, 1, color);
}

static void directDrawFastVLine(int16_t x, int16_t y, int16_t h, uint16_t color)
{
  directFillRect(x, y, 1, h, color);
}

static void directDrawLine(int16_t x0, int16_t y0, int16_t x1, int16_t y1, uint16_t color)
{
  int16_t dx = abs(x1 - x0);
  int16_t sx = x0 < x1 ? 1 : -1;
  int16_t dy = -abs(y1 - y0);
  int16_t sy = y0 < y1 ? 1 : -1;
  int16_t err = dx + dy;

  while (true) {
    directDrawPixel(x0, y0, color);
    if ((x0 == x1) && (y0 == y1)) break;
    int16_t e2 = 2 * err;
    if (e2 >= dy) {
      err += dy;
      x0 += sx;
    }
    if (e2 <= dx) {
      err += dx;
      y0 += sy;
    }
  }
}

static void directDrawRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color)
{
  directDrawFastHLine(x, y, w, color);
  directDrawFastHLine(x, y + h - 1, w, color);
  directDrawFastVLine(x, y, h, color);
  directDrawFastVLine(x + w - 1, y, h, color);
}

static void directFillCircle(int16_t x0, int16_t y0, int16_t r, uint16_t color)
{
  for (int16_t y = -r; y <= r; y++) {
    int16_t x = sqrt((float)r * r - (float)y * y);
    directDrawFastHLine(x0 - x, y0 + y, 2 * x + 1, color);
  }
}

static void directFillTriangle(int16_t x0, int16_t y0, int16_t x1, int16_t y1,
                               int16_t x2, int16_t y2, uint16_t color)
{
  int16_t minX = min(x0, min(x1, x2));
  int16_t maxX = max(x0, max(x1, x2));
  int16_t minY = min(y0, min(y1, y2));
  int16_t maxY = max(y0, max(y1, y2));
  int32_t area = (int32_t)(x1 - x0) * (y2 - y0) - (int32_t)(y1 - y0) * (x2 - x0);
  if (area == 0) return;

  for (int16_t y = minY; y <= maxY; y++) {
    for (int16_t x = minX; x <= maxX; x++) {
      int32_t w0 = (int32_t)(x1 - x0) * (y - y0) - (int32_t)(y1 - y0) * (x - x0);
      int32_t w1 = (int32_t)(x2 - x1) * (y - y1) - (int32_t)(y2 - y1) * (x - x1);
      int32_t w2 = (int32_t)(x0 - x2) * (y - y2) - (int32_t)(y0 - y2) * (x - x2);
      if ((w0 >= 0 && w1 >= 0 && w2 >= 0) || (w0 <= 0 && w1 <= 0 && w2 <= 0)) {
        directDrawPixel(x, y, color);
      }
    }
  }
}

static void directDrawChar(int16_t x, int16_t y, char c, uint16_t color, uint16_t bg, uint8_t size)
{
  if ((c < 32) || (c > 127)) c = '?';
  if (size == 0) size = 1;

  for (uint8_t i = 0; i < 5; i++) {
    uint8_t line = pgm_read_byte(&directFont5x7[c - 32][i]);
    for (uint8_t j = 0; j < 8; j++) {
      uint16_t pixelColor = (line & 0x01) ? color : bg;
      if ((line & 0x01) || (bg != color)) {
        directFillRect(x + i * size, y + j * size, size, size, pixelColor);
      }
      line >>= 1;
    }
  }

  if (bg != color) directFillRect(x + 5 * size, y, size, 8 * size, bg);
}

static void directDrawString(const char *text, int16_t x, int16_t y, uint16_t color, uint16_t bg, uint8_t size)
{
  int16_t cursorX = x;
  while (*text) {
    if (*text == '\n') {
      cursorX = x;
      y += 8 * size;
    } else {
      directDrawChar(cursorX, y, *text, color, bg, size);
      cursorX += 6 * size;
    }
    text++;
  }
}

static void directPushImageSelected(const uint16_t *frame, uint16_t width, uint16_t height)
{
  static uint16_t imageChunk[DIRECT_IMAGE_CHUNK_PIXELS];
  directSetAddrWindow(0, 0, width - 1, height - 1);

  uint32_t total = (uint32_t)width * height;
  for (uint32_t offset = 0; offset < total; offset += DIRECT_IMAGE_CHUNK_PIXELS) {
    uint16_t count = min((uint32_t)DIRECT_IMAGE_CHUNK_PIXELS, total - offset);
    for (uint16_t i = 0; i < count; i++) {
      imageChunk[i] = pgm_read_word(&frame[offset + i]);
    }
    directPushPixels(imageChunk, count);
    yield();
  }
}

static void directPushImage(uint8_t cs, uint8_t rotation, const uint16_t *frame, uint16_t width, uint16_t height)
{
  directSelectDisplay(cs);
  directSetRotation(rotation);
  directPushImageSelected(frame, width, height);
  directDeselectDisplays();
}

static void directPushImageBoth(const uint16_t *frame, uint16_t width, uint16_t height)
{
  directSelectBothDisplays();
  directPushImageSelected(frame, width, height);
  directDeselectDisplays();
}

static void directBeginDisplays()
{
  pinMode(DIRECT_TFT_A_CS, OUTPUT);
  pinMode(DIRECT_TFT_B_CS, OUTPUT);
  pinMode(DIRECT_LCD_DC, OUTPUT);
  pinMode(DIRECT_TFT_A_RST, OUTPUT);
  pinMode(DIRECT_TFT_B_RST, OUTPUT);
  pinMode(DIRECT_BL1, OUTPUT);
  pinMode(DIRECT_BL2, OUTPUT);

  directDeselectDisplays();
  digitalWrite(DIRECT_LCD_DC, HIGH);
  digitalWrite(DIRECT_BL1, HIGH);
  digitalWrite(DIRECT_BL2, HIGH);

  SPI.begin(DIRECT_LCD_SCLK, -1, DIRECT_LCD_MOSI, -1);
  SPI.beginTransaction(directLcdSpi);

  directResetDisplays();
  directSelectBothDisplays();
  directGc9d01Init();
  directDeselectDisplays();
  directSetEyeRotations();
}
