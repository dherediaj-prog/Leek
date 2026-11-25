#pragma once
#include "CommandQueue.h"
#include "HidKeyboard.h"

class MacroDongleEntity {
public:
    const char* const id;
    CommandQueue<64> queue;
    HidKeyboard keyboard;

    explicit MacroDongleEntity(const char* entityId = "macro-dongle");
    void init();
    void dispose();
};