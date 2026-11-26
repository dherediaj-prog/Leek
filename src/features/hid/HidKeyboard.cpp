#include "HidKeyboard.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "tusb.h"

namespace {
constexpr uint8_t kHidReportDesc[] = {
    TUD_HID_REPORT_DESC_KEYBOARD()
};

constexpr uint8_t kUsAsciiToKeycode[128][2] = { HID_ASCII_TO_KEYCODE };
} // namespace

extern "C" {

uint8_t const* tud_hid_descriptor_report_cb(uint8_t instance) {
    (void)instance;
    return kHidReportDesc;
}

uint16_t tud_hid_get_report_cb(uint8_t instance, uint8_t report_id,
                               hid_report_type_t report_type, uint8_t* buffer, uint16_t reqlen) {
    (void)instance;
    (void)report_id;
    (void)report_type;
    (void)buffer;
    (void)reqlen;
    return 0;
}

void tud_hid_set_report_cb(uint8_t instance, uint8_t report_id,
                           hid_report_type_t report_type, uint8_t const* buffer, uint16_t bufsize) {
    (void)instance;
    (void)report_id;
    (void)report_type;
    (void)buffer;
    (void)bufsize;
}

} // extern "C"

const uint8_t* HidKeyboard::reportDescriptor() {
    return kHidReportDesc;
}

std::size_t HidKeyboard::reportDescriptorLength() {
    return sizeof(kHidReportDesc);
}

void HidKeyboard::init() {
    if (initialized_) return;
    initialized_ = true;
}

void HidKeyboard::dispose() {
    if (!initialized_) return;
    releaseAll();
    initialized_ = false;
}

void HidKeyboard::mapAscii(unsigned char ch, uint8_t& outModifier, uint8_t& outKeycode) const {
    outModifier = 0;
    outKeycode = 0;
    if (ch >= 128) return;

    if (layout == KeyboardLayout::US) {
        outModifier = kUsAsciiToKeycode[ch][0] ? KEYBOARD_MODIFIER_LEFTSHIFT : 0;
        outKeycode  = kUsAsciiToKeycode[ch][1];
        return;
    }

    // Letras, números y teclas de control coinciden con US QWERTY
    if ((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
        (ch >= '0' && ch <= '9') || ch == ' ' || ch == '\n' || ch == '\t') {
        outModifier = kUsAsciiToKeycode[ch][0] ? KEYBOARD_MODIFIER_LEFTSHIFT : 0;
        outKeycode  = kUsAsciiToKeycode[ch][1];
        return;
    }

    // Puntuación común en Español (ES-LA y ES-ES)
    switch (ch) {
        case '!':  outModifier = KEYBOARD_MODIFIER_LEFTSHIFT; outKeycode = HID_KEY_1; break;
        case '"':  outModifier = KEYBOARD_MODIFIER_LEFTSHIFT; outKeycode = HID_KEY_2; break;
        case '#':  outModifier = KEYBOARD_MODIFIER_LEFTSHIFT; outKeycode = HID_KEY_3; break;
        case '$':  outModifier = KEYBOARD_MODIFIER_LEFTSHIFT; outKeycode = HID_KEY_4; break;
        case '%':  outModifier = KEYBOARD_MODIFIER_LEFTSHIFT; outKeycode = HID_KEY_5; break;
        case '&':  outModifier = KEYBOARD_MODIFIER_LEFTSHIFT; outKeycode = HID_KEY_6; break;
        case '/':  outModifier = KEYBOARD_MODIFIER_LEFTSHIFT; outKeycode = HID_KEY_7; break;
        case '(':  outModifier = KEYBOARD_MODIFIER_LEFTSHIFT; outKeycode = HID_KEY_8; break;
        case ')':  outModifier = KEYBOARD_MODIFIER_LEFTSHIFT; outKeycode = HID_KEY_9; break;
        case '=':  outModifier = KEYBOARD_MODIFIER_LEFTSHIFT; outKeycode = HID_KEY_0; break;
        case '\'': outModifier = 0;                           outKeycode = HID_KEY_MINUS; break;
        case '?':  outModifier = KEYBOARD_MODIFIER_LEFTSHIFT; outKeycode = HID_KEY_MINUS; break;
        case ',':  outModifier = 0;                           outKeycode = HID_KEY_COMMA; break;
        case ';':  outModifier = KEYBOARD_MODIFIER_LEFTSHIFT; outKeycode = HID_KEY_COMMA; break;
        case '.':  outModifier = 0;                           outKeycode = HID_KEY_PERIOD; break;
        case ':':  outModifier = KEYBOARD_MODIFIER_LEFTSHIFT; outKeycode = HID_KEY_PERIOD; break;
        case '-':  outModifier = 0;                           outKeycode = HID_KEY_SLASH; break;
        case '_':  outModifier = KEYBOARD_MODIFIER_LEFTSHIFT; outKeycode = HID_KEY_SLASH; break;
        case '|':
            if (layout == KeyboardLayout::ES_LA) {
                outModifier = 0;
                outKeycode = HID_KEY_GRAVE; // Tecla a la izquierda del 1 en ES-LA
            } else {
                outModifier = KEYBOARD_MODIFIER_RIGHTALT;
                outKeycode = HID_KEY_1;     // AltGr + 1 en ES-ES
            }
            break;
        case '+':
            outKeycode = (layout == KeyboardLayout::ES_LA) ? HID_KEY_EQUAL : HID_KEY_BRACKET_RIGHT;
            break;
        case '*':
            outModifier = KEYBOARD_MODIFIER_LEFTSHIFT;
            outKeycode = (layout == KeyboardLayout::ES_LA) ? HID_KEY_EQUAL : HID_KEY_BRACKET_RIGHT;
            break;
        case '@':
            outModifier = KEYBOARD_MODIFIER_RIGHTALT;
            outKeycode = (layout == KeyboardLayout::ES_LA) ? HID_KEY_Q : HID_KEY_2;
            break;
        case '\\':
            outModifier = KEYBOARD_MODIFIER_RIGHTALT;
            outKeycode = (layout == KeyboardLayout::ES_LA) ? HID_KEY_MINUS : HID_KEY_GRAVE;
            break;
        default:
            break;
    }
}

void HidKeyboard::typeText(const std::string& text) {
    if (!initialized_) return;

    for (unsigned char ch : text) {
        uint8_t modifier = 0;
        uint8_t keycode = 0;
        mapAscii(ch, modifier, keycode);
        if (keycode == 0) continue;

        sendReport(modifier, keycode);
        vTaskDelay(pdMS_TO_TICKS(charIntervalMs));
        releaseAll();
        vTaskDelay(pdMS_TO_TICKS(charIntervalMs));
    }
}

void HidKeyboard::tapKey(uint8_t key) {
    if (!initialized_) return;
    sendReport(0, key);
    vTaskDelay(pdMS_TO_TICKS(keyHoldMs));
    releaseAll();
}

void HidKeyboard::chord(uint8_t modifier, uint8_t key) {
    if (!initialized_) return;
    sendReport(modifier, key);
    vTaskDelay(pdMS_TO_TICKS(keyHoldMs));
    releaseAll();
}

bool HidKeyboard::sendReport(uint8_t modifier, uint8_t keycode) const {
    if (!tud_mounted()) return false;

    for (int attempt = 0; attempt < 50 && !tud_hid_ready(); ++attempt) {
        vTaskDelay(pdMS_TO_TICKS(1));
    }
    if (!tud_hid_ready()) return false;

    uint8_t keycodes[6] = { keycode, 0, 0, 0, 0, 0 };
    return tud_hid_keyboard_report(0, modifier, keycodes);
}

void HidKeyboard::releaseAll() const {
    sendReport(0, 0);
}