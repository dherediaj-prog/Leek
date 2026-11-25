#pragma once
#include <Arduino.h>
#include <USBHIDKeyboard.h>

class HidKeyboard {
public:
    uint16_t keyHoldMs = 20;

    void init();
    void dispose();
    void typeText(const String& text);
    void tapKey(uint8_t key);
    void chord(uint8_t modifier, uint8_t key);

private:
    USBHIDKeyboard keyboard_;
    bool initialized_ = false;
};