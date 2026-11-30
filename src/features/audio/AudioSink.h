#pragma once
#include <atomic>
#include <cstddef>
#include <cstdint>
#include <functional>

class AudioSink {
public:
    using ReadyCallback = std::function<void()>;

    bool sinkActive = true;
    uint32_t settleDelayMs = 150;
    ReadyCallback onReady;

    void init();
    void dispose();
    void update(uint32_t nowMs);

    void notifyHostActivated();
    std::size_t consumeAudioSamples(const uint8_t* data, std::size_t len);

    bool isInitialized() const { return initialized_; }
    bool isReady() const { return ready_; }
    uint64_t discardedBytes() const { return discardedBytes_; }

    static constexpr uint8_t  EP_OUT_ADDR       = 0x02;
    static constexpr uint16_t EP_OUT_MAX_PKT    = 192;
    static constexpr uint16_t DESCRIPTOR_LENGTH = 109;
    static std::size_t writeDescriptor(uint8_t* dst, uint8_t itfAc, uint8_t itfAs);

private:
    bool initialized_ = false;
    std::atomic<bool> hostActivated_{false};
    bool ready_ = false;
    uint32_t activatedAtMs_ = 0;
    uint64_t discardedBytes_ = 0;
};