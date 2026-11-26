#pragma once
#include "features/hid/CommandQueue.h"
#include "features/hid/HidKeyboard.h"
#include "features/audio/AudioSink.h"
#include "features/storage/SdStorage.h"
#include "features/usb/UsbCompositeDevice.h"

class MacroDongleEntity {
public:
    const char* const id;
    CommandQueue<64> queue;
    HidKeyboard keyboard;
    AudioSink audioSink;
    SdStorage sdStorage;
    UsbCompositeDevice usbDevice;

    explicit MacroDongleEntity(const char* entityId = "pocket-dongle-s3");
    void initPeripherals();
    void startUsb();
    void dispose();
};