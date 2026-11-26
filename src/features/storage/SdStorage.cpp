#include "SdStorage.h"
#include "driver/spi_common.h"
#include "tusb.h"
#include "tusb_msc_storage.h"
#include <cstring>

#ifndef PIN_SD_CS
#define PIN_SD_CS   47
#endif
#ifndef PIN_SD_SCK
#define PIN_SD_SCK  17
#endif
#ifndef PIN_SD_MOSI
#define PIN_SD_MOSI 18
#endif
#ifndef PIN_SD_MISO
#define PIN_SD_MISO 16
#endif

std::size_t SdStorage::writeDescriptor(uint8_t* dst, uint8_t itfMsc) {
    const uint8_t desc[DESCRIPTOR_LENGTH] = {
        TUD_MSC_DESCRIPTOR(
            itfMsc,
            6,
            EP_OUT_ADDR,
            EP_IN_ADDR,
            64
        )
    };
    std::memcpy(dst, desc, DESCRIPTOR_LENGTH);
    return DESCRIPTOR_LENGTH;
}

bool SdStorage::init() {
    if (initialized_) return hasCard();

    sdmmc_host_t host = SDSPI_HOST_DEFAULT();
    const auto spiHost = static_cast<spi_host_device_t>(host.slot);

    spi_bus_config_t busCfg = {};
    busCfg.mosi_io_num     = PIN_SD_MOSI;
    busCfg.miso_io_num     = PIN_SD_MISO;
    busCfg.sclk_io_num     = PIN_SD_SCK;
    busCfg.quadwp_io_num   = -1;
    busCfg.quadhd_io_num   = -1;
    busCfg.max_transfer_sz = 4096;

    esp_err_t err = spi_bus_initialize(spiHost, &busCfg, SPI_DMA_CH_AUTO);
    if (err != ESP_OK && err != ESP_ERR_INVALID_STATE) {
        return false;
    }

    err = sdspi_host_init();
    if (err != ESP_OK && err != ESP_ERR_INVALID_STATE) {
        return false;
    }

    sdspi_device_config_t slotCfg = SDSPI_DEVICE_CONFIG_DEFAULT();
    slotCfg.gpio_cs = static_cast<gpio_num_t>(PIN_SD_CS);
    slotCfg.host_id = spiHost;

    sdspi_dev_handle_t handle = -1;
    if (sdspi_host_init_device(&slotCfg, &handle) != ESP_OK) {
        return false;
    }

    host.slot = handle;
    sdmmc_card_t* probedCard = new sdmmc_card_t{};
    if (sdmmc_card_init(&host, probedCard) != ESP_OK) {
        delete probedCard;
        sdspi_host_remove_device(handle);
        initialized_ = true;
        return false;
    }

    tinyusb_msc_sdmmc_config_t mscCfg = {};
    mscCfg.card = probedCard;
    if (tinyusb_msc_storage_init_sdmmc(&mscCfg) != ESP_OK) {
        delete probedCard;
        sdspi_host_remove_device(handle);
        initialized_ = true;
        return false;
    }

    sdspiHandle_ = handle;
    card_ = probedCard;
    initialized_ = true;
    return true;
}

bool SdStorage::mountFs(const char* basePath) {
    if (!hasCard()) return false;
    if (mounted_) return true;

    if (tinyusb_msc_storage_mount(basePath) == ESP_OK) {
        mounted_ = true;
        return true;
    }
    return false;
}

void SdStorage::unmountFs() {
    if (!mounted_) return;
    tinyusb_msc_storage_unmount();
    mounted_ = false;
}

void SdStorage::dispose() {
    if (!initialized_) return;

    unmountFs();

    if (card_) {
        tinyusb_msc_storage_deinit();
        delete card_;
        card_ = nullptr;
    }
    if (sdspiHandle_ >= 0) {
        sdspi_host_remove_device(sdspiHandle_);
        sdspiHandle_ = -1;
    }
    initialized_ = false;
}