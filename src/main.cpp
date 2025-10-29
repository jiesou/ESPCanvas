#include <Arduino.h>
#include "matrix.h"
#include "touch.h"

#define PIN_LED 2

void setup()
{
  Serial.begin(115200);
  Serial.println("== ESPCanvas Booting ==");
  pinMode(PIN_LED, OUTPUT);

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

  Serial.println("== matrix init ==");
  matrix_init();
}

void loop()
{
  digitalWrite(PIN_LED, millis() / 500 % 2);
  delay(100);
}
