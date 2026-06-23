#include "rainbow.h"
#include "matrix.h"
#include <Arduino.h>
#include <GFX_Layer.hpp>
#include "FastLED_Lite.h"
#define FRAME_MS 10

static unsigned long last_ms = 0;

// Use GFX layers for background (rainbow) and foreground (text)
static GFX_Layer *gfx_bg = nullptr;
static GFX_Layer *gfx_fg = nullptr;
static GFX_LayerCompositor *gfx_compositor = nullptr;

void rainbow_init()
{
  last_ms = millis();

  if (!gfx_bg)
    gfx_bg = new GFX_Layer(MATRIX_WIDTH, MATRIX_HEIGHT, [](int16_t x, int16_t y, uint8_t r, uint8_t g, uint8_t b) {});
  if (!gfx_fg)
    gfx_fg = new GFX_Layer(MATRIX_WIDTH, MATRIX_HEIGHT, [](int16_t x, int16_t y, uint8_t r, uint8_t g, uint8_t b) {});
  if (!gfx_compositor)
    gfx_compositor = new GFX_LayerCompositor([](int16_t x, int16_t y, uint8_t r, uint8_t g, uint8_t b)
                                             { matrix->drawPixelRGB888(x, y, r, g, b); });

  if (gfx_fg)
  {
    gfx_fg->clear();
    gfx_fg->setTransparency(true);
    gfx_fg->setTextWrap(false);
  }

  if (gfx_bg)
  {
    gfx_bg->clear();
  }
}

void rainbow_update()
{
  if (matrix == nullptr || gfx_bg == nullptr || gfx_fg == nullptr || gfx_compositor == nullptr)
    return;

  unsigned long now = millis();
  if (now - last_ms < FRAME_MS)
    return;
  last_ms = now;

  static uint8_t wheelval = 0;

  // Background: Rainbow
  for (int y = 0; y < MATRIX_HEIGHT; ++y)
  {
    for (int x = 0; x < MATRIX_WIDTH; ++x)
    {
      uint8_t hue = x * 3 + y * 2 + wheelval;
      CRGB c;
      c.setHue(hue);
      uint8_t r = c.r;
      uint8_t g = c.g;
      uint8_t b = c.b;
      gfx_bg->setPixel(x, y, r, g, b);
    }
  }

  static const char *text = "100 FPS";
  gfx_fg->setCursor(0, 0);
  gfx_fg->setTextSize(1);
  gfx_fg->setTextColor(CRGB::White);
  gfx_fg->print(text);
  gfx_bg->dim(192);

  gfx_compositor->BlendAdvanced(*gfx_bg, *gfx_fg,
                               GFX_LayerCompositor::BLEND_SCREEN, 200);

  wheelval += 1;
}
