#pragma once
#include "AceButton.h"
using ace_button::AceButton;
using ace_button::ButtonConfig;
using ace_button::LadderButtonConfig;

#define BUTTON_VPIN_UP_LAST 0
#define BUTTON_VPIN_UP_NEXT 1
#define BUTTON_VPIN_DOWN_NEXT 2
#define BUTTON_VPIN_DOWN_LAST 3
#define JOYSTICK_MID_PIN 35

void buttons_init();
void buttons_update();

class ButtonEventHandlers
{
private:
#define MAX_HANDLERS 5
    static ButtonConfig::EventHandler handlers[MAX_HANDLERS];
    static uint8_t handlerCount;

public:
    void addHandler(ButtonConfig::EventHandler handler)
    {
        if (handlerCount < MAX_HANDLERS)
        {
            handlers[handlerCount++] = handler;
        }
    }
    void removeHandler(ButtonConfig::EventHandler handler)
    {
        bool found = false;
        for (uint8_t i = 0; i < handlerCount; i++)
        {
            if (handlers[i] == handler)
            {
                // Shift remaining handlers down
                for (uint8_t j = i; j < handlerCount - 1; j++)
                {
                    handlers[j] = handlers[j + 1];
                }
                handlerCount--;
                i--; // Check the same index again as elements have shifted
                found = true;
            }
        }
        
        if (!found) {
            // Optionally handle the case when handler was not found
            // For now, just return silently
            return;
        }
    }

    static void handle(AceButton *button, uint8_t eventType, uint8_t buttonState)
    {
        for (int i = 0; i < handlerCount; i++)
        {
            handlers[i](button, eventType, buttonState);
        }
    }
};

extern ButtonEventHandlers button_EventHandlers;
