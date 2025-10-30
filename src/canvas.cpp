#include "canvas.h"
#include <Arduino.h>
#include <math.h>
#include "matrix.h"
#include "joystick.h"
#include "touch.h"
#include "espnow_sync.h"
#include "GFX_Layer.hpp"
#define DRAW_BASE_SPEED_IDLE 0.0003f
#define DRAW_BASE_SPEED_TOUCH 0.0001f
#define DRAW_MAX_MULTIPLIER 4.0f
#define DRAW_ACCEL_RATE 0.0025f

#define PALETTE_HIDE_DELAY 1000

static float cursor_x = 0;
static float cursor_y = 0;

static CRGB cursorColor = CRGB::Lime;

static unsigned long paletteExpandStarted = 0;
static bool paletteExpanded = false;
static int paletteSelectedIndex = 0;
static const int PALETTE_COUNT = 8;
static CRGB paletteColors[PALETTE_COUNT] = {CRGB::White, CRGB::Red, CRGB::Green, CRGB::Blue, CRGB::Yellow, CRGB::Purple, CRGB::Aqua, CRGB::Orange};

GFX_Layer *canvas = nullptr;
// overlay layer (private to this translation unit) to draw cursor/palette
static GFX_Layer *overlay = nullptr;
static GFX_LayerCompositor *canvas_compositor = nullptr;

void canvas_init()
{
  // start cursor at center
  cursor_x = MATRIX_WIDTH / 2;
  cursor_y = MATRIX_HEIGHT / 2;

  canvas = new GFX_Layer(MATRIX_WIDTH, MATRIX_HEIGHT, [](int16_t x, int16_t y, uint8_t r, uint8_t g, uint8_t b) {});
  canvas_clear();

  overlay = new GFX_Layer(MATRIX_WIDTH, MATRIX_HEIGHT, [](int16_t x, int16_t y, uint8_t r, uint8_t g, uint8_t b) {});

  canvas_compositor = new GFX_LayerCompositor([](int16_t x, int16_t y, uint8_t r, uint8_t g, uint8_t b)
                                              { matrix->drawPixelRGB888(x, y, r, g, b); });

  touch_onTouch([](TouchType t)
                {
    // Any touch opens/refreshes the palette expansion timer
    paletteExpanded = true;
    paletteExpandStarted = millis();

    // When palette is open, LEFT/RIGHT (and FINE variants) cycle selection
    if (t == LEFT || t == FINE_LEFT)
    {
      paletteSelectedIndex--;
      if (paletteSelectedIndex < 0)
        paletteSelectedIndex = PALETTE_COUNT - 1;
    }
    else if (t == RIGHT || t == FINE_RIGHT)
    {
      paletteSelectedIndex++;
      if (paletteSelectedIndex >= PALETTE_COUNT)
        paletteSelectedIndex = 0;
    } });

  espnow_sync_onReceive([](const uint8_t *data, size_t data_len)
                        {
    if (data == nullptr || data_len == 0)
      return;

    uint8_t packetType = data[0];
    switch (packetType)
    {
    case PACKET_PIXEL_DRAW:
      if (data_len >= sizeof(PixelDrawPacket))
      {
        PixelDrawPacket packet;
        memcpy(&packet, data, sizeof(packet));
        if (canvas != nullptr)
        {
          canvas->drawPixel(packet.x, packet.y, packet.color);
        }
      }
      break;

    case PACKET_CLEAR:
      if (canvas != nullptr)
      {
        canvas->clear();
      }
      break;

    default:
      break;
    } });
}

// Speed multiplier increases while moving (acceleration). Starts at 1.0.
static float speedMultiplier = 1.0f;
static unsigned long prev = 0;
void canvas_update()
{
  unsigned long now = millis();
  if (now - prev < 20)
    return;
  prev = now;

  bool isTouching = touch_isTouching();
  if (joystick_action == JOY_NONE)
  {
    // no movement, reset speedMultiplier
    speedMultiplier = 1.0f;
  }
  else
  {
    float dx = (float)joystick_deltax;
    float dy = (float)joystick_deltay;

    // input magnitude - larger joystick deflection causes faster accel growth
    float inputMag = sqrtf(dx * dx + dy * dy);
    if (inputMag > 0.5f)
    {
      // normalization factor keeps accel incremental in a predictable range
      float incr = DRAW_ACCEL_RATE * (inputMag / 100.0f);
      speedMultiplier += incr;
      if (speedMultiplier > DRAW_MAX_MULTIPLIER)
        speedMultiplier = DRAW_MAX_MULTIPLIER;
    }

    float base = isTouching ? DRAW_BASE_SPEED_TOUCH : DRAW_BASE_SPEED_IDLE;
    cursor_x -= dx * base * speedMultiplier;
    cursor_y -= dy * base * speedMultiplier;

    // clamp to matrix bounds
    if (cursor_x < 0.0f)
      cursor_x = 0.0f;
    if (cursor_x > (float)(MATRIX_WIDTH - 1))
      cursor_x = (float)(MATRIX_WIDTH - 1);
    if (cursor_y < 0.0f)
      cursor_y = 0.0f;
    if (cursor_y > (float)(MATRIX_HEIGHT - 1))
      cursor_y = (float)(MATRIX_HEIGHT - 1);
  }

  // If touch pressed, draw pixel at cursor and broadcast
  if (isTouching)
  {
    // drawPixel has overloads for CRGB and uint16_t; pass integer coordinates explicitly
    canvas->drawPixel((int16_t)cursor_x, (int16_t)cursor_y, paletteColors[paletteSelectedIndex]);

    // espnow expects a 16-bit RGB565 color, convert CRGB -> RGB565 via matrix helper
    uint16_t col565 = matrix->color565(paletteColors[paletteSelectedIndex].r,
                                       paletteColors[paletteSelectedIndex].g,
                                       paletteColors[paletteSelectedIndex].b);
    espnow_sync_broadcast_pixel((int16_t)cursor_x, (int16_t)cursor_y, col565);
  }

  // Palette auto-hide when expanded
  if (paletteExpanded)
  {
    if (now - paletteExpandStarted > PALETTE_HIDE_DELAY)
    {
      paletteExpanded = false;
    }
  }
  overlay->clear();

  /* cursor */
  int cx = (int)cursor_x;
  int cy = (int)cursor_y;
  overlay->drawPixel(cx, cy + 1, cursorColor);
  overlay->drawPixel(cx, cy - 1, cursorColor);
  overlay->drawPixel(cx + 1, cy, cursorColor);
  overlay->drawPixel(cx - 1, cy, cursorColor);

  /* palette */
  int fx = 0;
  int fy = MATRIX_HEIGHT - 4; // 4 pixels tall frame at bottom

  // white 4x4 frame
  overlay->drawRect(fx, fy, 4, 4, cursorColor);

  // current color 2x2 inside frame
  CRGB cur = paletteColors[paletteSelectedIndex];
  uint16_t cur565 = overlay->color565(cur.r, cur.g, cur.b);
  for (int xx = 0; xx < 2; xx++)
    for (int yy = 0; yy < 2; yy++)
      overlay->drawPixel(fx + 1 + xx, fy + 1 + yy, cur565);

  // if expanded, draw the horizontal palette row to the right of the small swatch
  if (paletteExpanded)
  {
    int px = fx + 5; // start x for first color block
    for (int i = 0; i < PALETTE_COUNT; i++)
    {
      CRGB pc = paletteColors[i];
      uint16_t p565 = overlay->color565(pc.r, pc.g, pc.b);
      int bx = px + i * 3; // 2px block + 1px spacing
      int by = fy + 1;     // align vertically with 2x2 blocks
      for (int xx = 0; xx < 2; xx++)
        for (int yy = 0; yy < 2; yy++)
          overlay->drawPixel(bx + xx, by + yy, p565);
    }

    // draw 4x4 white selection rectangle around selected palette item
    int sel_bx = px + paletteSelectedIndex * 3;
    overlay->drawRect(sel_bx - 1, fy, 4, 4, cursorColor);
  }

  canvas_compositor->Blend(*canvas, *overlay);
}

void canvas_clear()
{
  if (canvas != nullptr)
  {
    canvas->clear();
  }
  matrix->clearScreen();
  // Ensure all peers also clear their canvases
  espnow_sync_broadcast_clear();
}
