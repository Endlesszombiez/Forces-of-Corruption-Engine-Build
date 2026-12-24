// Leaf group fp: performance-counter and timeGetTime stamps, Miles sample and
// stream slots, and Winsock socket close. Original names are unknown for all of
// them; the names describe what each routine does.

#include "game/timing/clock.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_ah/leaf_api_ah.hpp"

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace leaf_fp {
namespace {

void Zero_Bytes(std::uint8_t* bytes, std::size_t count) {
    std::memset(bytes, 0, count);
}

// ---- Miles sample slots ----------------------------------------------------
struct Sample_Slot {                 // 0x40 bytes
    std::uintptr_t Sample_00;        // HSAMPLE; ended but left as it was
    std::uint16_t Word_08;
    std::uint8_t Byte_0a;
    std::uint8_t Unknown0b;
    std::uint8_t Zeroed_0c[0x08];
    std::uint8_t Zeroed_14[0x08];
    std::uint8_t Zeroed_1c[0x08];
    std::uint8_t Zeroed_24[0x08];
    std::uint8_t Byte_2c;
    std::uint8_t Unknown2d[0x03];
    std::uint32_t Dword_30;
    void* Pointer_38;                // operator delete'd when set
};
static_assert(sizeof(Sample_Slot) == 0x40);
static_assert(offsetof(Sample_Slot, Word_08) == 0x08);
static_assert(offsetof(Sample_Slot, Zeroed_0c) == 0x0c);
static_assert(offsetof(Sample_Slot, Byte_2c) == 0x2c);
static_assert(offsetof(Sample_Slot, Dword_30) == 0x30);
static_assert(offsetof(Sample_Slot, Pointer_38) == 0x38);

struct Sample_Slot_Owner {
    std::uint8_t Unknown00[0x28];
    Sample_Slot Slots_28[16];
};
static_assert(offsetof(Sample_Slot_Owner, Slots_28) == 0x28);

using AilEndSampleFn = void (*)(std::uintptr_t);

// ---- 0x140228500 -----------------------------------------------------------
// Original name unknown. For each of the 16 slots at +0x28: AIL_end_sample on
// the sample handle (kept), operator delete on the pointer at +0x38 when set,
// then zeroes the other fields. The original's final store writes the handle
// back unchanged, so it is not repeated here.
void Clear_Sample_Slots(void* self) {
    auto* owner = static_cast<Sample_Slot_Owner*>(self);
    for (Sample_Slot& slot : owner->Slots_28) {
        (*reimpl::at<AilEndSampleFn>(reimpl::Import::mss64_AIL_end_sample))(slot.Sample_00);
        if (slot.Pointer_38 != nullptr) {
            reimpl::call<void>(0x140769c94, slot.Pointer_38);
        }
        slot.Word_08 = 0;
        slot.Byte_0a = 0;
        Zero_Bytes(slot.Zeroed_0c, sizeof slot.Zeroed_0c);
        Zero_Bytes(slot.Zeroed_14, sizeof slot.Zeroed_14);
        Zero_Bytes(slot.Zeroed_1c, sizeof slot.Zeroed_1c);
        Zero_Bytes(slot.Zeroed_24, sizeof slot.Zeroed_24);
        slot.Byte_2c = 0;
        slot.Dword_30 = 0;
        slot.Pointer_38 = nullptr;
    }
}

// ---- 0x140227690 -----------------------------------------------------------
// Original name unknown. Closes the socket at +0x10 when it is not
// INVALID_SOCKET and marks it invalid. The Winsock user count at 0x140a7e308 is
// decremented, and on the last user WSACleanup runs; its result is the
// function's result (tail jump). Otherwise the closesocket result is returned.
// A closed socket returns 0; the original returns the entry value of rax there,
// which cannot be reproduced. The only caller (0x140227410) calls it as a
// statement.
struct Socket_Owner {
    std::uint8_t Unknown00[0x10];
    std::uintptr_t Socket_10;
};
static_assert(offsetof(Socket_Owner, Socket_10) == 0x10);

using ClosesocketFn = std::int32_t (*)(std::uintptr_t);
using WsaCleanupFn = std::int32_t (*)();

constexpr std::uintptr_t kInvalidSocket = ~std::uintptr_t{0};



}  // namespace
}  // namespace leaf_fp

REIMPL_REPLACE(0x140228500, leaf_fp::Clear_Sample_Slots);
