#include "ScriptParser.h"
#include "features/hid/HidKeycodes.h"
#include <cctype>
#include <cstdlib>

bool ScriptParser::parseLine(const std::string& line, HidAction& out) {
    std::size_t spaceIdx = line.find(' ');
    std::string cmd = toUpper((spaceIdx == std::string::npos) ? line : line.substr(0, spaceIdx));
    std::string arg = (spaceIdx == std::string::npos) ? "" : line.substr(spaceIdx + 1);

    if (cmd == "DELAY") {
        out.type = HidActionType::Delay;
        out.delayMs = static_cast<uint32_t>(std::strtoul(arg.c_str(), nullptr, 10));
        return true;
    }
    if (cmd == "STRING") {
        out.type = HidActionType::TypeText;
        out.text = arg;
        return true;
    }
    if (cmd == "ENTER") {
        out.type = HidActionType::TapKey;
        out.key = KEY_RETURN;
        return true;
    }
    if (cmd == "TAB") {
        out.type = HidActionType::TapKey;
        out.key = KEY_TAB;
        return true;
    }
    if (cmd == "ESC") {
        out.type = HidActionType::TapKey;
        out.key = KEY_ESC;
        return true;
    }
    if (cmd == "LEFT") {
        out.type = HidActionType::TapKey;
        out.key = KEY_LEFT_ARROW;
        return true;
    }
    if (cmd == "RIGHT") {
        out.type = HidActionType::TapKey;
        out.key = KEY_RIGHT_ARROW;
        return true;
    }
    if (cmd == "UP") {
        out.type = HidActionType::TapKey;
        out.key = KEY_UP_ARROW;
        return true;
    }
    if (cmd == "DOWN") {
        out.type = HidActionType::TapKey;
        out.key = KEY_DOWN_ARROW;
        return true;
    }
    if (cmd == "GUI" || cmd == "WIN") {
        out.type = HidActionType::Chord;
        out.modifier = KEY_LEFT_GUI;
        out.key = parseSingleKey(arg);
        return true;
    }
    if (cmd == "CTRL") {
        out.type = HidActionType::Chord;
        out.modifier = KEY_LEFT_CTRL;
        out.key = parseSingleKey(arg);
        return true;
    }
    if (cmd == "ALT") {
        out.type = HidActionType::Chord;
        out.modifier = KEY_LEFT_ALT;
        out.key = parseSingleKey(arg);
        return true;
    }
    if (cmd == "SHIFT") {
        out.type = HidActionType::Chord;
        out.modifier = KEY_LEFT_SHIFT;
        out.key = parseSingleKey(arg);
        return true;
    }
    if (cmd == "CTRL-SHIFT" || cmd == "CTRL+SHIFT") {
        out.type = HidActionType::Chord;
        out.modifier = KEY_LEFT_CTRL | KEY_LEFT_SHIFT;
        out.key = parseSingleKey(arg);
        return true;
    }

    return false;
}

uint8_t ScriptParser::parseSingleKey(std::string arg) {
    trim(arg);
    if (arg.empty()) return 0;
    if (equalsIgnoreCase(arg, "ENTER")) return KEY_RETURN;
    if (equalsIgnoreCase(arg, "TAB"))   return KEY_TAB;
    if (equalsIgnoreCase(arg, "ESC"))   return KEY_ESC;
    if (equalsIgnoreCase(arg, "F4"))    return KEY_F4;
    if (equalsIgnoreCase(arg, "LEFT"))  return KEY_LEFT_ARROW;
    if (equalsIgnoreCase(arg, "RIGHT")) return KEY_RIGHT_ARROW;
    if (equalsIgnoreCase(arg, "UP"))    return KEY_UP_ARROW;
    if (equalsIgnoreCase(arg, "DOWN"))  return KEY_DOWN_ARROW;
    return asciiToHidUsage(arg[0]);
}

uint8_t ScriptParser::asciiToHidUsage(char ch) {
    if (ch >= 'a' && ch <= 'z') return static_cast<uint8_t>(HID_KEY_A + (ch - 'a'));
    if (ch >= 'A' && ch <= 'Z') return static_cast<uint8_t>(HID_KEY_A + (ch - 'A'));
    if (ch >= '1' && ch <= '9') return static_cast<uint8_t>(HID_KEY_1 + (ch - '1'));
    if (ch == '0') return HID_KEY_0;
    return 0;
}

void ScriptParser::trim(std::string& s) {
    std::size_t first = 0;
    while (first < s.size() && std::isspace(static_cast<unsigned char>(s[first]))) {
        ++first;
    }
    std::size_t last = s.size();
    while (last > first && std::isspace(static_cast<unsigned char>(s[last - 1]))) {
        --last;
    }
    s = s.substr(first, last - first);
}

std::string ScriptParser::toUpper(std::string s) {
    for (char& c : s) {
        c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    }
    return s;
}

bool ScriptParser::equalsIgnoreCase(const std::string& a, const std::string& b) {
    if (a.size() != b.size()) return false;
    for (std::size_t i = 0; i < a.size(); ++i) {
        if (std::toupper(static_cast<unsigned char>(a[i])) !=
            std::toupper(static_cast<unsigned char>(b[i]))) {
            return false;
        }
    }
    return true;
}

bool ScriptParser::startsWithIgnoreCase(const std::string& s, const char* prefix) {
    std::size_t i = 0;
    while (prefix[i] != '\0') {
        if (i >= s.size()) return false;
        if (std::toupper(static_cast<unsigned char>(s[i])) !=
            std::toupper(static_cast<unsigned char>(prefix[i]))) {
            return false;
        }
        ++i;
    }
    return true;
}