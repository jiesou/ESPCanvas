#include "canvas.h"
#include <Arduino.h>
#include "matrix.h"
#include "joystick.h"
#include "touch.h"
#include "espnow_sync.h"

static float cursor_x = 0;
static float cursor_y = 0;

static uint16_t drawColor = matrix->color565(255, 255, 255);
static uint16_t cursorColor = matrix->color565(0, 255, 0);

GFX_Layer *canvas = nullptr;

void canvas_init()
{
  // start cursor at center
  cursor_x = MATRIX_WIDTH / 2;
  cursor_y = MATRIX_HEIGHT / 2;
  
  canvas = new GFX_Layer(MATRIX_WIDTH, MATRIX_HEIGHT, [](int16_t x, int16_t y, uint8_t r, uint8_t g, uint8_t b)
  { matrix->drawPixelRGB888(x, y, r, g, b); });

  canvas_clear();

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
        matrix->clearScreen();
      }
      break;

    default:
      break;
    }
  });
}

static unsigned long prev = 0;
void canvas_update()
{
  unsigned long now = millis();
  if (now - prev < 20)
    return;
  prev = now;

  bool isTouching = touch_isTouching();
  if (joystick_action != JOY_NONE)
  {
    // apply as floating-point movement (scale to suitable speed)
    float speed_scale = isTouching ? 0.00008f : 0.0005f;
    cursor_x -= (float)joystick_deltax * speed_scale;
    cursor_y -= (float)joystick_deltay * speed_scale;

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

  // If touch pressed, set pixel in buffer at cursor and broadcast
  if (isTouching)
  {
    canvas->drawPixel(cursor_x, cursor_y, drawColor);
    espnow_sync_broadcast_pixel((int16_t)cursor_x, (int16_t)cursor_y, drawColor);
  }
  canvas->display();

  // draw cursor on top
  matrix->drawPixel(cursor_x, cursor_y + 1, cursorColor);
  matrix->drawPixel(cursor_x, cursor_y - 1, cursorColor);
  matrix->drawPixel(cursor_x + 1, cursor_y, cursorColor);
  matrix->drawPixel(cursor_x - 1, cursor_y, cursorColor);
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
