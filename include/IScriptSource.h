#pragma once
#include <Arduino.h>

class IScriptSource {
public:
    virtual ~IScriptSource() = default;
    virtual void reset() = 0;
    virtual bool nextLine(String& outLine) = 0;
};