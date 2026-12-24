#include "game/audio/audio_constants.hpp"
#include "game/audio/sfx_manager.hpp"
// Leaf group ib: small original routines with no direct callers (callback round,
// see CALLBACK_ROUND.txt). The original names are unknown; the name describes what
// the routine does. Routines reached only through dialog callbacks with unconfirmed
// return widths, folded vtable templates, or unidentified callees are listed in
// REPORT.txt and not written here.

#include "core/hook.hpp"

#include <cstdint>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"

namespace {

// Import-slot function types, called through the game's IAT slots (as in leaf_am).
using Get_Process_Heap_Fn = void* (*)();
using Heap_Free_Fn = std::int32_t (*)(void*, std::uint32_t, void*);

// ---- 0x1400f0de0 ------------------------------------------------------------
// Original name unknown. Releases the cached buffer at 0x140a11db0 and returns
// true. With the count at 0x140a11db8 zero (cache never set up), it instead calls
// 0x1402d5290 on the object at 0x140b27e60 with the qword at 0x140b301c8 and a
// float 0.0 in xmm2 (third argument position; r8 is not set by the original and
// is not passed), r9 = 0 and a zero dword in the fifth argument slot, then returns
// false and ignores the callee's result. When the buffer is non-null, it is freed
// with operator delete (0x140769c94) when the flags dword at 0x140a11dbc has bit
// 31 clear, or with HeapFree on the process heap otherwise; the flags keep only
// bit 31, the buffer pointer and count are cleared. Finally the dword at
// 0x140a62214 is copied to 0x140a62218 (on both the buffer and the no-buffer
// path). Same release pattern as Free_Member_List in gravity_control_field.
bool Release_Cached_Buffer() {
    if (*reimpl::at<std::int32_t>(0x140a11db8) == 0) {
        leaf::Play_SFX_XT(audio::Primary_Sound_Manager_Field<std::uint8_t,0x0>(),
                           *audio::Audio_Constants_Field<void*,0x68>(), 0.0f, std::uintptr_t{0},
                           std::uint32_t{0});
        return false;
    }
    void* buffer = *reimpl::at<void*>(0x140a11db0);
    if (buffer != nullptr) {
        std::uint32_t* flags = reimpl::at<std::uint32_t>(0x140a11dbc);
        if ((*flags & 0x80000000u) == 0) {
            reimpl::call<void>(0x140769c94, buffer);
        } else {
            void* heap = (*reimpl::at<Get_Process_Heap_Fn>(reimpl::Import::KERNEL32_GetProcessHeap))();
            (*reimpl::at<Heap_Free_Fn>(reimpl::Import::KERNEL32_HeapFree))(heap, 0u, buffer);
        }
        *flags &= 0x80000000u;
        *reimpl::at<void*>(0x140a11db0) = nullptr;
        *reimpl::at<std::int32_t>(0x140a11db8) = 0;
    }
    *reimpl::at<std::uint32_t>(0x140a62218) = *reimpl::at<std::uint32_t>(0x140a62214);
    return true;
}
REIMPL_REPLACE(0x1400f0de0, Release_Cached_Buffer);

}  // namespace
