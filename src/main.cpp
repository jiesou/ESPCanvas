#include <Arduino.h>
#include "touch.h"
#include "joystick.h"
#include "buttons.h"
#include "matrix.h"
#include "buzzer.h"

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
    matrix->clearScreen();
    matrix->setCursor(1, 0);
    switch (action)
    {
    case JOY_DOWN:
      matrix->println("DOWN");
      break;
    case JOY_LEFT:
      matrix->println("LEFT");
      break;
    case JOY_UP:
      matrix->println("UP");
      break;
    case JOY_RIGHT:
      matrix->println("RIGHT");
      break;
    } });
  Serial.println("== buttons init ==");
  buttons_init();
  Serial.println("== matrix init ==");
  matrix_init();
  Serial.println("== buzzer init ==");
  buzzer_init();
}

void loop()
{
  joystick_update();
  buttons_update();
  buzzer_update();
}
