#pragma once
#include <cstddef>
#include <cstdint>
#include "driver/sdspi_host.h"
#include "sdmmc_cmd.h"

class SdStorage {
public:
    bool init();
    void dispose();

    bool mountFs(const char* basePath = "/sdcard");
    void unmountFs();

    bool isInitialized() const { return initialized_; }
    bool hasCard() const { return card_ != nullptr; }
    bool isMounted() const { return mounted_; }

    static constexpr uint8_t  EP_OUT_ADDR       = 0x03;
    static constexpr uint8_t  EP_IN_ADDR        = 0x83;
    static constexpr uint16_t DESCRIPTOR_LENGTH = 23;
    static std::size_t writeDescriptor(uint8_t* dst, uint8_t itfMsc);

private:
    bool initialized_ = false;
    bool mounted_ = false;
    sdspi_dev_handle_t sdspiHandle_ = -1;
    sdmmc_card_t* card_ = nullptr;
};