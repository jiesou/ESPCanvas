#pragma once

// Touch event types for swipe and fine swipe
typedef enum {
  LEFT,
  RIGHT,
  FINE_LEFT,
  FINE_RIGHT,
  DOUBLE_LEFT,
  DOUBLE_RIGHT
} TouchType;

typedef void (*TouchListener)(TouchType t);

void touch_init();
void touch_onTouch(TouchListener listener);
bool touch_isTouching();
