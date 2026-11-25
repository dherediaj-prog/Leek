#include "ScriptParser.h"
#include <USBHIDKeyboard.h>

bool ScriptParser::parseLine(const String& line, HidAction& out) {
    int spaceIdx = line.indexOf(' ');
    String cmd = (spaceIdx == -1) ? line : line.substring(0, spaceIdx);
    String arg = (spaceIdx == -1) ? "" : line.substring(spaceIdx + 1);
    cmd.toUpperCase();

    if (cmd == "DELAY") {
        out.type = HidActionType::Delay;
        out.delayMs = arg.toInt();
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
    return false;
}

uint8_t ScriptParser::parseSingleKey(String arg) {
    arg.trim();
    if (arg.isEmpty()) return 0;
    if (arg.equalsIgnoreCase("ENTER")) return KEY_RETURN;
    if (arg.equalsIgnoreCase("TAB")) return KEY_TAB;
    if (arg.equalsIgnoreCase("ESC")) return KEY_ESC;
    if (arg.equalsIgnoreCase("F4")) return KEY_F4;
    return static_cast<uint8_t>(arg.charAt(0));
}
