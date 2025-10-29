#pragma once
#include <stdint.h>

typedef enum {
  JOY_NONE = 0,
  JOY_LEFT,
  JOY_RIGHT,
  JOY_UP,
  JOY_DOWN
} JoystickAction;

typedef void (*JoystickListener)(JoystickAction action);

extern JoystickAction joystick_action;

void joystick_init();
void joystick_update();
void joystick_onAction(JoystickListener listener);
extern int joystick_deltax;
extern int joystick_deltay;
