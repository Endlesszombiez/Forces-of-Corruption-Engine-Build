#include "game/ui/tooltip.hpp"
#include "game/foundation/hardpoint_types.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/foundation/string_case.hpp"
#include "game/datapack/dp_f/locomotor_data_pack.hpp"
// Leaf group as: small original routines called from many places. Each struct
// below declares only the fields the disassembly touches, at the offsets the
// original uses. Original names are unknown unless noted. Routines that could
// not be reproduced exactly are listed in the group report, not written here.
#include <cstddef>
#include <cstdint>

#include "core/hook.hpp"
#include "game/leaf/leaf_as/leaf_api_as.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_qm/leaf_api_qm.hpp"
#include "game/leaf/leaf_rj/leaf_api_rj.hpp"

namespace {

// ---- import and global types ------------------------------------------------

using GetProcessHeapFn = void* (*)();
using HeapFreeFn = std::int32_t (*)(void* heap, std::uint32_t flags, void* memory);

// ---- layouts ----------------------------------------------------------------

// 52-byte element (0x34) of a vector addressed by Elem34Vector. Original name
// unknown.
struct Elem34 {
    std::uint32_t Head_0[3];
    std::uint32_t Mid_c[3];
    std::uint8_t Pad18[0x14];
    std::int32_t Int_2c;
    float Float_30;
};
static_assert(sizeof(Elem34) == 0x34);
static_assert(offsetof(Elem34, Mid_c) == 0xc);
static_assert(offsetof(Elem34, Int_2c) == 0x2c);
static_assert(offsetof(Elem34, Float_30) == 0x30);

// Begin/end pointers of a vector of Elem34 (no capacity field is read).
struct Elem34Vector {
    Elem34* Begin_0;
    Elem34* End_8;
};
static_assert(offsetof(Elem34Vector, End_8) == 0x8);

// Owner whose Elem34Vector sits at +0x18, with a counter at +0x60.
struct Owner34Index {
    std::uint8_t Pad0[0x18];
    Elem34Vector Vec_18;
    std::uint8_t Pad28[0x38];
    std::int32_t Index_60;
};
static_assert(offsetof(Owner34Index, Vec_18) == 0x18);
static_assert(offsetof(Owner34Index, Index_60) == 0x60);

// 112-byte element (0x70) with an int key at +0x4c.
struct Elem70 {
    std::uint8_t Pad0[0x4c];
    std::int32_t Key_4c;
    std::uint8_t Pad50[0x20];
};
static_assert(sizeof(Elem70) == 0x70);
static_assert(offsetof(Elem70, Key_4c) == 0x4c);

// Owner of a vector of Elem70 at +0x138/+0x140 and a 32-bit value at +0x288.
struct Owner70Vector {
    std::uint8_t Pad0[0x138];
    Elem70* Begin_138;
    Elem70* End_140;
    std::uint8_t Pad148[0x140];
    std::uint32_t Value_288;
};
static_assert(offsetof(Owner70Vector, Begin_138) == 0x138);
static_assert(offsetof(Owner70Vector, End_140) == 0x140);
static_assert(offsetof(Owner70Vector, Value_288) == 0x288);

// Scaled timer: two flag bytes at +0xd0/+0xd1 and an int at +0xd4.
struct ScaledTimer {
    std::uint8_t Pad0[0xd0];
    std::uint8_t Flag_d0;
    std::uint8_t Flag_d1;
    std::uint8_t Pad_d2[2];
    std::int32_t Value_d4;
};
static_assert(offsetof(ScaledTimer, Flag_d0) == 0xd0);
static_assert(offsetof(ScaledTimer, Flag_d1) == 0xd1);
static_assert(offsetof(ScaledTimer, Value_d4) == 0xd4);

// Global chain behind 0x140b15418: root -> +0x18 subsystem -> +0x20 source,
// and the source's int at +0x10.
struct TimeSource {
    std::uint8_t Pad0[0x10];
    std::int32_t Value_10;
};
struct TimeSubsystem {
    std::uint8_t Pad0[0x20];
    TimeSource* Source_20;
};
struct TimeRoot {
    std::uint8_t Pad0[0x18];
    TimeSubsystem* Sub_18;
};
static_assert(offsetof(TimeSource, Value_10) == 0x10);
static_assert(offsetof(TimeSubsystem, Source_20) == 0x20);
static_assert(offsetof(TimeRoot, Sub_18) == 0x18);

// Object with a flag byte at +0x260 and a dword at +0x264.
struct FlagObject260 {
    std::uint8_t Pad0[0x260];
    std::uint8_t Flag_260;
    std::uint8_t Pad261[3];
    std::uint32_t Value_264;
};
static_assert(offsetof(FlagObject260, Flag_260) == 0x260);
static_assert(offsetof(FlagObject260, Value_264) == 0x264);

// Sub object of the clamp owner: float at +0xf8.
struct Sub_F8 {
    std::uint8_t Pad0[0xf8];
    float Value_f8;
};
static_assert(offsetof(Sub_F8, Value_f8) == 0xf8);

// Owner with an id at +0x50, a sub object pointer at +0xf0, a reference at
// +0x298 and a flag byte at +0x3a0.
struct ClampOwner {
    std::uint8_t Pad0[0x50];
    std::int32_t Id_50;
    std::uint8_t Pad54[0xf0 - 0x54];
    Sub_F8* Sub_f0;
    std::uint8_t Padf8[0x298 - 0xf8];
    void* Ref_298;
    std::uint8_t Pad2a0[0x3a0 - 0x2a0];
    std::uint8_t Flags_3a0;
};
static_assert(offsetof(ClampOwner, Id_50) == 0x50);
static_assert(offsetof(ClampOwner, Sub_f0) == 0xf0);
static_assert(offsetof(ClampOwner, Ref_298) == 0x298);
static_assert(offsetof(ClampOwner, Flags_3a0) == 0x3a0);

// Object with a map-like container at +0x208 and an int key at +0x11c.
struct KeyedOwner {
    std::uint8_t Pad0[0x11c];
    std::int32_t Key_11c;
};
static_assert(offsetof(KeyedOwner, Key_11c) == 0x11c);

struct KeyedContainerOwner {
    std::uint8_t Pad0[0x208];
    std::uint8_t Container_208;  // address used as the container argument
};
static_assert(offsetof(KeyedContainerOwner, Container_208) == 0x208);

// Counters of a keyed entry at +0x14 and +0x18.
struct KeyedCounter {
    std::uint8_t Pad0[0x14];
    std::int32_t Count_14;
    std::int32_t Count_18;
};
static_assert(offsetof(KeyedCounter, Count_14) == 0x14);
static_assert(offsetof(KeyedCounter, Count_18) == 0x18);

// Object with a pointer at +0x28 to a holder whose +0x1a0 pointer leads to a
// float at +0xc.
struct InnerFloat {
    std::uint8_t Pad0[0xc];
    float Value_c;
};
struct Holder1a0 {
    std::uint8_t Pad0[0x1a0];
    InnerFloat* Inner_1a0;
};
struct Owner28 {
    std::uint8_t Pad0[0x28];
    Holder1a0* Holder_28;
};
static_assert(offsetof(Holder1a0, Inner_1a0) == 0x1a0);
static_assert(offsetof(Owner28, Holder_28) == 0x28);

// Small buffer: pointer at +0 (to the inline storage at +8 or a heap block),
// inline storage at +8 and a word at +0x28. Original name unknown.
struct InlineBuffer30 {
    void* Data_0;
    std::uint8_t Inline_8[0x20];
    std::uint16_t Limit_28;
    std::uint8_t Pad2a[6];
};
static_assert(sizeof(InlineBuffer30) == 0x30);
static_assert(offsetof(InlineBuffer30, Limit_28) == 0x28);

// Source object with an int at +0x50.
struct Src50 {
    std::uint8_t Pad0[0x50];
    std::int32_t Value_50;
};
static_assert(offsetof(Src50, Value_50) == 0x50);

// Destination with a dword at +0x48, three dwords at +0x4c and a float at +0x58.
struct TripleSlot {
    std::uint8_t Pad0[0x48];
    std::uint32_t Copy_48;
    std::uint32_t Triple_4c[3];
    float Value_58;
};
static_assert(offsetof(TripleSlot, Triple_4c) == 0x4c);
static_assert(offsetof(TripleSlot, Value_58) == 0x58);

// Object with two ints at +0x90 and +0x11c.
struct FieldPair {
    std::uint8_t Pad0[0x90];
    std::int32_t Value_90;
    std::uint8_t Pad94[0x11c - 0x94];
    std::int32_t Value_11c;
};
static_assert(offsetof(FieldPair, Value_90) == 0x90);
static_assert(offsetof(FieldPair, Value_11c) == 0x11c);

// Object with an int at +0x18 and another with an int at +0x50.
struct Obj18 {
    std::uint8_t Pad0[0x18];
    std::int32_t Value_18;
};
static_assert(offsetof(Obj18, Value_18) == 0x18);

struct Obj50 {
    std::uint8_t Pad0[0x50];
    std::int32_t Value_50;
};
static_assert(offsetof(Obj50, Value_50) == 0x50);

// Owner with a sub object pointer at +0xf0; the sub object has a float at +0xfc.
struct SubFc {
    std::uint8_t Pad0[0xfc];
    float Value_fc;
};
static_assert(offsetof(SubFc, Value_fc) == 0xfc);

struct OwnerF0 {
    std::uint8_t Pad0[0xf0];
    SubFc* Sub_f0;
};
static_assert(offsetof(OwnerF0, Sub_f0) == 0xf0);

// ---- routines ---------------------------------------------------------------

// Compares the int at +0x18 of the first argument with the int at +0x50 of
// the second; a null second argument gives false. Returns bool (sete al).
bool Compare_Id_18_With_Id_50(void* a, void* b) {
    if (b == nullptr) {
        return false;
    }
    return static_cast<Obj18*>(a)->Value_18 == static_cast<Obj50*>(b)->Value_50;
}
REIMPL_REPLACE(0x14053e1a0, Compare_Id_18_With_Id_50);

// Fixed engine hardpoint-name lookup, preserving the original thirteen indices.
std::int32_t Find_Hard_Point_Type_Index(const char* name) {
    return foundation::Find_Hardpoint_Type(name);
}
REIMPL_REPLACE(0x140540000, Find_Hard_Point_Type_Index);

// Float at +0xfc of the sub object at +0xf0 of the second argument, or 0 when
// the object or the sub object is null. The first argument is unused.
float Get_Sub_Fc_Of_F0(std::uintptr_t /*rcx, unused*/, void* self) {
    if (self == nullptr) {
        return 0.0f;
    }
    OwnerF0* owner = static_cast<OwnerF0*>(self);
    if (owner->Sub_f0 == nullptr) {
        return 0.0f;
    }
    return owner->Sub_f0->Value_fc;
}
REIMPL_REPLACE(0x140549490, Get_Sub_Fc_Of_F0);

// Number of elements in a vector of 52-byte elements, as the original's signed
// division by 0x34 gives it (exact for a valid vector).
std::uint64_t Count34(const Elem34Vector* v) {
    return static_cast<std::uint64_t>(v->End_8 - v->Begin_0);
}

// Float at +0x30 of element index, or 0 when index is out of range (unsigned
// compare).
float Get_Vector34_Float_At_30(Elem34Vector* v, std::uint32_t index) {
    if (static_cast<std::uint64_t>(index) < Count34(v)) {
        return v->Begin_0[index].Float_30;
    }
    return 0.0f;
}
REIMPL_REPLACE(0x14054fc80, Get_Vector34_Float_At_30);

// Int at +0x2c of element index, or the sentinel 0x3fffff when the index is out
// of range.
std::int32_t Get_Vector34_Int_At_2c_Or_Sentinel(Elem34Vector* v, std::uint32_t index) {
    if (static_cast<std::uint64_t>(index) < Count34(v)) {
        return v->Begin_0[index].Int_2c;
    }
    return 0x3fffff;
}
REIMPL_REPLACE(0x14054fcc0, Get_Vector34_Int_At_2c_Or_Sentinel);

// Copies the three dwords at src into element index's +0xc, +0x10 and +0x14.
// Does nothing when the index is out of range.
void Set_Vector34_Vec3_At_c(Elem34Vector* v, std::uint32_t index, const std::uint32_t* src) {
    if (static_cast<std::uint64_t>(index) < Count34(v)) {
        Elem34& element = v->Begin_0[index];
        element.Mid_c[0] = src[0];
        element.Mid_c[1] = src[1];
        element.Mid_c[2] = src[2];
    }
}
REIMPL_REPLACE(0x140550bd0, Set_Vector34_Vec3_At_c);

// Stores value at +0x30 of element index. Does nothing when the index is out of
// range.
void Set_Vector34_Float_At_30(Elem34Vector* v, std::uint32_t index, float value) {
    if (static_cast<std::uint64_t>(index) < Count34(v)) {
        v->Begin_0[index].Float_30 = value;
    }
}
REIMPL_REPLACE(0x140550c20, Set_Vector34_Float_At_30);

// Updates the scaled timer at +0xd4. A flag of 1 resets it to -1 with flags
// 0x100 (d0 = 0, d1 = 1). A negative scale does the same with d0 = 0. Otherwise
// the timer value becomes the larger of its current value and
// (int)((float)global_int_0x140b0a340 * scale) + source value at +0x10 of the
// source reached from the global at 0x140b15418. The timer is untouched when
// that source is null.
void Update_Scaled_Timer_Max(void* self, std::uint8_t flag, float scale) {
    ScaledTimer* timer = static_cast<ScaledTimer*>(self);
    if (!(timer->Flag_d0 != 0 || timer->Value_d4 >= 0) || timer->Flag_d1 == 1) {
        return;
    }
    if (flag == 1) {
        timer->Flag_d0 = 0;
        timer->Flag_d1 = 1;
        timer->Value_d4 = -1;
        return;
    }
    if (scale < 0.0f) {
        timer->Flag_d0 = 0;
        timer->Value_d4 = -1;
        return;
    }
    TimeRoot* root = *engine::modes::Manager_Field<TimeRoot*,0x38>();
    TimeSource* source = root->Sub_18->Source_20;
    if (source == nullptr) {
        return;
    }
    const std::int32_t global_value = *engine::simulation::Synchronizer_Field<std::int32_t,0x20>();
    const float scaled = static_cast<float>(global_value) * scale;
    // A word store of 0 at +0xd0 clears both flag bytes.
    timer->Flag_d0 = 0;
    timer->Flag_d1 = 0;
    // cvttss2si truncates toward zero.
    const std::int32_t target = static_cast<std::int32_t>(scaled) + source->Value_10;
    if (timer->Value_d4 <= target) {
        timer->Value_d4 = target;
    }
}
REIMPL_REPLACE(0x1405545a0, Update_Scaled_Timer_Max);

// Index of the element with key at +0x4c, searching from the last element
// towards the first. Returns a pointer to that element, or null when none
// matches. The original returns the element address in rax.
void* Find_Elem70_By_Key_Backward(void* self, std::int32_t key) {
    Owner70Vector* owner = static_cast<Owner70Vector*>(self);
    std::uint32_t remaining = static_cast<std::uint32_t>(owner->End_140 - owner->Begin_138);
    while (true) {
        if (remaining == 0) {
            return nullptr;
        }
        remaining -= 1;
        if (owner->Begin_138[remaining].Key_4c == key) {
            return &owner->Begin_138[remaining];
        }
    }
}
REIMPL_REPLACE(0x140556780, Find_Elem70_By_Key_Backward);

// Stores the flag byte at +0x260; when it is nonzero also stores the dword at
// global 0x140b0a320 into +0x264.
void Set_Flag_260_And_Copy_Global_264(void* self, std::uint8_t flag) {
    FlagObject260* object = static_cast<FlagObject260*>(self);
    object->Flag_260 = flag;
    if (flag != 0) {
        object->Value_264 = *engine::simulation::Synchronizer_Field<std::uint32_t,0x0>();
    }
}
REIMPL_REPLACE(0x140559230, Set_Flag_260_And_Copy_Global_264);

// Removes every element whose key at +0x4c is nonzero from the vector of 0x70
// elements at +0x138/+0x140, moving the later elements down and destroying the
// last slot each time. When the vector was not empty, stores the dword at
// global 0x140b0a320 into +0x288.
void Erase_Flagged_Elem70(void* self) {
    static_cast<LocomotorDataPackClass*>(self)->Remove_Marked_Queued_Elements();
}

// Clamps value to [0, limit] and stores it at +0xf8 of the sub object at +0xf0.
// limit is 0x140372320(ref at +0x298, self), or 0 when that reference is null.
// Clamping uses comiss/minss semantics: a negative value gives 0, otherwise
// min(limit, value). The flag bit 0 at +0x3a0 is set when the owner's id at
// +0x50 equals the dword at global 0x140a286f0. The first argument is unused.
void Clamp_And_Store_F8(std::uintptr_t /*rcx, unused*/, void* self, float value) {
    if (self == nullptr) {
        return;
    }
    ClampOwner* owner = static_cast<ClampOwner*>(self);
    float limit = 0.0f;
    if (owner->Ref_298 != nullptr) {
        limit = static_cast<float>(leaf::Get_Modified_Other_Speed_RJ(owner->Ref_298, self));
    }
    float clamped = 0.0f;
    if (!(0.0f > value)) {
        clamped = limit < value ? limit : value;  // minss xmm, xmm
    }
    if (owner->Sub_f0 == nullptr) {
        return;
    }
    owner->Sub_f0->Value_f8 = clamped;
    if (owner->Id_50 == *engine::ui::Tooltip_Field<std::int32_t>()) {
        owner->Flags_3a0 = static_cast<std::uint8_t>(owner->Flags_3a0 | 1);
    }
}
REIMPL_REPLACE(0x14056c1b0, Clamp_And_Store_F8);

// Looks up the entry for the key at +0x11c of obj in the container at +0x208
// of self (0x140584de0 returns the address of the slot holding the entry),
// then increments its counter at +0x18, and at +0x14 too when flag is nonzero.
// Does nothing when obj is null. Counters wrap as the original inc does.
void Bump_Keyed_Counters(void* self, void* obj, std::uint8_t flag) {
    if (obj == nullptr) {
        return;
    }
    KeyedContainerOwner* owner = static_cast<KeyedContainerOwner*>(self);
    std::uint32_t key = static_cast<std::uint32_t>(static_cast<KeyedOwner*>(obj)->Key_11c);
    std::uint8_t result[16];
    void** slot = static_cast<void**>(leaf::Insert_Signed_Packed_QM(&owner->Container_208, result, &key));
    KeyedCounter* counter = static_cast<KeyedCounter*>(*slot);
    counter->Count_18 = static_cast<std::int32_t>(static_cast<std::uint32_t>(counter->Count_18) + 1u);
    if (flag != 0) {
        counter->Count_14 = static_cast<std::int32_t>(static_cast<std::uint32_t>(counter->Count_14) + 1u);
    }
}
REIMPL_REPLACE(0x14058a9a0, Bump_Keyed_Counters);

// Float at +0xc of the object at +0x1a0 of the object at +0x28 of self, or 0
// when that inner object is null.
float Get_Inner_Value_C_Or_Zero(void* self) {
    Owner28* owner = static_cast<Owner28*>(self);
    InnerFloat* inner = owner->Holder_28->Inner_1a0;
    if (inner == nullptr) {
        return 0.0f;
    }
    return inner->Value_c;
}
REIMPL_REPLACE(0x14058bb60, Get_Inner_Value_C_Or_Zero);

// Original name unknown. Releases the heap block when the buffer points at a
// heap block (not the inline storage): GetProcessHeap and HeapFree via the
// game's import slots. A nonzero buffer then points back at the inline storage
// and gets limit 0x400. When flags bit 0 is set the object is freed with the
// sized operator delete (size 0x30). Returns self.
InlineBuffer30* Reset_Inline_Buffer30(void* self, std::uint32_t flags) {
    InlineBuffer30* buffer = static_cast<InlineBuffer30*>(self);
    if (buffer->Data_0 != nullptr) {
        if (buffer->Data_0 != static_cast<void*>(buffer->Inline_8)) {
            void* heap = (*reimpl::at<GetProcessHeapFn>(reimpl::Import::KERNEL32_GetProcessHeap))();
            (*reimpl::at<HeapFreeFn>(reimpl::Import::KERNEL32_HeapFree))(heap, 0, buffer->Data_0);
            buffer->Data_0 = static_cast<void*>(buffer->Inline_8);
        }
        buffer->Limit_28 = 0x400;
    }
    if ((flags & 1) != 0) {
        reimpl::call<void>(0x140769c94, self, std::uint64_t{0x30});
    }
    return buffer;
}
REIMPL_REPLACE(0x14059eda0, Reset_Inline_Buffer30);

// Copies the int at +0x50 of obj into +0x48 of self, the three dwords at src
// into +0x4c, +0x50 and +0x54, and stores value at +0x58. Does nothing when obj
// is null.
void Store_Triple_And_Float(void* self, void* obj, const std::uint32_t* src, float value) {
    if (obj == nullptr) {
        return;
    }
    TripleSlot* slot = static_cast<TripleSlot*>(self);
    slot->Copy_48 = static_cast<std::uint32_t>(static_cast<Src50*>(obj)->Value_50);
    slot->Triple_4c[0] = src[0];
    slot->Triple_4c[1] = src[1];
    slot->Triple_4c[2] = src[2];
    slot->Value_58 = value;
}
REIMPL_REPLACE(0x1405aeec0, Store_Triple_And_Float);

// Returns the int at +0x11c when flag is nonzero, otherwise the int at +0x90.
std::int32_t Get_Field_11c_Or_90(void* self, std::uint8_t flag) {
    FieldPair* pair = static_cast<FieldPair*>(self);
    if (flag != 0) {
        return pair->Value_11c;
    }
    return pair->Value_90;
}
REIMPL_REPLACE(0x1405b0140, Get_Field_11c_Or_90);

// Element index + 1 (index is the int at +0x60, wrapping as unsigned) of the
// vector at +0x18. When it is below the element count, copies its three leading
// dwords into out and returns true. The original calls 0x14054fe50 here, which
// returns begin + index for an index below the count, so that pointer is
// computed directly.
bool Copy_Next_Vector34_Head(void* self, std::uint32_t* out) {
    Owner34Index* owner = static_cast<Owner34Index*>(self);
    const std::uint32_t next = static_cast<std::uint32_t>(owner->Index_60) + 1u;
    if (next >= static_cast<std::uint32_t>(Count34(&owner->Vec_18))) {
        return false;
    }
    const Elem34& element = owner->Vec_18.Begin_0[next];
    out[0] = element.Head_0[0];
    out[1] = element.Head_0[1];
    out[2] = element.Head_0[2];
    return true;
}
REIMPL_REPLACE(0x1405c54c0, Copy_Next_Vector34_Head);

}  // namespace

void leaf::Clamp_And_Store_F8(std::uintptr_t rcx, void* self, float value) {
    ::Clamp_And_Store_F8(rcx, self, value);
}

namespace leaf { void Update_Scaled_Timer_Max(void* self, std::uint8_t flag, float scale) { ::Update_Scaled_Timer_Max(self, flag, scale); } }  // 0x1405545a0
namespace leaf { void* Reset_Inline_Buffer30(void* self, std::uint32_t flags) { return ::Reset_Inline_Buffer30(self, flags); } }  // 0x14059eda0
namespace leaf { float Get_Inner_Value_C_Or_Zero_Entry(void* self) { return ::Get_Inner_Value_C_Or_Zero(self); } }  // 0x14058bb60
namespace leaf { std::int32_t Get_Vector34_Int_KT_Entry(void* self, std::uint32_t index) { return ::Get_Vector34_Int_At_2c_Or_Sentinel(static_cast<Elem34Vector*>(self), index); } } // 0x14054fcc0

namespace leaf { bool Copy_Next_Path_Point_LA_Entry(void* self, float* out) { return Copy_Next_Vector34_Head(self, reinterpret_cast<std::uint32_t*>(out)); } } // 0x1405c54c0

float leaf::Get_Object_Shield_Amount_AS(void* unused, void* object) {
    return ::Get_Sub_Fc_Of_F0(reinterpret_cast<std::uintptr_t>(unused),object);
}

namespace leaf {
std::int32_t Get_Field_11c_Or_90_Entry(void* self, std::uint8_t flag) {
    return ::Get_Field_11c_Or_90(self, flag);
}
}  // namespace leaf

void LocomotorSubObject::Set_Key_Direction(std::uint32_t index,const float* direction) {
    ::Set_Vector34_Vec3_At_c(reinterpret_cast<Elem34Vector*>(this),index,reinterpret_cast<const std::uint32_t*>(direction));
}

float LocomotorSubObject::Key_Time(std::uint32_t index) {return ::Get_Vector34_Float_At_30(reinterpret_cast<Elem34Vector*>(this),index);}
void LocomotorSubObject::Set_Key_Time(std::uint32_t index,float value) {::Set_Vector34_Float_At_30(reinterpret_cast<Elem34Vector*>(this),index,value);}
