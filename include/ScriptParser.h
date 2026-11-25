#pragma once
#include <stddef.h>
#include "IScriptSource.h"
#include "CommandQueue.h"

class ScriptParser {
public:
    template <size_t Capacity>
    static size_t loadInto(IScriptSource& source, CommandQueue<Capacity>& queue) {
        source.reset();
        String line;
        size_t loaded = 0;

        while (source.nextLine(line)) {
            line.trim();
            if (line.isEmpty() || line.startsWith("#") || line.startsWith("REM")) {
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
    static bool parseLine(const String& line, HidAction& out);
    static uint8_t parseSingleKey(String arg);
};