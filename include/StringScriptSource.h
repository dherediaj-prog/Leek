#pragma once
#include "IScriptSource.h"

class StringScriptSource : public IScriptSource {
public:
    explicit StringScriptSource(const char* script);

    void reset() override;
    bool nextLine(String& outLine) override;

private:
    const char* script_;
    size_t cursor_ = 0;
};