#pragma once
// Leaf group hz: entry points for thunk targets that live in an anonymous
// namespace. Each one is defined by a single line at the end of its owning
// .cpp and forwards to the routine there.
#include <cstddef>
#include <cstdint>

namespace leaf {

// 0x140181c20: probe on the object stored in global 0x140a6fe30 (leaf_hp.cpp).
bool Global_Probe_Clear_Entry();
// 0x1401fe4a0: reference fix-up enqueue (foundation/reference_fixups.cpp).
std::int32_t Enqueue_Reference_Fixup_Entry(std::uint64_t destination, std::uint64_t saved,
                                           std::uint64_t auxiliary, std::uint32_t flags);
// 0x140281950: player record lookup; applies the +0x378 receiver adjustment.
bool Find_Record_Flag2C_HZ(void* self, void* type, const void* name, std::uint8_t* out);
// 0x1404c5d50: record lookup returning the +0x2c flag (leaf_eh/leaf_eh_objects.cpp).
bool Find_Record_Flag2C_Entry(void* self, std::uintptr_t key_a, std::uintptr_t key_b, std::uint8_t* out);
// 0x1404f2fb0: resets two sub-objects and two qwords (leaf_an/leaf_an.cpp).
void Reset_Two_Sub_Objects_Entry(void* self);
// 0x140340890: RefCountClass::Release on the subobject at +8 (non-virtual call).
std::uint32_t RefCount_Release_Hz(void* self);

}  // namespace leaf
