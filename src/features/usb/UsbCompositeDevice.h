#pragma once
#include <cstddef>
#include <cstdint>

struct UsbCompositeSpec {
    const uint8_t* hidReportDescriptor = nullptr;
    uint16_t hidReportDescriptorLength = 0;
    uint16_t audioDescriptorLength = 0;
    std::size_t (*writeAudioDescriptor)(uint8_t* dst, uint8_t itfAc, uint8_t itfAs) = nullptr;
    uint16_t mscDescriptorLength = 0;
    std::size_t (*writeMscDescriptor)(uint8_t* dst, uint8_t itfMsc) = nullptr;
};

class UsbCompositeDevice {
public:
    void init(const UsbCompositeSpec& spec);
    void dispose();

    bool isInitialized() const { return initialized_; }

private:
    bool initialized_ = false;
};