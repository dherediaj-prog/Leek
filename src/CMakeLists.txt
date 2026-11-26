FILE(GLOB_RECURSE app_sources
        ${CMAKE_SOURCE_DIR}/src/*.cpp
        ${CMAKE_SOURCE_DIR}/src/*.c
)

idf_component_register(
        SRCS ${app_sources}
        INCLUDE_DIRS
        "."
        "features/usb"
        "features/hid"
        "features/audio"
        "features/storage"
        "features/scripting"
        "features/macro_runner"
        "features/app"
        REQUIRES
        esp_tinyusb
        freertos
        driver
        sdmmc
        fatfs
        esp_timer
)