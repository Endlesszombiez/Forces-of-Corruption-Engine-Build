// TextButtonComponentClass virtual methods (original names unknown except the
// class). Layouts are in leaf_dl.hpp.
#include <cstdint>

#include "core/hook.hpp"
#include "game/leaf/leaf_dl/leaf_dl.hpp"

namespace leaf_f {
// Recovered in leaf_f_records.cpp (0x1401f9470); its header does not declare it.
void Float4_From_Byte_Args(float* out, std::uint8_t a, std::uint8_t b, std::uint8_t c, std::uint8_t d);
}  // namespace leaf_f

namespace leaf_dl {

namespace {

// Vtable slot 41 of TextButtonComponentClass: (this, record, r8 flag, r9 flag).
using Slot41Fn = void (*)(void* self, void* record, std::uint8_t a, std::uint8_t b);

}  // namespace

// Slot 78. Returns the sub-object at +0x668 when the flag is non-zero,
// otherwise the one at +0x6b8. Returns addresses only.
void* TextButtonComponentClass_Get_Sub_Object(TextButtonComponentClass* self, std::uint8_t use_first) {
    if (use_first != 0) return self->Sub_668;
    return self->Sub_6b8;
}
REIMPL_REPLACE(0x14034ca00, leaf_dl::TextButtonComponentClass_Get_Sub_Object);
extern "C" void* Owned_Component_Method_14034ca00() noexcept { return reinterpret_cast<void*>(&leaf_dl::TextButtonComponentClass_Get_Sub_Object); }

// Slot 42. Calls the slot-41 method on the record at +0x608 when the pointer
// at +0x618 is set (r8 = 1, r9 = 1), then does the same for +0x628 and the
// pointer at +0x638 (r8 = 0, r9 = 1). The second call is a tail jump in the
// original, so its result is the result of this method.
void TextButtonComponentClass_Update_Pointer_Records(TextButtonComponentClass* self) {
    if (self->Pointer_618 != nullptr) {
        Virtual_Slot<Slot41Fn>(self, 41)(self, self->Record_608, std::uint8_t{1}, std::uint8_t{1});
    }
    if (self->Pointer_638 != nullptr) {
        Virtual_Slot<Slot41Fn>(self, 41)(self, self->Record_628, std::uint8_t{0}, std::uint8_t{1});
    }
}
REIMPL_REPLACE(0x140350c10, leaf_dl::TextButtonComponentClass_Update_Pointer_Records);
extern "C" void* Owned_Component_Method_140350c10() noexcept { return reinterpret_cast<void*>(&leaf_dl::TextButtonComponentClass_Update_Pointer_Records); }

// Slot 50. Stores the flag at +0x7dd, or zero when the owner's byte at +0x3e4
// has bit 1 clear. With no owner the flag is stored unchanged.
void TextButtonComponentClass_Set_Gated_Flag_7dd(TextButtonComponentClass* self, std::uint8_t flag) {
    bool gate = true;
    if (self->Owner_080 != nullptr) {
        gate = ((self->Owner_080->Flags_3e4 >> 1) & 1) != 0;
    }
    self->Flag_7dd = gate ? flag : std::uint8_t{0};
}
REIMPL_REPLACE(0x140354760, leaf_dl::TextButtonComponentClass_Set_Gated_Flag_7dd);
extern "C" void* Owned_Component_Method_140354760() noexcept { return reinterpret_cast<void*>(&leaf_dl::TextButtonComponentClass_Set_Gated_Flag_7dd); }

// Slot 4. Stores the same dword in thirteen fields. Their meaning is not
// identified, so they are named by offset.
void TextButtonComponentClass_Set_Value_Fields(TextButtonComponentClass* self, std::int32_t value) {
    self->Value_17c = value;
    self->Value_304 = value;
    self->Value_354 = value;
    self->Value_3a4 = value;
    self->Value_3f4 = value;
    self->Value_444 = value;
    self->Value_494 = value;
    self->Value_4e4 = value;
    self->Value_534 = value;
    self->Value_584 = value;
    self->Value_5d4 = value;
    self->Value_694 = value;
    self->Value_6e4 = value;
}
REIMPL_REPLACE(0x140354a00, leaf_dl::TextButtonComponentClass_Set_Value_Fields);
extern "C" void* Owned_Component_Method_140354a00() noexcept { return reinterpret_cast<void*>(&leaf_dl::TextButtonComponentClass_Set_Value_Fields); }

// Slot 37. Thunk: the Float4Block at +0x6d4 is the target when the sixth stack
// argument is zero, otherwise the one at +0x684. The first four bytes are
// passed on as rdx, r8, r9 and the fifth stack argument, and the callee
// (0x1401f9470, Float4_From_Byte_Args) writes four floats to the block.
void TextButtonComponentClass_Forward_Float4_Block(TextButtonComponentClass* self, std::uint8_t a,
                                                   std::uint8_t b, std::uint8_t c, std::uint8_t d,
                                                   std::uint8_t select_6d4) {
    Float4Block* block = (select_6d4 == 0) ? &self->Block_6d4 : &self->Block_684;
    leaf_f::Float4_From_Byte_Args(block->Values, a, b, c, d);
}
REIMPL_REPLACE(0x140354a60, leaf_dl::TextButtonComponentClass_Forward_Float4_Block);
extern "C" void* Owned_Component_Method_140354a60() noexcept { return reinterpret_cast<void*>(&leaf_dl::TextButtonComponentClass_Forward_Float4_Block); }

// Slot 97. Copies the float and dword of the pair. The flag selects the
// +0x7b4/+0x7b8 pair when non-zero, otherwise +0x7bc/+0x7c0.
void TextButtonComponentClass_Set_Float_Pair(TextButtonComponentClass* self, const FloatDwordPair* pair,
                                             std::uint8_t first_pair) {
    if (first_pair != 0) {
        self->Float_7b4 = pair->Value;
        self->Dword_7b8 = static_cast<std::int32_t>(pair->Dword);
    } else {
        self->Float_7bc = pair->Value;
        self->Dword_7c0 = static_cast<std::int32_t>(pair->Dword);
    }
}
REIMPL_REPLACE(0x140354af0, leaf_dl::TextButtonComponentClass_Set_Float_Pair);
extern "C" void* Owned_Component_Method_140354af0() noexcept { return reinterpret_cast<void*>(&leaf_dl::TextButtonComponentClass_Set_Float_Pair); }

// Slot 55. Stores the dword at +0x6ac when the flag is non-zero, otherwise at
// +0x6fc.
void TextButtonComponentClass_Set_Dword_By_Flag(TextButtonComponentClass* self, std::int32_t value,
                                                std::uint8_t first_field) {
    if (first_field != 0) {
        self->Value_6ac = value;
    } else {
        self->Value_6fc = value;
    }
}
REIMPL_REPLACE(0x140354b40, leaf_dl::TextButtonComponentClass_Set_Dword_By_Flag);
extern "C" void* Owned_Component_Method_140354b40() noexcept { return reinterpret_cast<void*>(&leaf_dl::TextButtonComponentClass_Set_Dword_By_Flag); }

}  // namespace leaf_dl
