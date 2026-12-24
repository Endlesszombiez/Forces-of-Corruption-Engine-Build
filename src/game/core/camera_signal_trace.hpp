#include "game/camera/motion_runtime.hpp"
#pragma once
// Opt-in selected-window observations, not complete listener lifetime history.
// Explicit signals 0/10/25 only; implicit unlink and preselection mutations are absent.
#include "core/hook.hpp"
#include <windows.h>
#include <cstddef>
#include <cstdint>

namespace camera_signal_trace {
struct Context {
    void* Generator = nullptr;
    void* Selected = nullptr;
    std::uint32_t StoredId = 0;
    std::uint32_t Signal = 0;
    std::uint64_t Sequence = 0;
    bool Matched = false;
};
inline bool Enabled() noexcept {
    static const bool enabled = [] {
        const DWORD saved = GetLastError();
        wchar_t value[2]{};
        const bool result = GetEnvironmentVariableW(L"REIMPL_CAMERA_LIFETIME_TRACE", value, 2) == 1 && value[0] == L'1';
        SetLastError(saved);
        return result;
    }();
    return enabled;
}
inline Context Capture(void* generator, std::uint32_t signal) noexcept {
    const DWORD saved = GetLastError();
    Context context;
    context.Generator = generator;
    context.Signal = signal;
    if (Enabled() && (signal == 0 || signal == 10 || signal == 25)) {
        struct Selection { void* Object; std::uint32_t Id; } selection{};
        static_assert(offsetof(Selection, Id) == 8);
        constexpr SIZE_T bytes = offsetof(Selection, Id) + sizeof(selection.Id);
        SIZE_T read = 0;
        // Only the fixed camera selection fields are read; no victim/listener dereference.
        if (ReadProcessMemory(GetCurrentProcess(), engine::camera::Motion_Field<void,0x360>(), &selection, bytes, &read) && read == bytes) {
            context.Selected = selection.Object;
            context.StoredId = selection.Id;
            context.Matched = selection.Object && reinterpret_cast<std::uintptr_t>(generator) ==
                reinterpret_cast<std::uintptr_t>(selection.Object) + std::uintptr_t{0x38};
            if (context.Matched) {
                static thread_local std::uint64_t sequence = 0;
                context.Sequence = ++sequence;
            }
        }
    }
    SetLastError(saved);
    return context;
}
inline void Write(const Context& context, const char* phase, void* listener = nullptr,
                  void* record = nullptr, std::uintptr_t result = 0, std::uintptr_t data = 0) noexcept {
    const DWORD saved = GetLastError();
    if (context.Matched) {
        // All pointer values are opaque. A returned detach node can already be freed.
        reimpl::log("camera selected signal: phase=%s generator=%p signal=%u selected=%p stored_id=%u sequence=%llu listener=%p record=%p result=%llu data=%p thread=%lu",
                    phase, context.Generator, context.Signal, context.Selected, context.StoredId,
                    static_cast<unsigned long long>(context.Sequence), listener, record,
                    static_cast<unsigned long long>(result), reinterpret_cast<void*>(data), GetCurrentThreadId());
    }
    SetLastError(saved);
}
}  // namespace camera_signal_trace
