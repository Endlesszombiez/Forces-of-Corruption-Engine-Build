#include "game/net/cursor_queue.hpp"
#include <windows.h>
#include <algorithm>
#include <cstring>
#include <limits>
#include <new>
#include <stdexcept>

BitStreamCursorQueue::~BitStreamCursorQueue() { Clear(); }

void BitStreamCursorQueue::Clear() noexcept {
    if (Vector) {
        if (IsAllocated) HeapFree(GetProcessHeap(), 0, Vector);
        else ::operator delete(Vector);
    }
    Vector = nullptr;
    ActiveCount = 0;
    VectorMax = 0;
    IsAllocated = -1;
}

void BitStreamCursorQueue::Append(std::int32_t position) {
    if (ActiveCount >= VectorMax) {
        const int grow = std::max(VectorMax / 10, 10);
        // The capacity is a signed 31-bit field, not a full signed int.
        if (VectorMax > ((std::numeric_limits<int>::max)() >> 1) - grow)
            throw std::length_error("Saved cursor queue capacity exceeded");
        const int capacity = VectorMax + grow;
        const auto bytes = static_cast<std::size_t>(capacity) * sizeof(*Vector);
        void* fresh;
        if (Vector && IsAllocated) fresh = HeapReAlloc(GetProcessHeap(), 0, Vector, bytes);
        else fresh = HeapAlloc(GetProcessHeap(), 0, bytes);
        if (!fresh) throw std::bad_alloc();
        if (Vector && !IsAllocated) {
            std::memcpy(fresh, Vector, static_cast<std::size_t>(ActiveCount) * sizeof(*Vector));
            ::operator delete(Vector);
        }
        Vector = static_cast<std::int32_t*>(fresh);
        VectorMax = capacity;
        IsAllocated = -1;
    }
    Vector[ActiveCount++] = position;
}

std::int32_t BitStreamCursorQueue::Pop() {
    if (!ActiveCount) throw std::out_of_range("No saved bit-stream cursor");
    const auto result = Vector[0];
    --ActiveCount;
    std::memmove(Vector, Vector + 1, static_cast<std::size_t>(ActiveCount) * sizeof(*Vector));
    return result;
}
