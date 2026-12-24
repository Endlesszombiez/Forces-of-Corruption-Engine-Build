// Leaf group iu: small original routines from leaf_iu/ASSIGNMENT.txt that earlier
// workers skipped. Seven are recovered here. The other eighteen are constructors
// and destructors of ability and perceptual-evaluator classes whose vtables
// still have unregistered slots (see REPORT.txt).
#include "game/foundation/byte_memory.hpp"
#include <cstddef>
#include <cstdint>

#include "core/hook.hpp"
#include "game/leaf/leaf_ge/leaf_api_ge.hpp"
#include "game/leaf/leaf_iu/leaf_api_iu.hpp"
#include "game/statics/static_templates.hpp"

namespace {

// ---- 0x1406070e0 ------------------------------------------------------------
// Original name unknown. Resets an object that holds two game strings (the
// empty state: null data word, size 0, capacity 15) and zeroes six qwords, then
// returns self. Only the stores are reproduced; the object type is not known.
struct Text_Pair_Object_1406070e0 {
    statics::GameString Text_00;
    statics::GameString Text_20;
    std::uint8_t Pad_40[8];
    std::uint64_t Field_48;
    std::uint64_t Field_50;
    std::uint64_t Field_58;
    std::uint8_t Pad_60[0x48];
    std::uint64_t Field_a8;
    std::uint64_t Field_b0;
    std::uint64_t Field_b8;
};
static_assert(offsetof(Text_Pair_Object_1406070e0, Text_20) == 0x20);
static_assert(offsetof(Text_Pair_Object_1406070e0, Field_48) == 0x48);
static_assert(offsetof(Text_Pair_Object_1406070e0, Field_58) == 0x58);
static_assert(offsetof(Text_Pair_Object_1406070e0, Field_a8) == 0xa8);
static_assert(offsetof(Text_Pair_Object_1406070e0, Field_b8) == 0xb8);

void* Reset_Text_Pair_Object_1406070e0(void* self) {
    auto* object = static_cast<Text_Pair_Object_1406070e0*>(self);
    object->Text_00.Pointer = nullptr;
    object->Text_00.Size = 0;
    object->Text_00.Capacity = 0xf;
    object->Text_20.Pointer = nullptr;
    object->Text_20.Size = 0;
    object->Text_20.Capacity = 0xf;
    object->Field_48 = 0;
    object->Field_50 = 0;
    object->Field_58 = 0;
    object->Field_a8 = 0;
    object->Field_b0 = 0;
    object->Field_b8 = 0;
    return self;
}
REIMPL_REPLACE(0x1406070e0, Reset_Text_Pair_Object_1406070e0);

// ---- 0x14061d520 ------------------------------------------------------------
// Original name unknown. Float getter. self->+0x28 is an owner; the owner's
// +0xa8 sub object supplies a value at +0xe8 (returned when positive) and at +0xec
// (positive: scaled by 0x140372560). Otherwise the result is 0x140374310 when the
// dword at +0x48 is 0x10, else 0x140372560, both on the owner's +0x298 pointer.
// A null sub object gives 0.0f. The two scaled routines are tail calls in the
// original, so their results are the function's result.
struct Ratio_Sub_Object_14061d520 {
    std::uint8_t Pad_00[0x48];
    std::uint32_t Mode_48;
    std::uint8_t Pad_4c[0xe8 - 0x4c];
    float Value_e8;
    float Value_ec;
};
static_assert(offsetof(Ratio_Sub_Object_14061d520, Mode_48) == 0x48);
static_assert(offsetof(Ratio_Sub_Object_14061d520, Value_e8) == 0xe8);
static_assert(offsetof(Ratio_Sub_Object_14061d520, Value_ec) == 0xec);

struct Ratio_Owner_14061d520 {
    std::uint8_t Pad_00[0xa8];
    Ratio_Sub_Object_14061d520* Sub_a8;
    std::uint8_t Pad_b0[0x298 - 0xb0];
    void* Target_298;
};
static_assert(offsetof(Ratio_Owner_14061d520, Sub_a8) == 0xa8);
static_assert(offsetof(Ratio_Owner_14061d520, Target_298) == 0x298);

struct Ratio_Holder_14061d520 {
    std::uint8_t Pad_00[0x28];
    Ratio_Owner_14061d520* Owner_28;
};
static_assert(offsetof(Ratio_Holder_14061d520, Owner_28) == 0x28);

float Ratio_Or_Scaled_Target_14061d520(void* self) {
    Ratio_Owner_14061d520* owner = static_cast<Ratio_Holder_14061d520*>(self)->Owner_28;
    Ratio_Sub_Object_14061d520* sub = owner->Sub_a8;
    if (sub == nullptr) return 0.0f;
    // ja tests are false for NaN, as in the original comiss/ja sequence.
    if (sub->Value_e8 > 0.0f) return sub->Value_e8;
    if (sub->Value_ec > 0.0f) return leaf::Scaled_Field_38C_By_Mode(owner->Target_298);
    if (sub->Mode_48 == 0x10) return leaf::Positive_Value_3b0_Or_Scaled_38C_Entry(owner->Target_298);
    return leaf::Scaled_Field_38C_By_Mode(owner->Target_298);
}
REIMPL_REPLACE(0x14061d520, Ratio_Or_Scaled_Target_14061d520);

// ---- 0x14065e440 ------------------------------------------------------------
// Original name unknown. self->+0x98 is a counted object; when it is null the
// function returns false and writes nothing. Otherwise it stores the double of
// 0x140372400(object->+0x298, object) (a value capped at 5) into *out and
// returns true. The second argument (rdx) is overwritten before it is read.
struct Capped_Count_Object_14065e440 {
    std::uint8_t Pad_000[0x298];
    void* Owner_298;
};
static_assert(offsetof(Capped_Count_Object_14065e440, Owner_298) == 0x298);

struct Capped_Count_Holder_14065e440 {
    std::uint8_t Pad_00[0x98];
    Capped_Count_Object_14065e440* Object_98;
};
static_assert(offsetof(Capped_Count_Holder_14065e440, Object_98) == 0x98);

bool Store_Capped_Count_As_Double(void* self, void* /*unused rdx*/, double* out) {
    Capped_Count_Object_14065e440* object =
        static_cast<Capped_Count_Holder_14065e440*>(self)->Object_98;
    if (object == nullptr) return false;
    const std::uint32_t capped =
        leaf::Capped_Value_92c_Or_Delegate_Entry(object->Owner_298, object);
    *out = static_cast<double>(capped);
    return true;
}
REIMPL_REPLACE(0x14065e440, Store_Capped_Count_As_Double);

// ---- 0x1406be2f0 ------------------------------------------------------------
// Original name unknown. Copies the bytes from first up to last to out with
// memmove (0x14076bd80) and returns out + (last - first).
void* Copy_Byte_Range_To(void* first, void* last, void* out) {
    const std::uintptr_t size =
        reinterpret_cast<std::uintptr_t>(last) - reinterpret_cast<std::uintptr_t>(first);
    foundation::Move_Bytes( out, first, size);
    return reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(out) + size);
}
REIMPL_REPLACE(0x1406be2f0, Copy_Byte_Range_To);

// ---- 0x1406c60e0 ------------------------------------------------------------
// Original name unknown. Copies the bytes from first up to last to out with
// memmove, then returns out + count * 4 where count = (last - first) >> 2 (signed).
// The first argument (rcx) is overwritten before it is read.
void* Copy_Dword_Range_To(void* /*unused rcx*/, void* first, void* last, void* out) {
    const std::intptr_t size = static_cast<std::intptr_t>(
        reinterpret_cast<std::uintptr_t>(last) - reinterpret_cast<std::uintptr_t>(first));
    foundation::Move_Bytes( out, first, static_cast<std::uintptr_t>(size));
    const std::intptr_t count = size >> 2;
    return reinterpret_cast<void*>(
        reinterpret_cast<std::uintptr_t>(out) + static_cast<std::uintptr_t>(count * 4));
}
REIMPL_REPLACE(0x1406c60e0, Copy_Dword_Range_To);

// ---- 0x1406c6120 ------------------------------------------------------------
// Original name unknown. As 0x1406c60e0 with 8-byte elements: copies the bytes
// from first up to last to out with memmove, then returns out + count * 8 where
// count = (last - first) >> 3 (signed). The first argument (rcx) is unused.
void* Copy_Qword_Range_To(void* /*unused rcx*/, void* first, void* last, void* out) {
    const std::intptr_t size = static_cast<std::intptr_t>(
        reinterpret_cast<std::uintptr_t>(last) - reinterpret_cast<std::uintptr_t>(first));
    foundation::Move_Bytes( out, first, static_cast<std::uintptr_t>(size));
    const std::intptr_t count = size >> 3;
    return reinterpret_cast<void*>(
        reinterpret_cast<std::uintptr_t>(out) + static_cast<std::uintptr_t>(count * 8));
}
REIMPL_REPLACE(0x1406c6120, Copy_Qword_Range_To);

// ---- 0x140732cc0 ------------------------------------------------------------
// Original name unknown. self->+0x98 is a counted object for 0x140396560. When it
// is null, the function stores a zero qword into *out and returns false. Otherwise
// it stores the double of 0x140396560(object) into *out and returns true. The
// second argument (rdx) is passed through untouched to the callee, which
// overwrites it before reading it, so it is not a parameter here.
struct Clamped_Ratio_Holder_140732cc0 {
    std::uint8_t Pad_00[0x98];
    void* Object_98;
};
static_assert(offsetof(Clamped_Ratio_Holder_140732cc0, Object_98) == 0x98);

bool Store_Clamped_Ratio_As_Double(void* self, void* /*unused rdx*/, double* out) {
    void* object = static_cast<Clamped_Ratio_Holder_140732cc0*>(self)->Object_98;
    if (object == nullptr) {
        // The original stores rcx (null) as a qword; 0.0 has the same bit pattern.
        *out = 0.0;
        return false;
    }
    const float ratio = leaf::Clamped_Ratio_Of_Ref298_Entry(object);
    *out = static_cast<double>(ratio);
    return true;
}
REIMPL_REPLACE(0x140732cc0, Store_Clamped_Ratio_As_Double);

}  // namespace
namespace leaf {bool Tactical_Unit_Clamped_IU(void* p,void* in,double* out){return ::Store_Clamped_Ratio_As_Double(p,in,out);}}

// Native planet evaluator callback ABI adapters.
namespace engine::ai {
bool Planet_Callback_65e440(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(::Store_Capped_Count_As_Double(self,context,const_cast<double*>(output)))!=0;}
}
