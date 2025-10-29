#include <Arduino.h>
#include "touch.h"
#include "joystick.h"
#include "buttons.h"
#include "matrix.h"
#include "buzzer.h"
#include "canvas.h"
#include "rainbow.h"
#include "espnow_sync.h"

enum Page
{
  PAGE_CANVAS,
  PAGE_RAINBOW,
};
static Page currentPage = PAGE_CANVAS;

void setup()
{
  Serial.begin(115200);
  Serial.println("== ESPCanvas Booting ==");

  Serial.println("== touch init ==");
  touch_init();
  touch_onTouch([](TouchType t)
                {
    matrix->clearScreen();
    matrix->setCursor(0, 0);
    switch (t)
    {
    case LEFT:
      matrix->println("B:<-");
      break;
    case RIGHT:
      matrix->println("B:->");
      break;
    case FINE_LEFT:
      matrix->println("F:<-");
      break;
    case FINE_RIGHT:
      matrix->println("F:->");
      break;
    default:
      break;
    } });
  Serial.println("== joystick init ==");
  joystick_init();
  joystick_onAction([](JoystickAction action)
                    {
    // matrix->clearScreen();
    // matrix->setCursor(0, 0);
    switch (action)
    {
    case JOY_DOWN:
      // matrix->println("DOWN");
      break;
    case JOY_LEFT:
      // matrix->println("LEFT");
      break;
    case JOY_UP:
      // matrix->println("UP");
      break;
    case JOY_RIGHT:
      // matrix->println("RIGHT");
      break;
    } });
  Serial.println("== buttons init ==");
  buttons_init();
  // Button handlers: switch between canvas and rainbow modes
  button_EventHandlers.addHandler([](AceButton *button, uint8_t eventType, uint8_t buttonState)
                                  {
  // respond on press events
  if (eventType != AceButton::kEventPressed) return;

    switch (button->getPin())
    {
    case BUTTON_VPIN_UP_LAST:
      currentPage = PAGE_CANVAS;
      canvas_init();
      break;
    case BUTTON_VPIN_UP_NEXT:
      currentPage = PAGE_RAINBOW;
      rainbow_init();
      break;
    default:
      break;
    } });
  Serial.println("== matrix init ==");
  matrix_init();
  Serial.println("== ESP-NOW init ==");
  espnow_sync_init();
  Serial.println("== canvas init =");
  canvas_init();
  Serial.println("== buzzer init ==");
  buzzer_init();
}

void loop()
{
  joystick_update();
  // update canvas or rainbow after joystick so it can read fresh deltas
  switch (currentPage)
  {
  case PAGE_CANVAS:
    canvas_update();
    break;
  case PAGE_RAINBOW:
    rainbow_update();
    break;
  }
  buttons_update();
  buzzer_update();
}
