#pragma once
#include <cstdio>
#include <string>
#include "IScriptSource.h"

class FileScriptSource : public IScriptSource {
public:
    explicit FileScriptSource(const char* filePath);
    ~FileScriptSource() override;

    FileScriptSource(const FileScriptSource&) = delete;
    FileScriptSource& operator=(const FileScriptSource&) = delete;

    void reset() override;
    bool nextLine(std::string& outLine) override;

private:
    const char* filePath_;
    std::FILE* file_ = nullptr;
};