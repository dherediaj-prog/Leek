#include "FileScriptSource.h"

FileScriptSource::FileScriptSource(const char* filePath)
    : filePath_(filePath) {}

FileScriptSource::~FileScriptSource() {
    if (file_) {
        std::fclose(file_);
        file_ = nullptr;
    }
}

void FileScriptSource::reset() {
    if (file_) {
        std::fclose(file_);
        file_ = nullptr;
    }
    if (filePath_ && filePath_[0] != '\0') {
        file_ = std::fopen(filePath_, "r");
    }
}

bool FileScriptSource::nextLine(std::string& outLine) {
    if (!file_) return false;

    outLine.clear();
    char chunk[128];
    bool readAny = false;

    while (std::fgets(chunk, sizeof(chunk), file_) != nullptr) {
        readAny = true;
        outLine.append(chunk);
        if (!outLine.empty() && outLine.back() == '\n') {
            break;
        }
    }

    if (!readAny) {
        std::fclose(file_);
        file_ = nullptr;
        return false;
    }

    while (!outLine.empty() && (outLine.back() == '\n' || outLine.back() == '\r')) {
        outLine.pop_back();
    }

    if (std::feof(file_)) {
        std::fclose(file_);
        file_ = nullptr;
    }

    return true;
}