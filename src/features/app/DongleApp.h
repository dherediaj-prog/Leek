#pragma once
#include <cstdint>
#include "MacroDongleEntity.h"
#include "features/macro_runner/MacroExecutionSystem.h"
#include "features/scripting/IScriptSource.h"

class DongleApp {
public:
    MacroDongleEntity dongle;
    MacroExecutionSystem<64> macroSystem;

    explicit DongleApp(const char* entityId = "pocket-dongle-s3");

    void start(IScriptSource& bootScript);
    [[noreturn]] void run();

private:
    static uint32_t millisNow();
};