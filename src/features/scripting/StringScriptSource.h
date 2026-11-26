#pragma once
#include <cstddef>
#include <string>
#include "IScriptSource.h"

class StringScriptSource : public IScriptSource {
public:
    explicit StringScriptSource(const char* script);

    void reset() override;
    bool nextLine(std::string& outLine) override;

private:
    const char* script_;
    std::size_t cursor_ = 0;
};