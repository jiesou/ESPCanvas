#include "rainbow.h"
#include "matrix.h"
#include <Arduino.h>
#define FRAME_MS 10

// Dynamic fullscreen flowing rainbow effect.
// Does not call matrix->clearScreen(); it updates pixels in place each frame.

static uint8_t phase = 0;
static unsigned long last_ms = 0;

// Simple HSV (0-255) -> RGB (0-255) conversion using floats for clarity.
static void hsv_to_rgb(uint8_t h, uint8_t s, uint8_t v, uint8_t &r, uint8_t &g, uint8_t &b)
{
  float hf = (float)h * 360.0f / 255.0f; // 0..360
  float sf = (float)s / 255.0f;
  float vf = (float)v / 255.0f;

  int i = (int)floor(hf / 60.0f) % 6;
  float f = (hf / 60.0f) - floor(hf / 60.0f);
  float p = vf * (1.0f - sf);
  float q = vf * (1.0f - f * sf);
  float t = vf * (1.0f - (1.0f - f) * sf);

  float rf, gf, bf;
  switch (i)
  {
  case 0:
    rf = vf;
    gf = t;
    bf = p;
    break;
  case 1:
    rf = q;
    gf = vf;
    bf = p;
    break;
  case 2:
    rf = p;
    gf = vf;
    bf = t;
    break;
  case 3:
    rf = p;
    gf = q;
    bf = vf;
    break;
  case 4:
    rf = t;
    gf = p;
    bf = vf;
    break;
  default:
    rf = vf;
    gf = p;
    bf = q;
    break;
  }

  r = (uint8_t)(constrain(rf * 255.0f, 0.0f, 255.0f));
  g = (uint8_t)(constrain(gf * 255.0f, 0.0f, 255.0f));
  b = (uint8_t)(constrain(bf * 255.0f, 0.0f, 255.0f));
}

void rainbow_init()
{
  phase = 0;
  last_ms = millis();
}

void rainbow_update()
{
  if (matrix == nullptr)
    return;

  unsigned long now = millis();
  if (now - last_ms < FRAME_MS)
    return;
  last_ms = now;

  // advance phase
  phase++;

  // Draw full screen: hue varies with x/y plus phase for motion.
  for (int y = 0; y < MATRIX_HEIGHT; ++y)
  {
    for (int x = 0; x < MATRIX_WIDTH; ++x)
    {
      // Compose hue from x and y to get diagonal/flowing bands.
      // scale factors chosen for pleasing gradient across 64x32.
      uint8_t hue = (uint8_t)((x * 3 + y * 2 + phase) & 0xFF);
      uint8_t r, g, b;
      hsv_to_rgb(hue, 255, 255, r, g, b);
      matrix->drawPixelRGB888(x, y, r, g, b);
    }
  }
}
