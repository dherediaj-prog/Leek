#pragma once
#include <cstdint>
#include <string>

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
    std::string text;
};