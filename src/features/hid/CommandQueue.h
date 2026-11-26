#pragma once
#include <cstddef>
#include "HidAction.h"

template <std::size_t Capacity = 64>
class CommandQueue {
public:
    bool enqueue(const HidAction& action) {
        if (count_ >= Capacity) return false;
        buffer_[tail_] = action;
        tail_ = (tail_ + 1) % Capacity;
        ++count_;
        return true;
    }

    bool dequeue(HidAction& outAction) {
        if (count_ == 0) return false;
        outAction = buffer_[head_];
        head_ = (head_ + 1) % Capacity;
        --count_;
        return true;
    }

    void clear() {
        head_ = 0;
        tail_ = 0;
        count_ = 0;
    }

    bool isEmpty() const { return count_ == 0; }
    std::size_t size() const { return count_; }

private:
    HidAction buffer_[Capacity];
    std::size_t head_ = 0;
    std::size_t tail_ = 0;
    std::size_t count_ = 0;
};