#pragma once
#include <atomic>
#include <algorithm>
#include <windows.h>
#include <xmmintrin.h>

namespace engine::jobs {
// Jobs own no engine state. The caller retains input and destination until
// Join returns. Each index must write a disjoint result, independent of order.
inline constexpr unsigned Max_Workers = 4;

template<class Work>
class Ranges {
    const Work& work;
    const unsigned count, grain;
    const unsigned controls = _mm_getcsr();
    std::atomic<unsigned> next{};

    unsigned Run() noexcept {
        unsigned items = 0;
        for (;;) {
            const unsigned begin = next.fetch_add(grain, std::memory_order_relaxed);
            if (begin >= count) return items;
            const auto end = (std::min)(begin + grain, count);
            work(begin, end);
            items += end - begin;
        }
    }
    static void CALLBACK Dispatch(PTP_CALLBACK_INSTANCE, void* data, PTP_WORK) noexcept {
        auto& ranges = *static_cast<Ranges*>(data);
        const unsigned saved = _mm_getcsr();
        _mm_setcsr(ranges.controls);
        ranges.Run();
        _mm_setcsr(saved);
    }
public:
    Ranges(const Work& task, unsigned n, unsigned chunk) noexcept
        : work(task), count(n), grain(chunk) {
        static_assert(noexcept(work(0u, 0u)));
    }
    // Owner also consumes jobs. No dependency on the pool making progress.
    // Return the number of items actually processed on pool threads.
    unsigned Join(unsigned workers) noexcept {
        next.store(0, std::memory_order_relaxed);
        if (!workers || !grain || count / grain < 2 ||
            grain > (UINT_MAX - count) / (Max_Workers + 2) ||
            (controls & _MM_MASK_MASK) != _MM_MASK_MASK) {
            work(0, count);
            return 0;
        }
        auto* handle = CreateThreadpoolWork(Dispatch, this, nullptr);
        if (!handle) {
            work(0, count);
            return 0;
        }
        const unsigned limit = (std::min)({workers, Max_Workers, count / grain - 1});
        for (unsigned i = 0; i < limit; ++i) SubmitThreadpoolWork(handle);
        const auto owner_items = Run();
        WaitForThreadpoolWorkCallbacks(handle, TRUE);
        CloseThreadpoolWork(handle);
        return count - owner_items;
    }
};
}
