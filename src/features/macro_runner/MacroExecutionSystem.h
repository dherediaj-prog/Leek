#pragma once
#include <cstddef>
#include <cstdint>
#include "features/hid/CommandQueue.h"
#include "features/hid/HidKeyboard.h"

template <std::size_t Capacity>
class MacroExecutionSystem {
public:
    bool enabled = true;
    uint32_t defaultStepDelayMs = 40;

    MacroExecutionSystem(CommandQueue<Capacity>& queue, HidKeyboard& keyboard)
        : queue_(queue), keyboard_(keyboard) {}

    void update(uint32_t nowMs) {
        if (!enabled || nowMs < nextActionAtMs_) return;

        HidAction action;
        if (!queue_.dequeue(action)) return;

        switch (action.type) {
            case HidActionType::Delay:
                nextActionAtMs_ = nowMs + action.delayMs;
                break;

            case HidActionType::TypeText:
                keyboard_.typeText(action.text);
                nextActionAtMs_ = nowMs + defaultStepDelayMs;
                break;

            case HidActionType::TapKey:
                keyboard_.tapKey(action.key);
                nextActionAtMs_ = nowMs + defaultStepDelayMs;
                break;

            case HidActionType::Chord:
                keyboard_.chord(action.modifier, action.key);
                nextActionAtMs_ = nowMs + defaultStepDelayMs;
                break;

            case HidActionType::None:
                break;
        }
    }

private:
    CommandQueue<Capacity>& queue_;
    HidKeyboard& keyboard_;
    uint32_t nextActionAtMs_ = 0;
};