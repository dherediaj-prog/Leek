#include "DongleApp.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "features/scripting/ScriptParser.h"

DongleApp::DongleApp(const char* entityId)
    : dongle(entityId),
      macroSystem(dongle.queue, dongle.keyboard) {
    macroSystem.enabled = false;
    macroSystem.defaultStepDelayMs = 5;

    dongle.audioSink.onReady = [this]() {
        macroSystem.enabled = true;
    };
}

void DongleApp::start(IScriptSource& bootScript) {
    dongle.initPeripherals();

    if (dongle.sdStorage.mountFs("/sdcard")) {
        ScriptParser::loadInto(bootScript, dongle.queue);
        dongle.sdStorage.unmountFs();
    } else {
        ScriptParser::loadInto(bootScript, dongle.queue);
    }

    dongle.startUsb();
}

[[noreturn]] void DongleApp::run() {
    while (true) {
        const uint32_t now = millisNow();
        dongle.audioSink.update(now);
        macroSystem.update(now);
        vTaskDelay(pdMS_TO_TICKS(5));
    }
}

uint32_t DongleApp::millisNow() {
    return static_cast<uint32_t>(esp_timer_get_time() / 1000ULL);
}