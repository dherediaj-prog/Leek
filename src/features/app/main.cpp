#include "DongleApp.h"
#include "features/scripting/FileScriptSource.h"

extern "C" void app_main(void) {
    static DongleApp app("pocket-dongle-s3");
    FileScriptSource sdScript("/sdcard/payload.txt");

    app.start(sdScript);
    app.run();
}