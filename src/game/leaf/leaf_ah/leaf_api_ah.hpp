#pragma once
// Leaf routines in group leaf_ah that other recovered code calls directly.
// Original names are unknown for both.
#include <cstdint>

namespace leaf {

// Returns self->Int_60 - self->Int_64 when both are non-zero, otherwise 0.
std::int32_t Remaining_Count_60_64(void* self);  // 0x14023d040

// Returns 0 when the byte 0x14013ed10 reports is set, otherwise the result of
// the routine at 0x14013f420 (a byte-valued getter with no arguments).
std::uint8_t Check_Byte_Or_Forward();  // 0x14025de50

std::int64_t Init_Perf_Counter_Globals();  // 0x140222e20

}  // namespace leaf

namespace leaf {
void Resume_Ready_Samples(void* self); // 0x140228680
}
namespace leaf {
void Call_Pending_Handles(void* self); // 0x14022a1c0
}

namespace leaf { void Feed_Global_Wide_Text_AH(void* self); }

namespace leaf {std::uint16_t* IME_Buffer_Element_AH(void*,std::int32_t);void Erase_IME_Selection_AH(void*);}
