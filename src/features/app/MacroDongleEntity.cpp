#include "MacroDongleEntity.h"

MacroDongleEntity::MacroDongleEntity(const char* entityId)
    : id(entityId) {}

void MacroDongleEntity::initPeripherals() {
    keyboard.init();
    audioSink.init();
    sdStorage.init();
}

void MacroDongleEntity::startUsb() {
    UsbCompositeSpec spec;
    spec.hidReportDescriptor = HidKeyboard::reportDescriptor();
    spec.hidReportDescriptorLength = static_cast<uint16_t>(HidKeyboard::reportDescriptorLength());
    spec.audioDescriptorLength = AudioSink::DESCRIPTOR_LENGTH;
    spec.writeAudioDescriptor = &AudioSink::writeDescriptor;
    spec.mscDescriptorLength = SdStorage::DESCRIPTOR_LENGTH;
    spec.writeMscDescriptor = &SdStorage::writeDescriptor;

    usbDevice.init(spec);
}

void MacroDongleEntity::dispose() {
    usbDevice.dispose();
    sdStorage.dispose();
    audioSink.dispose();
    keyboard.dispose();
    queue.clear();
}