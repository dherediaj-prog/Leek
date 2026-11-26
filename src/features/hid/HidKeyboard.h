#pragma once
#include <cstddef>
#include <cstdint>
#include <string>

enum class KeyboardLayout : uint8_t {
    ES_LA, // Español Latinoamérica
    ES_ES, // Español España
    US     // Inglés Estados Unidos
};

class HidKeyboard {
public:
    KeyboardLayout layout = KeyboardLayout::ES_LA;
    uint16_t keyHoldMs = 15;
    uint16_t charIntervalMs = 3;

    void init();
    void dispose();
    void typeText(const std::string& text);
    void tapKey(uint8_t key);
    void chord(uint8_t modifier, uint8_t key);

    bool isInitialized() const { return initialized_; }

    static const uint8_t* reportDescriptor();
    static std::size_t reportDescriptorLength();

private:
    bool initialized_ = false;

    void mapAscii(unsigned char ch, uint8_t& outModifier, uint8_t& outKeycode) const;
    bool sendReport(uint8_t modifier, uint8_t keycode) const;
    void releaseAll() const;
};