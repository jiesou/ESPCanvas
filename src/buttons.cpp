#include "buttons.h"
#include "buzzer.h"
#include "canvas.h"

#define ADC_PIN 34

AceButton midButton(JOYSTICK_MID_PIN);

#define NUM_LADDER_BUTTONS 4
AceButton upLastButton(nullptr, BUTTON_VPIN_UP_LAST);
AceButton upNextButton(nullptr, BUTTON_VPIN_UP_NEXT);
AceButton downNextButton(nullptr, BUTTON_VPIN_DOWN_NEXT);
AceButton downLastButton(nullptr, BUTTON_VPIN_DOWN_LAST);
static AceButton *const LADDER_BUTTONS[NUM_LADDER_BUTTONS] = {
    &upLastButton,
    &upNextButton,
    &downNextButton,
    &downLastButton,
};
static const uint8_t NUM_LEVELS = NUM_LADDER_BUTTONS + 1;
static const uint16_t LEVELS[NUM_LEVELS] = {
    0,
    1950,
    2660,
    2990,
    4095};
static LadderButtonConfig ladderButtonConfig(
    ADC_PIN, NUM_LEVELS, LEVELS, NUM_LADDER_BUTTONS, LADDER_BUTTONS);

ButtonEventHandlers button_EventHandlers;
ButtonConfig::EventHandler ButtonEventHandlers::handlers[MAX_HANDLERS];
uint8_t ButtonEventHandlers::handlerCount = 0;

void buttons_init()
{
    pinMode(ADC_PIN, INPUT);
    pinMode(JOYSTICK_MID_PIN, INPUT_PULLUP); // PIN 35 actually dont have built-in pullup, but just in case
    ButtonConfig *buttonConfig = ButtonConfig::getSystemButtonConfig();
    buttonConfig->setEventHandler(button_EventHandlers.handle);
    buttonConfig->setFeature(ButtonConfig::kFeatureClick);
    buttonConfig->setFeature(ButtonConfig::kFeatureLongPress);

    ladderButtonConfig.setEventHandler(button_EventHandlers.handle);
    ladderButtonConfig.setFeature(ButtonConfig::kFeatureClick);
    ladderButtonConfig.setFeature(ButtonConfig::kFeatureLongPress);

    button_EventHandlers.addHandler([](AceButton *button, uint8_t eventType, uint8_t buttonState)
                                    {
    Serial.print(F("handleEvent(): pin: "));
    Serial.print(button->getPin());
    Serial.print(F("; eventType: "));
    Serial.print(AceButton::eventName(eventType));
    Serial.print(F("; buttonState: "));
    Serial.println(buttonState);

    switch (eventType)
    {
    case AceButton::kEventPressed:
        buzzer_tap_low();
        break;
    case AceButton::kEventReleased:
        buzzer_tap_high();
        break;
    case AceButton::kEventLongPressed:
        buzzer_tap_low();
        break;
    } });
}

void buttons_update()
{
    // DO NOT USE delay(5) to do this.
    unsigned long now = millis();
    static unsigned long prev = millis();
    if (now - prev > 5)
    {
        ladderButtonConfig.checkButtons();
        prev = now;
    }
    midButton.check();
}
