#include <Arduino.h>
#include "joystick.h"

#define JOYSTICK_DEBOUNCE_DELAY 50
#define JOYSTICK_DEADZONE 400
#define JOYSTICK_MID_X 2028 // analogRead 0-4095
#define JOYSTICK_MID_Y 1911

#define VX_PIN 36
#define VY_PIN 39

int joystick_deltax = 0;
int joystick_deltay = 0;

enum JoystickState { STATE_IDLE, STATE_DEBOUNCING, STATE_TRIGGERED };
JoystickAction joystick_action = JOY_NONE;
JoystickState state = STATE_IDLE;

static JoystickListener action_cb = NULL;

JoystickAction getPhysicalActionPosition(void)
{
  joystick_deltax = analogRead(VX_PIN) - JOYSTICK_MID_X;
  joystick_deltay = analogRead(VY_PIN) - JOYSTICK_MID_Y;

  if (joystick_deltax > JOYSTICK_DEADZONE)
  {
    joystick_deltax -= JOYSTICK_DEADZONE;
    return JOY_LEFT;
  }
  else if (joystick_deltax < -JOYSTICK_DEADZONE)
  {
    joystick_deltax += JOYSTICK_DEADZONE;
    return JOY_RIGHT;
  }
  else if (joystick_deltay > JOYSTICK_DEADZONE)
  {
    joystick_deltay -= JOYSTICK_DEADZONE;
    return JOY_UP;
  }
  else if (joystick_deltay < -JOYSTICK_DEADZONE)
  {
    joystick_deltay += JOYSTICK_DEADZONE;
    return JOY_DOWN;
  }
  else
  {
    joystick_deltax = 0;
    joystick_deltay = 0;
    return JOY_NONE;
  }
}

void joystick_init()
{
  pinMode(VX_PIN, INPUT);
  pinMode(VY_PIN, INPUT);
}

void joystick_onAction(JoystickListener listener)
{
  action_cb = listener;
}

static JoystickAction last_action = JOY_NONE;
static unsigned long last_time = 0;
void joystick_update()
{
  unsigned long currentMillis = millis();
  static unsigned long prev;
  if (currentMillis - prev < 10)
    return;
  prev = currentMillis;
  JoystickAction currentPhysicalAction = getPhysicalActionPosition();

  switch (state)
  {
  case STATE_IDLE:
    if (currentPhysicalAction != JOY_NONE)
    {
      last_action = currentPhysicalAction;
      last_time = currentMillis;
      state = STATE_DEBOUNCING;
    }
    break;
  case STATE_DEBOUNCING:
    if (currentPhysicalAction != last_action)
    {
      last_action = currentPhysicalAction;
      last_time = currentMillis;
    }
    else if (currentPhysicalAction == JOY_NONE)
    {
      state = STATE_IDLE;
    }
    else if ((currentMillis - last_time) >= JOYSTICK_DEBOUNCE_DELAY)
    {
      joystick_action = currentPhysicalAction;
      last_time = currentMillis;
      state = STATE_TRIGGERED;
      // fire callback
      if (action_cb) action_cb(joystick_action);
    }
    break;
  case STATE_TRIGGERED:
    if (currentPhysicalAction == JOY_NONE)
    {
      joystick_action = JOY_NONE;
      state = STATE_IDLE;
    }
    else if (currentPhysicalAction != joystick_action)
    {
      last_action = currentPhysicalAction;
      last_time = currentMillis;
      state = STATE_DEBOUNCING;
    }
    break;
  }
  // Serial.print("Joystick delta x: ");
  // Serial.print(joystick_deltax);
  // Serial.print(" y: ");
  // Serial.print(joystick_deltay);
  // Serial.print("raw x: ");
  // Serial.print(analogRead(VX_PIN));
  // Serial.print(" y: ");
  // Serial.println(analogRead(VY_PIN));
}
