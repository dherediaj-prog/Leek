#include "StringScriptSource.h"

StringScriptSource::StringScriptSource(const char* script)
    : script_(script) {}

void StringScriptSource::reset() {
    cursor_ = 0;
}

bool StringScriptSource::nextLine(String& outLine) {
    if (!script_ || script_[cursor_] == '\0') return false;

    size_t start = cursor_;
    while (script_[cursor_] != '\0' && script_[cursor_] != '\n') {
        ++cursor_;
    }

    size_t len = cursor_ - start;
    if (len > 0 && script_[start + len - 1] == '\r') {
        --len;
    }

    outLine = "";
    outLine.reserve(len);
    for (size_t i = 0; i < len; ++i) {
        outLine += script_[start + i];
    }

    if (script_[cursor_] == '\n') {
        ++cursor_;
    }
    return true;
}
