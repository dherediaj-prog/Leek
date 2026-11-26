#include "StringScriptSource.h"

StringScriptSource::StringScriptSource(const char* script)
    : script_(script) {}

void StringScriptSource::reset() {
    cursor_ = 0;
}

bool StringScriptSource::nextLine(std::string& outLine) {
    if (!script_ || script_[cursor_] == '\0') return false;

    std::size_t start = cursor_;
    while (script_[cursor_] != '\0' && script_[cursor_] != '\n') {
        ++cursor_;
    }

    std::size_t len = cursor_ - start;
    if (len > 0 && script_[start + len - 1] == '\r') {
        --len;
    }

    outLine.assign(script_ + start, len);

    if (script_[cursor_] == '\n') {
        ++cursor_;
    }
    return true;
}