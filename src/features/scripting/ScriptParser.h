#pragma once
#include <cstddef>
#include <cstdint>
#include <string>
#include "IScriptSource.h"
#include "features/hid/CommandQueue.h"

class ScriptParser {
public:
    template <std::size_t Capacity>
    static std::size_t loadInto(IScriptSource& source, CommandQueue<Capacity>& queue) {
        source.reset();
        std::string line;
        std::size_t loaded = 0;

        while (source.nextLine(line)) {
            trim(line);
            if (line.empty() || line[0] == '#' || startsWithIgnoreCase(line, "REM")) {
                continue;
            }

            HidAction action;
            if (parseLine(line, action) && queue.enqueue(action)) {
                ++loaded;
            }
        }
        return loaded;
    }

private:
    static bool parseLine(const std::string& line, HidAction& out);
    static uint8_t parseSingleKey(std::string arg);
    static uint8_t asciiToHidUsage(char ch);
    static void trim(std::string& s);
    static std::string toUpper(std::string s);
    static bool equalsIgnoreCase(const std::string& a, const std::string& b);
    static bool startsWithIgnoreCase(const std::string& s, const char* prefix);
};