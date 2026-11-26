#include "UsbCompositeDevice.h"
#include "tinyusb.h"
#include "tusb.h"
#include "esp_err.h"
#include <cstring>

namespace {
enum : uint8_t {
    ITF_NUM_HID = 0,
    ITF_NUM_AUDIO_CONTROL = 1,
    ITF_NUM_AUDIO_STREAMING = 2,
    ITF_NUM_MSC = 3,
    ITF_NUM_TOTAL = 4
};

constexpr uint8_t     HID_EP_IN_ADDR      = 0x81;
constexpr std::size_t kMaxConfigDescBytes = 256;

const tusb_desc_device_t kDeviceDescriptor = {
    .bLength            = sizeof(tusb_desc_device_t),
    .bDescriptorType    = TUSB_DESC_DEVICE,
    .bcdUSB             = 0x0200,
    .bDeviceClass       = TUSB_CLASS_MISC,
    .bDeviceSubClass    = MISC_SUBCLASS_COMMON,
    .bDeviceProtocol    = MISC_PROTOCOL_IAD,
    .bMaxPacketSize0    = CFG_TUD_ENDPOINT0_SIZE,
    .idVendor           = 0x303A,
    .idProduct          = 0x4007, // PID actualizado para compuesto HID + Audio + MSC
    .bcdDevice          = 0x0100,
    .iManufacturer      = 0x01,
    .iProduct           = 0x02,
    .iSerialNumber      = 0x03,
    .bNumConfigurations = 0x01
};

const char* kStringDescriptors[] = {
    (const char[]){ 0x09, 0x04 },
    "Pocket-Dongle",
    "Pocket-Dongle-S3 Composite",
    "PDS3-0001",
    "HID Keyboard",
    "USB Audio Headphones",
    "Pocket-Dongle Storage"
};

uint8_t kConfigDescriptor[kMaxConfigDescBytes];

void buildConfigurationDescriptor(const UsbCompositeSpec& spec) {
    const uint16_t totalLen = static_cast<uint16_t>(
        TUD_CONFIG_DESC_LEN + TUD_HID_DESC_LEN + spec.audioDescriptorLength + spec.mscDescriptorLength
    );

    const uint8_t headerAndHid[] = {
        TUD_CONFIG_DESCRIPTOR(1, ITF_NUM_TOTAL, 0, totalLen, 0x00, 100),
        TUD_HID_DESCRIPTOR(
            ITF_NUM_HID,
            4,
            HID_ITF_PROTOCOL_KEYBOARD,
            spec.hidReportDescriptorLength,
            HID_EP_IN_ADDR,
            CFG_TUD_HID_EP_BUFSIZE,
            1
        )
    };

    std::size_t offset = 0;
    std::memcpy(kConfigDescriptor + offset, headerAndHid, sizeof(headerAndHid));
    offset += sizeof(headerAndHid);

    if (spec.writeAudioDescriptor) {
        offset += spec.writeAudioDescriptor(
            kConfigDescriptor + offset,
            ITF_NUM_AUDIO_CONTROL,
            ITF_NUM_AUDIO_STREAMING
        );
    }

    if (spec.writeMscDescriptor) {
        offset += spec.writeMscDescriptor(
            kConfigDescriptor + offset,
            ITF_NUM_MSC
        );
    }
}
} // namespace

void UsbCompositeDevice::init(const UsbCompositeSpec& spec) {
    if (initialized_) return;

    buildConfigurationDescriptor(spec);

    tinyusb_config_t tusbCfg = {};
    tusbCfg.device_descriptor       = &kDeviceDescriptor;
    tusbCfg.string_descriptor       = kStringDescriptors;
    tusbCfg.string_descriptor_count = sizeof(kStringDescriptors) / sizeof(kStringDescriptors[0]);
    tusbCfg.external_phy            = false;
#if (TUD_OPT_HIGH_SPEED)
    tusbCfg.fs_configuration_descriptor = kConfigDescriptor;
    tusbCfg.hs_configuration_descriptor = kConfigDescriptor;
    tusbCfg.qualifier_descriptor        = nullptr;
#else
    tusbCfg.configuration_descriptor    = kConfigDescriptor;
#endif

    ESP_ERROR_CHECK(tinyusb_driver_install(&tusbCfg));
    initialized_ = true;
}

void UsbCompositeDevice::dispose() {
    if (!initialized_) return;
    tinyusb_driver_uninstall();
    initialized_ = false;
}