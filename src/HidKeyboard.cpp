#include "HidKeyboard.h"
// Makes PlatformIO expose the FS dependency required by the framework's USB library.
#include <FS.h>
#include <USB.h>

void HidKeyboard::init() {
    if (initialized_) return;
    keyboard_.begin();
    USB.begin();
    initialized_ = true;
}

void HidKeyboard::dispose() {
    if (!initialized_) return;
    keyboard_.releaseAll();
    keyboard_.end();
    initialized_ = false;
}

void HidKeyboard::typeText(const String& text) {
    if (!initialized_) return;
    keyboard_.print(text);
}

void HidKeyboard::tapKey(uint8_t key) {
    if (!initialized_) return;
    keyboard_.press(key);
    delay(keyHoldMs);
    keyboard_.releaseAll();
}

void HidKeyboard::chord(uint8_t modifier, uint8_t key) {
    if (!initialized_) return;
    keyboard_.press(modifier);
    if (key != 0) keyboard_.press(key);
    delay(keyHoldMs);
    keyboard_.releaseAll();
}
