#include "touch.h"
#include <Arduino.h>
#include <TouchSlider.h>
#include <Ticker.h>

static gpio_num_t touchPins[] = {GPIO_NUM_33, GPIO_NUM_32};

static TouchSlider touchSlider(touchPins, 90, 2);
static Ticker _sliderTicker;
static TouchListener onTouch_listener = nullptr;

void touch_init()
{
  touchSlider.disableTouchButtons();
  touchSlider.disableSwipeFine();
  touchSlider.enablePrintSliderTouched();
  touchSlider.enablePrintSwipeStatus();
  touchSlider.start();
  _sliderTicker.attach_ms(200, []()
                          {
                            if (!onTouch_listener)
                              return;

                            int8_t swipeChange = touchSlider.getSwipeStatus();
                            if (swipeChange != 0)
                            {
                              for (int8_t i = 0; i < abs(swipeChange); ++i)
                              {
                                if (swipeChange > 0)
                                  onTouch_listener(RIGHT);
                                else
                                  onTouch_listener(LEFT);
                              }
                            }

                            // int8_t swipeChangeFine = touchSlider.getSwipeStatusFine();
                            // if (swipeChangeFine != 0)
                            // {
                            //   for (int8_t i = 0; i < abs(swipeChangeFine); ++i)
                            //   {
                            //     if (swipeChangeFine > 0)
                            //       onTouch_listener(FINE_RIGHT);
                            //     else
                            //       onTouch_listener(FINE_LEFT);
                            //   }
                            // }
                          });
}

void touch_onTouch(TouchListener listener)
{
  onTouch_listener = listener;
}

bool touch_isTouching()
{
  return touchSlider.isTouchSliderPressed(touchPins[0]) || touchSlider.isTouchSliderPressed(touchPins[1]);
}
