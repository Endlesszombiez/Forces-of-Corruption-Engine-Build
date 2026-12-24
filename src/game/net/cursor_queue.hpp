#pragma once
// Owned FIFO of saved bit-stream cursors. Matches DynamicVectorClass<int>'s
// 0x18-byte layout so existing packet layouts and process-heap cleanup agree.
#include <cstddef>
#include <cstdint>

class BitStreamCursorQueue {
public:
    BitStreamCursorQueue() noexcept = default;
    virtual ~BitStreamCursorQueue();
    BitStreamCursorQueue(const BitStreamCursorQueue&) = delete;
    BitStreamCursorQueue& operator=(const BitStreamCursorQueue&) = delete;

    void Append(std::int32_t position);
    std::int32_t Pop();  // Requires a saved cursor; restores the oldest one.
    void Clear() noexcept;
    int Count() const noexcept { return ActiveCount; }
    std::int32_t& operator[](int index) noexcept { return Vector[index]; }

    std::int32_t* Vector = nullptr;
    int ActiveCount = 0;
    int VectorMax : 31 = 0;
    int IsAllocated : 1 = -1;  // Process heap, including when freed by legacy code.
};
static_assert(sizeof(BitStreamCursorQueue) == 0x18);
static_assert(offsetof(BitStreamCursorQueue, Vector) == 8);
static_assert(offsetof(BitStreamCursorQueue, ActiveCount) == 0x10);
