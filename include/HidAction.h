#pragma once
#include <Arduino.h>

enum class HidActionType : uint8_t {
    None,
    Delay,
    TypeText,
    TapKey,
    Chord
};

struct HidAction {
    HidActionType type = HidActionType::None;
    uint32_t delayMs = 0;
    uint8_t modifier = 0;
    uint8_t key = 0;
    String text;
};