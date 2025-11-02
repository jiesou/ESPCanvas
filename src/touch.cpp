#include "touch.h"
#include <Arduino.h>
#include <TouchSlider.h>
#include <Ticker.h>

static gpio_num_t touchPins[] = {GPIO_NUM_33, GPIO_NUM_32};

static TouchSlider touchSlider(touchPins, 90, 2);
static Ticker _sliderTicker;
static TouchListener onTouch_listener = nullptr;

// Double-click detection state
static bool _prevPressed[2] = {false, false};
static unsigned long _lastRising[2] = {0, 0};
// time window (ms) within which two presses are considered a double-click
static const unsigned long DOUBLE_CLICK_WINDOW_MS = 400;

void touch_init()
{
  touchSlider.disableTouchButtons();
  touchSlider.disableSwipeFine();
  touchSlider.enablePrintSliderTouched();
  touchSlider.enablePrintSwipeStatus();
  touchSlider.start();

  // Use a faster sampling interval for more reliable double-click detection
  _sliderTicker.attach_ms(100, []()
                          {
                            if (!onTouch_listener)
                              return;

                            // First handle swipe status as before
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

                            unsigned long now = millis();
                            // For each touch pad, check for rising edge and double-click
                            for (int idx = 0; idx < 2; ++idx)
                            {
                              bool pressed = touchSlider.isTouchSliderPressed(touchPins[idx]);

                              // rising edge
                              if (pressed && !_prevPressed[idx])
                              {
                                // check time since last rising for double-click
                                if (_lastRising[idx] != 0 && (now - _lastRising[idx]) <= DOUBLE_CLICK_WINDOW_MS)
                                {
                                  // double click detected for this pad
                                  if (idx == 0)
                                    onTouch_listener(DOUBLE_LEFT);
                                  else
                                    onTouch_listener(DOUBLE_RIGHT);

                                  // reset last rising so further quick taps don't retrigger triple counts
                                  _lastRising[idx] = 0;
                                }
                                else
                                {
                                  // record this rising for possibility of a subsequent double-click
                                  _lastRising[idx] = now;
                                }
                              }

                              // falling edge or stable state - we only need to update prev
                              _prevPressed[idx] = pressed;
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
