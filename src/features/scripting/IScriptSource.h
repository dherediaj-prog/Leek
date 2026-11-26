#pragma once
#include <string>

class IScriptSource {
public:
    virtual ~IScriptSource() = default;
    virtual void reset() = 0;
    virtual bool nextLine(std::string& outLine) = 0;
};