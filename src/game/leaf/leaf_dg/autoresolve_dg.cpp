#include "game/config/game_constants.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "core/hook.hpp"
#include <bit>
#include <cstddef>
#include <cstdint>

namespace leaf_dg {
namespace {

// One element of the two-entry child table at +0x80 (0xb8 bytes each).
struct AutoResolveRow {
    std::int32_t Id;
    std::uint8_t Unknown04[0xc];
    void* Pointer10;
    std::uint8_t Unknown18[0x8];
    void* Pointer20;
    std::uint8_t Unknown28[0x30];
    void** Begin58;   // pointer vector: begin
    void** End60;     // pointer vector: end (count = (end - begin) >> 3)
    std::uint8_t Unknown68[0x20];
    std::uint64_t Key88, Key90, Key98, KeyA0, KeyA8, KeyB0;
};
static_assert(offsetof(AutoResolveRow, Pointer10) == 0x10);
static_assert(offsetof(AutoResolveRow, Pointer20) == 0x20);
static_assert(offsetof(AutoResolveRow, Begin58) == 0x58);
static_assert(offsetof(AutoResolveRow, End60) == 0x60);
static_assert(offsetof(AutoResolveRow, Key88) == 0x88);
static_assert(offsetof(AutoResolveRow, KeyB0) == 0xb0);
static_assert(sizeof(AutoResolveRow) == 0xb8);

// One element of the array that starts at +0x1f8 (0x20 bytes each).
struct AutoResolveEntry { std::uint8_t Unknown00[0x20]; };
static_assert(sizeof(AutoResolveEntry) == 0x20);

struct AutoResolveClass {
    std::uint8_t Unknown00[0x9]; std::uint8_t Flag9;
    std::uint8_t FlagA;
    std::uint8_t Unknown0b[0x1]; std::int32_t Field0c;
    std::int32_t Field10;
    std::uint8_t Unknown14[0x4]; std::int32_t IndexA;   // +0x18
    std::int32_t IndexB;                                 // +0x1c
    std::uint8_t Unknown20[0x18]; std::int32_t Field38;
    std::uint8_t Unknown3c[0x44];
    AutoResolveRow Rows[2];                              // +0x80
    std::uint8_t Unknown1f0[0x8];
    AutoResolveEntry FirstEntry;                         // +0x1f8
};
static_assert(offsetof(AutoResolveClass, Flag9) == 0x9);
static_assert(offsetof(AutoResolveClass, FlagA) == 0xa);
static_assert(offsetof(AutoResolveClass, Field0c) == 0xc);
static_assert(offsetof(AutoResolveClass, Field10) == 0x10);
static_assert(offsetof(AutoResolveClass, IndexA) == 0x18);
static_assert(offsetof(AutoResolveClass, IndexB) == 0x1c);
static_assert(offsetof(AutoResolveClass, Field38) == 0x38);
static_assert(offsetof(AutoResolveClass, Rows) == 0x80);
static_assert(offsetof(AutoResolveClass, FirstEntry) == 0x1f8);

// Slot 30. Address of entry `index` in the 0x20-byte array at +0x1f8 (no bounds check).
AutoResolveEntry* AutoResolveClass_Get_Entry(AutoResolveClass* self, std::int32_t index) {
    return &self->FirstEntry + static_cast<std::ptrdiff_t>(index);
}
REIMPL_REPLACE(0x140491370, AutoResolveClass_Get_Entry);

// Slot 20. Returns 1 - min((elapsed / duration) / (scale), 1.0f), where elapsed
// is the global int at 0x140b0a320 minus this->+0x38 (wrapping 32-bit), duration
// is the global int at 0x140b0a340, and scale is the float global at
// 0x140b16d94 times 0.6666f (0x3f2aa64c).
float AutoResolveClass_Get_Remaining_Fraction(AutoResolveClass* self) {
    const std::uint32_t elapsed_bits =
        static_cast<std::uint32_t>(*engine::simulation::Synchronizer_Field<std::int32_t,0x0>()) -
        static_cast<std::uint32_t>(self->Field38);
    const std::int32_t elapsed = static_cast<std::int32_t>(elapsed_bits);
    const float duration = static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
    const float scale = *engine::config::Game_Constants_Field<float,0x1594>() * std::bit_cast<float>(0x3f2aa64cu);
    float fraction = static_cast<float>(elapsed) / duration;
    fraction = fraction / scale;
    const float one = std::bit_cast<float>(0x3f800000u);
    const float clamped = fraction < one ? fraction : one;  // minss(fraction, 1.0f)
    return one - clamped;
}
REIMPL_REPLACE(0x14060c600, AutoResolveClass_Get_Remaining_Fraction);

// Slot 15. Finds the row whose Id equals `id` (rows 0 and 1), then returns
// element `index` of that row's pointer vector, or null when the index is at
// or beyond the count. The count is the byte difference shifted right by 3
// (arithmetic), and the index is compared unsigned.
void* AutoResolveClass_Find_Child_By_Id(AutoResolveClass* self, std::int32_t id, std::uint32_t index) {
    AutoResolveRow* row = nullptr;
    for (std::size_t i = 0; i < 2; ++i) {
        if (self->Rows[i].Id == id) {
            row = &self->Rows[i];
            break;
        }
    }
    if (row == nullptr) {
        return nullptr;
    }
    const std::int64_t bytes = static_cast<std::int64_t>(reinterpret_cast<std::intptr_t>(row->End60)) -
                               static_cast<std::int64_t>(reinterpret_cast<std::intptr_t>(row->Begin58));
    const std::int64_t count = bytes >> 3;
    if (static_cast<std::uint64_t>(index) >= static_cast<std::uint64_t>(count)) {
        return nullptr;
    }
    return row->Begin58[index];
}
REIMPL_REPLACE(0x14060c660, AutoResolveClass_Find_Child_By_Id);

// Slot 25. Returns Rows[1].Id when Rows[0].Id equals the Field0c, otherwise
// Rows[0].Id (the not-equal branch returns the value already in eax).
std::int32_t AutoResolveClass_Get_Other_Row_Id(AutoResolveClass* self) {
    if (self->Rows[0].Id == self->Field0c) {
        return self->Rows[1].Id;
    }
    return self->Rows[0].Id;
}
REIMPL_REPLACE(0x14060c6f0, AutoResolveClass_Get_Other_Row_Id);

// Slot 5. Status-returning setter: 0x80670003 when Flag9 is clear, 0x8067000a
// when FlagA is already set; otherwise sets FlagA, stores the value and returns 0.
std::uint32_t AutoResolveClass_Arm_Once(AutoResolveClass* self, std::int32_t value) {
    if (self->Flag9 == 0) {
        return 0x80670003u;
    }
    if (self->FlagA != 0) {
        return 0x8067000au;
    }
    self->FlagA = 1;
    self->Field10 = value;
    return 0;
}
REIMPL_REPLACE(0x14060cf00, AutoResolveClass_Arm_Once);

// Slots 16, 17, 18. Each compares the argument against one pair of qwords in
// both rows: (Key98, KeyA0), (Key88, Key90) and (KeyA8, KeyB0) respectively.
// The first matching row returns true.
bool AutoResolveClass_Has_Key_98_A0(AutoResolveClass* self, std::uint64_t key) {
    for (std::size_t i = 0; i < 2; ++i) {
        if (self->Rows[i].Key98 == key || self->Rows[i].KeyA0 == key) {
            return true;
        }
    }
    return false;
}
REIMPL_REPLACE(0x14060dcc0, AutoResolveClass_Has_Key_98_A0);

bool AutoResolveClass_Has_Key_88_90(AutoResolveClass* self, std::uint64_t key) {
    for (std::size_t i = 0; i < 2; ++i) {
        if (self->Rows[i].Key88 == key || self->Rows[i].Key90 == key) {
            return true;
        }
    }
    return false;
}
REIMPL_REPLACE(0x14060dcf0, AutoResolveClass_Has_Key_88_90);

bool AutoResolveClass_Has_Key_A8_B0(AutoResolveClass* self, std::uint64_t key) {
    for (std::size_t i = 0; i < 2; ++i) {
        if (self->Rows[i].KeyA8 == key || self->Rows[i].KeyB0 == key) {
            return true;
        }
    }
    return false;
}
REIMPL_REPLACE(0x14060dd20, AutoResolveClass_Has_Key_A8_B0);

// Slot 22. Pointer at +0x20 of the row selected by IndexA; null when IndexA is -1.
// The index is not bounds-checked against the two rows (the original is not).
void* AutoResolveClass_Get_Row_Pointer_A(AutoResolveClass* self) {
    if (self->IndexA == -1) {
        return nullptr;
    }
    AutoResolveRow* rows = self->Rows;
    return rows[static_cast<std::ptrdiff_t>(self->IndexA)].Pointer20;
}
REIMPL_REPLACE(0x14060dd50, AutoResolveClass_Get_Row_Pointer_A);

// Slot 23. Pointer at +0x10 of the row selected by IndexB; null when IndexB is -1.
void* AutoResolveClass_Get_Row_Pointer_B(AutoResolveClass* self) {
    if (self->IndexB == -1) {
        return nullptr;
    }
    AutoResolveRow* rows = self->Rows;
    return rows[static_cast<std::ptrdiff_t>(self->IndexB)].Pointer10;
}
REIMPL_REPLACE(0x14060dd70, AutoResolveClass_Get_Row_Pointer_B);

}  // namespace
}  // namespace leaf_dg
