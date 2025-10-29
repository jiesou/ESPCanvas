#include "touch.h"
#include <Arduino.h>
#include <TouchSlider.h>
#include <Ticker.h>

static gpio_num_t touchPins[] = {GPIO_NUM_33, GPIO_NUM_32};

static TouchSlider touchSlider(touchPins, 60, 2);
static Ticker _sliderTicker;
static TouchListener touch_listener = nullptr;

static void _touch_tick()
{
  if (!touch_listener)
    return;

  int8_t swipeChange = touchSlider.getSwipeStatus();
  if (swipeChange != 0)
  {
    for (int8_t i = 0; i < abs(swipeChange); ++i)
    {
      if (swipeChange > 0)
        touch_listener(RIGHT);
      else
        touch_listener(LEFT);
    }
  }

  int8_t swipeChangeFine = touchSlider.getSwipeStatusFine();
  if (swipeChangeFine != 0)
  {
    for (int8_t i = 0; i < abs(swipeChangeFine); ++i)
    {
      if (swipeChangeFine > 0)
        touch_listener(FINE_RIGHT);
      else
        touch_listener(FINE_LEFT);
    }
  }
}

void touch_init()
{
  touchSlider.disableTouchButtons();
  touchSlider.enableSwipeFine();
  touchSlider.enablePrintSliderTouched();
  touchSlider.enablePrintSwipeStatus();
  touchSlider.start();
  _sliderTicker.attach_ms(200, _touch_tick);
}

void touch_onTouch(TouchListener listener)
{
  touch_listener = listener;
}
