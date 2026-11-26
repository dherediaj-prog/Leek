#include "AudioSink.h"
#include "tusb.h"
#include <cstring>

namespace {
AudioSink* g_activeSink = nullptr;

constexpr uint8_t kEpCtrlSamplingFreq = 0x01; // UAC 1.0 SAMPLING_FREQ_CONTROL
uint8_t  g_mute = 0;
int16_t  g_volume = 0;
uint32_t g_sampleRate = 48000;
} // namespace

extern "C" {

bool tud_audio_rx_done_pre_read_cb(uint8_t rhport, uint16_t n_bytes_received,
                                   uint8_t func_id, uint8_t ep_out, uint8_t cur_alt_setting) {
    (void)rhport;
    (void)n_bytes_received;
    (void)func_id;
    (void)ep_out;
    (void)cur_alt_setting;

    uint8_t discardBuf[AudioSink::EP_OUT_MAX_PKT];
    uint16_t bytesRead = 0;

    while ((bytesRead = tud_audio_read(discardBuf, sizeof(discardBuf))) > 0) {
        if (g_activeSink) {
            g_activeSink->consumeAudioSamples(discardBuf, bytesRead);
        }
    }
    return true;
}

bool tud_audio_set_itf_cb(uint8_t rhport, tusb_control_request_t const* p_request) {
    (void)rhport;
    const uint8_t altSetting = TU_U16_LOW(p_request->wValue);
    if (altSetting > 0 && g_activeSink) {
        g_activeSink->notifyHostActivated();
    }
    return true;
}

bool tud_audio_set_itf_close_EP_cb(uint8_t rhport, tusb_control_request_t const* p_request) {
    (void)rhport;
    (void)p_request;
    return true;
}

bool tud_audio_set_req_entity_cb(uint8_t rhport, tusb_control_request_t const* p_request, uint8_t* pBuff) {
    (void)rhport;
    const uint8_t ctrlSel  = TU_U16_HIGH(p_request->wValue);
    const uint8_t entityID = TU_U16_HIGH(p_request->wIndex);

    if (entityID == 0x02 && p_request->bRequest == AUDIO10_CS_REQ_SET_CUR) {
        if (ctrlSel == AUDIO_FU_CTRL_MUTE && p_request->wLength >= 1) {
            g_mute = pBuff[0];
            if (g_activeSink) {
                g_activeSink->notifyHostActivated();
            }
            return true;
        }
        if (ctrlSel == AUDIO_FU_CTRL_VOLUME && p_request->wLength >= 2) {
            g_volume = static_cast<int16_t>(pBuff[0] | (pBuff[1] << 8));
            if (g_activeSink) {
                g_activeSink->notifyHostActivated();
            }
            return true;
        }
    }
    return false;
}

bool tud_audio_get_req_entity_cb(uint8_t rhport, tusb_control_request_t const* p_request) {
    const uint8_t ctrlSel  = TU_U16_HIGH(p_request->wValue);
    const uint8_t entityID = TU_U16_HIGH(p_request->wIndex);

    if (entityID == 0x02) {
        if (ctrlSel == AUDIO_FU_CTRL_MUTE) {
            uint8_t resp = 0;
            switch (p_request->bRequest) {
                case AUDIO10_CS_REQ_GET_CUR:
                    resp = g_mute;
                    if (g_activeSink) g_activeSink->notifyHostActivated();
                    break;
                case AUDIO10_CS_REQ_GET_MIN: resp = 0; break;
                case AUDIO10_CS_REQ_GET_MAX: resp = 1; break;
                case AUDIO10_CS_REQ_GET_RES: resp = 1; break;
                default: return false;
            }
            return tud_audio_buffer_and_schedule_control_xfer(rhport, p_request, &resp, sizeof(resp));
        }
        if (ctrlSel == AUDIO_FU_CTRL_VOLUME) {
            int16_t resp = 0;
            switch (p_request->bRequest) {
                case AUDIO10_CS_REQ_GET_CUR:
                    resp = g_volume;
                    if (g_activeSink) g_activeSink->notifyHostActivated();
                    break;
                case AUDIO10_CS_REQ_GET_MIN: resp = -25600; break; // -100 dB
                case AUDIO10_CS_REQ_GET_MAX: resp = 0;      break; // 0 dB
                case AUDIO10_CS_REQ_GET_RES: resp = 256;    break; // 1 dB
                default: return false;
            }
            return tud_audio_buffer_and_schedule_control_xfer(rhport, p_request, &resp, sizeof(resp));
        }
    }
    return false;
}

bool tud_audio_set_req_ep_cb(uint8_t rhport, tusb_control_request_t const* p_request, uint8_t* pBuff) {
    (void)rhport;
    const uint8_t epAddr  = TU_U16_LOW(p_request->wIndex);
    const uint8_t ctrlSel = TU_U16_HIGH(p_request->wValue);

    if (epAddr == AudioSink::EP_OUT_ADDR &&
        ctrlSel == kEpCtrlSamplingFreq &&
        p_request->bRequest == AUDIO10_CS_REQ_SET_CUR &&
        p_request->wLength >= 3) {
        g_sampleRate = static_cast<uint32_t>(pBuff[0]) |
                       (static_cast<uint32_t>(pBuff[1]) << 8) |
                       (static_cast<uint32_t>(pBuff[2]) << 16);
        if (g_activeSink) {
            g_activeSink->notifyHostActivated();
        }
        return true;
    }
    return false;
}

bool tud_audio_get_req_ep_cb(uint8_t rhport, tusb_control_request_t const* p_request) {
    const uint8_t epAddr  = TU_U16_LOW(p_request->wIndex);
    const uint8_t ctrlSel = TU_U16_HIGH(p_request->wValue);

    if (epAddr == AudioSink::EP_OUT_ADDR && ctrlSel == kEpCtrlSamplingFreq) {
        uint32_t rate = 0;
        switch (p_request->bRequest) {
            case AUDIO10_CS_REQ_GET_CUR: rate = g_sampleRate; break;
            case AUDIO10_CS_REQ_GET_MIN: rate = 48000;        break;
            case AUDIO10_CS_REQ_GET_MAX: rate = 48000;        break;
            case AUDIO10_CS_REQ_GET_RES: rate = 0;            break;
            default: return false;
        }
        uint8_t freqBytes[3] = {
            static_cast<uint8_t>(rate & 0xFF),
            static_cast<uint8_t>((rate >> 8) & 0xFF),
            static_cast<uint8_t>((rate >> 16) & 0xFF)
        };
        return tud_audio_buffer_and_schedule_control_xfer(rhport, p_request, freqBytes, sizeof(freqBytes));
    }
    return false;
}

} // extern "C"

std::size_t AudioSink::writeDescriptor(uint8_t* dst, uint8_t itfAc, uint8_t itfAs) {
    const uint8_t desc[DESCRIPTOR_LENGTH] = {
        8, TUSB_DESC_INTERFACE_ASSOCIATION, itfAc, 2,
        TUSB_CLASS_AUDIO, 0x00, 0x00, 0x05,

        9, TUSB_DESC_INTERFACE, itfAc, 0x00, 0x00,
        TUSB_CLASS_AUDIO, AUDIO_SUBCLASS_CONTROL, 0x00, 0x05,

        9, TUSB_DESC_CS_INTERFACE, AUDIO_CS_AC_INTERFACE_HEADER,
        0x00, 0x01,
        0x28, 0x00,
        0x01,
        itfAs,

        12, TUSB_DESC_CS_INTERFACE, AUDIO_CS_AC_INTERFACE_INPUT_TERMINAL,
        0x01,
        0x01, 0x01,
        0x00,
        0x02,
        0x03, 0x00,
        0x00, 0x00,

        10, TUSB_DESC_CS_INTERFACE, AUDIO_CS_AC_INTERFACE_FEATURE_UNIT,
        0x02,
        0x01,
        0x01,
        0x03,
        0x00,
        0x00,
        0x00,

        9, TUSB_DESC_CS_INTERFACE, AUDIO_CS_AC_INTERFACE_OUTPUT_TERMINAL,
        0x03,
        0x02, 0x03,
        0x00,
        0x02,
        0x00,

        9, TUSB_DESC_INTERFACE, itfAs, 0x00, 0x00,
        TUSB_CLASS_AUDIO, AUDIO_SUBCLASS_STREAMING, 0x00, 0x00,

        9, TUSB_DESC_INTERFACE, itfAs, 0x01, 0x01,
        TUSB_CLASS_AUDIO, AUDIO_SUBCLASS_STREAMING, 0x00, 0x00,

        7, TUSB_DESC_CS_INTERFACE, AUDIO_CS_AS_INTERFACE_AS_GENERAL,
        0x01,
        0x01,
        0x01, 0x00,

        11, TUSB_DESC_CS_INTERFACE, AUDIO_CS_AS_INTERFACE_FORMAT_TYPE,
        AUDIO_FORMAT_TYPE_I,
        0x02,
        0x02,
        16,
        0x01,
        0x80, 0xBB, 0x00,

        9, TUSB_DESC_ENDPOINT, EP_OUT_ADDR,
        0x0D,
        static_cast<uint8_t>(EP_OUT_MAX_PKT & 0xFF),
        static_cast<uint8_t>((EP_OUT_MAX_PKT >> 8) & 0xFF),
        0x01,
        0x00, 0x00,

        7, TUSB_DESC_CS_ENDPOINT, AUDIO_CS_EP_SUBTYPE_GENERAL,
        0x00,
        0x00,
        0x00, 0x00
    };

    std::memcpy(dst, desc, DESCRIPTOR_LENGTH);
    return DESCRIPTOR_LENGTH;
}

void AudioSink::init() {
    if (initialized_) return;
    hostActivated_.store(false, std::memory_order_relaxed);
    ready_ = false;
    activatedAtMs_ = 0;
    discardedBytes_ = 0;
    g_activeSink = this;
    initialized_ = true;
}

void AudioSink::dispose() {
    if (!initialized_) return;
    if (g_activeSink == this) {
        g_activeSink = nullptr;
    }
    hostActivated_.store(false, std::memory_order_relaxed);
    ready_ = false;
    activatedAtMs_ = 0;
    initialized_ = false;
}

void AudioSink::notifyHostActivated() {
    if (!initialized_ || !sinkActive) return;
    hostActivated_.store(true, std::memory_order_release);
}

void AudioSink::update(uint32_t nowMs) {
    if (!initialized_ || !sinkActive || ready_) return;
    if (!hostActivated_.load(std::memory_order_acquire)) return;

    if (activatedAtMs_ == 0) {
        activatedAtMs_ = (nowMs == 0) ? 1 : nowMs;
        return;
    }

    if ((nowMs - activatedAtMs_) >= settleDelayMs) {
        ready_ = true;
        if (onReady) {
            onReady();
        }
    }
}

std::size_t AudioSink::consumeAudioSamples(const uint8_t* data, std::size_t len) {
    (void)data;
    if (!initialized_ || !sinkActive || len == 0) return 0;
    notifyHostActivated();
    discardedBytes_ += len;
    return len;
}