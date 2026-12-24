#include "game/application/tactical_controls.hpp"
#include "game/ui/named_metadata.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/ui/component_text.hpp"
#include "game/render/galactic_camera.hpp"
#include "game/config/game_constants.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/primitive_buffers.hpp"
#include "game/render/device_state.hpp"
#include "game/render/atlas_index.hpp"
#include "game/foundation/byte_memory.hpp"
#include "game/render/model_hierarchy.hpp"
// Leaf group ak: small original routines called from many places. Each struct
// below declares only the fields the disassembly touches, at the offsets the
// original uses. Original names are unknown unless noted. Routines that could
// not be reproduced exactly are listed in the group report, not written here.
#include <cstddef>
#include <cstdint>
#include <string>

#include "core/hook.hpp"
#include "game/leaf/leaf_it/leaf_api_it.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_ak/leaf_api_ak.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/statics/singletons.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/leaf/leaf_ci/leaf_api_ci.hpp"
#include "game/leaf/leaf_cc/leaf_api_cc.hpp"
#include "game/leaf/leaf_by/leaf_api_by.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_ar/leaf_api_ar.hpp"
#include "game/leaf/leaf_kq/leaf_api_kq.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include "game/leaf/leaf_oy/leaf_api_oy.hpp"
#include "game/leaf/leaf_rj/leaf_api_rj.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/leaf/leaf_vv/leaf_api_vv.hpp"
#include "game/leaf/leaf_yx/leaf_api_yx.hpp"

namespace leaf_f {
// Recovered at 0x14025b900 in leaf_f_objects.cpp; called directly.
float Measure_Text_Width_Ratio(const std::wstring* text, void* font, std::uint8_t extra);
}  // namespace leaf_f

namespace {

// ---- layouts ----------------------------------------------------------------

// 0x30-byte records whose first two int32 fields form a key pair.
struct PairRecord {
    std::int32_t First_0;
    std::int32_t Second_4;
    std::uint8_t Pad8[0x28];
};
static_assert(sizeof(PairRecord) == 0x30);

struct PairRecordList {
    std::uint8_t Pad0[0x8];
    PairRecord* Begin_8;
    PairRecord* End_10;
};
static_assert(offsetof(PairRecordList, Begin_8) == 0x8);
static_assert(offsetof(PairRecordList, End_10) == 0x10);

// Vector of 16-bit entries with a dirty flag.
struct ShortVector {
    std::uint16_t* Data_0;
    std::uint8_t Pad8[0x4];
    std::int32_t Count_c;
    std::uint8_t Pad10[0x8];
    std::uint8_t Dirty_18;
};
static_assert(offsetof(ShortVector, Count_c) == 0xc);
static_assert(offsetof(ShortVector, Dirty_18) == 0x18);

// Owner with a flag, an int at +0x24, a 0x34-byte sub object at +0x28 and an
// int at +0x5c.
struct SubObjectOwner {
    std::uint8_t Pad0[0x20];
    std::uint8_t Flag_20;
    std::uint8_t Pad21[0x3];
    std::int32_t Value_24;
    std::uint8_t Sub_28[0x34];
    std::int32_t Count_5c;
};
static_assert(offsetof(SubObjectOwner, Flag_20) == 0x20);
static_assert(offsetof(SubObjectOwner, Value_24) == 0x24);
static_assert(offsetof(SubObjectOwner, Sub_28) == 0x28);
static_assert(offsetof(SubObjectOwner, Count_5c) == 0x5c);

// Global table of 72-byte records at 0x140a174e8; the first qword is an object.
struct Table72Record {
    void* Object_0;
    std::uint8_t Pad8[0x40];
};
static_assert(sizeof(Table72Record) == 72);

struct OwnerC8 {
    std::uint8_t Pad0[0xc8];
    void* Object_c8;
};
static_assert(offsetof(OwnerC8, Object_c8) == 0xc8);

// Three floats at +0xc, +0x1c and +0x2c of a 0x30-byte buffer.
struct FloatTriple30 {
    std::uint8_t Pad0[0xc];
    float A_c;
    std::uint8_t Pad10[0xc];
    float B_1c;
    std::uint8_t Pad20[0xc];
    float C_2c;
};
static_assert(sizeof(FloatTriple30) == 0x30);
static_assert(offsetof(FloatTriple30, A_c) == 0xc);
static_assert(offsetof(FloatTriple30, B_1c) == 0x1c);
static_assert(offsetof(FloatTriple30, C_2c) == 0x2c);

struct Sub398 {
    std::uint8_t Pad0[0x398];
    float Value_398;
};
static_assert(offsetof(Sub398, Value_398) == 0x398);

struct Owner80 {
    std::uint8_t Pad0[0x80];
    Sub398* Sub_80;
};
static_assert(offsetof(Owner80, Sub_80) == 0x80);

struct Obj28 {
    std::uint8_t Pad0[0x28];
    std::uint64_t Value_28;
};
static_assert(offsetof(Obj28, Value_28) == 0x28);

// Vtable-holding owner with an int count at +0x190 and an array at +0x198.
struct Owner190 {
    std::uint8_t Pad0[0x190];
    std::int32_t Count_190;
    std::uint8_t Pad194[0x4];
    void** Items_198;
};
static_assert(offsetof(Owner190, Count_190) == 0x190);
static_assert(offsetof(Owner190, Items_198) == 0x198);

struct Owner16b4 {
    std::uint8_t Pad0[0x16b4];
    float Value_16b4;
};
static_assert(offsetof(Owner16b4, Value_16b4) == 0x16b4);

struct Inner2a0 {
    std::uint8_t Pad0[0x2a0];
    void* Object_2a0;
};
static_assert(offsetof(Inner2a0, Object_2a0) == 0x2a0);

struct Owner10 {
    std::uint8_t Pad0[0x10];
    Inner2a0* Inner_10;
    std::uint8_t Pad18[0x20];
    std::int32_t Index_38;
};
static_assert(offsetof(Owner10, Inner_10) == 0x10);
static_assert(offsetof(Owner10, Index_38) == 0x38);

// Local argument block used by 0x140383af0: three floats then a zero qword at
// +0xc and a zero dword at +0x14.
struct ArgPack {
    float A_0;
    float B_4;
    float C_8;
    std::uint8_t Zero_c[8];
    std::uint8_t Zero_14[4];
};
static_assert(sizeof(ArgPack) == 0x18);

// Output of 0x140383af0 when the lookup fails: a qword and a dword.
struct OutPair {
    std::uint64_t First_0;
    std::uint32_t Second_8;
};
static_assert(offsetof(OutPair, Second_8) == 0x8);

// Owner with references at +0x40, +0x50, +0xa8 and +0xc0 and a flag at +0x6d.
struct RefOwner {
    std::uint8_t Pad0[0x40];
    void* Ref_40;
    std::uint8_t Pad48[0x8];
    void* Ref_50;
    std::uint8_t Pad58[0x6d - 0x58];
    std::uint8_t Flag_6d;
    std::uint8_t Pad6e[0xa8 - 0x6e];
    void* Ref_a8;
    std::uint8_t Padb0[0xc0 - 0xb0];
    void* Ref_c0;
};
static_assert(offsetof(RefOwner, Ref_40) == 0x40);
static_assert(offsetof(RefOwner, Ref_50) == 0x50);
static_assert(offsetof(RefOwner, Flag_6d) == 0x6d);
static_assert(offsetof(RefOwner, Ref_a8) == 0xa8);
static_assert(offsetof(RefOwner, Ref_c0) == 0xc0);

// Item whose field at +0x38 is passed as an address.
struct Item38 {
    std::uint8_t Pad0[0x38];
    std::uint8_t Field_38;
};
static_assert(offsetof(Item38, Field_38) == 0x38);

struct Ref2a0 {
    std::uint8_t Pad0[0x2a0];
    void* Sub_2a0;
};
static_assert(offsetof(Ref2a0, Sub_2a0) == 0x2a0);

struct Sub50 {
    std::uint8_t Pad0[0x50];
    std::uint8_t Flag_50;
};
static_assert(offsetof(Sub50, Flag_50) == 0x50);

struct Owner20 {
    std::uint8_t Pad0[0x20];
    Sub50* Sub_20;
    std::uint8_t Pad28[0xd0 - 0x28];
    std::uint8_t Byte_d0;
};
static_assert(offsetof(Owner20, Sub_20) == 0x20);
static_assert(offsetof(Owner20, Byte_d0) == 0xd0);

struct SubF8 {
    std::uint8_t Pad0[0xf8];
    float Value_f8;
};
static_assert(offsetof(SubF8, Value_f8) == 0xf8);

// Owner of the float field at +0xf8 of the object at +0xf0, a reference at
// +0x298 and a byte at +0x341.
struct ViewOwner {
    std::uint8_t Pad0[0xf0];
    SubF8* Sub_f0;
    std::uint8_t Pad_f8[0x298 - 0xf8];
    void* Ref_298;
    std::uint8_t Pad_2a0[0x341 - 0x2a0];
    std::uint8_t Byte_341;
};
static_assert(offsetof(ViewOwner, Sub_f0) == 0xf0);
static_assert(offsetof(ViewOwner, Ref_298) == 0x298);
static_assert(offsetof(ViewOwner, Byte_341) == 0x341);

struct FlagsOwner3a0 {
    std::uint8_t Pad0[0x3a0];
    std::uint8_t Flags_3a0;
};
static_assert(offsetof(FlagsOwner3a0, Flags_3a0) == 0x3a0);

// ---- 0x140342d10 -----------------------------------------------------------
// Original name unknown. Returns the address of the first record whose two key
// fields equal (first, second), or null. Records are 0x30 bytes and the count
// is the byte distance from begin to end divided by 0x30.
std::int32_t* Find_Pair_Record(void* self, std::int32_t first, std::int32_t second) {
    auto* list = static_cast<PairRecordList*>(self);
    const std::ptrdiff_t count = list->End_10 - list->Begin_8;
    for (std::ptrdiff_t i = 0; i < count; ++i) {
        PairRecord* record = list->Begin_8 + i;
        if (record->First_0 == first && record->Second_4 == second) {
            return &record->First_0;
        }
    }
    return nullptr;
}
REIMPL_REPLACE(0x140342d10, Find_Pair_Record);

// ---- 0x140342d80 -----------------------------------------------------------
// Original name unknown. When the int at +0x5c is <= 0, the byte at +0x20 is
// set and the int at +0x24 is <= 0, calls 0x140341c40(param2, self+0x28) and
// returns true. Otherwise calls 0x140344190(param2) and returns false.
bool Start_Sub_Object_If_Idle(void* self, void* param2) {
    auto* owner = static_cast<SubObjectOwner*>(self);
    if (owner->Count_5c <= 0 && owner->Flag_20 != 0 && owner->Value_24 <= 0) {
        leaf::Copy_String_Record_UT(param2, owner->Sub_28);
        return true;
    }
    // rdx still holds param2 at this call.
    leaf::Reset_String_Vector_Record(param2);  // reads only rcx
    return false;
}
REIMPL_REPLACE(0x140342d80, Start_Sub_Object_If_Idle);

// ---- 0x1403464b0 -----------------------------------------------------------
// Original name unknown. Returns true when a record of the 0x30-byte list has
// both key fields equal to (first, second).
bool Has_Pair_Record(void* self, std::int32_t first, std::int32_t second) {
    auto* list = static_cast<PairRecordList*>(self);
    for (PairRecord* record = list->Begin_8; record != list->End_10; ++record) {
        if (record->First_0 == first && record->Second_4 == second) {
            return true;
        }
    }
    return false;
}
REIMPL_REPLACE(0x1403464b0, Has_Pair_Record);

// ---- 0x140347bf0 -----------------------------------------------------------
// Original name unknown. Tail-calls slot 0x78 (index 15) of the object stored
// at table[index] (72-byte records at 0x140a174e8) with the caller's rdx, r8
// and r9 passed through. When the object is null the original returns the
// table address that its lea left in rax; that value is reproduced here.
std::uint64_t Dispatch_Table72_Slot15(std::int32_t index, std::uint64_t rdx, std::uint64_t r8,
                                      std::uint64_t r9) {
    using Method = std::uint64_t (*)(void*, std::uint64_t, std::uint64_t, std::uint64_t);
    auto* table = &engine::ui::Named_Metadata()[0].Binding;
    void* object = engine::ui::Named_Binding(index);
    if (object == nullptr) {
        return reinterpret_cast<std::uint64_t>(table);
    }
    return (*static_cast<Method**>(object))[15](object, rdx, r8, r9);
}
REIMPL_REPLACE(0x140347bf0, Dispatch_Table72_Slot15);

// ---- 0x14034be40 -----------------------------------------------------------
// Original name unknown. Gets the object at +0xc8 of self, looks up the index
// for param2 through 0x14012d2a0 and fills three floats from 0x14012d2c0's
// output block (fields at +0xc, +0x1c, +0x2c) into out[0], out[1], out[2].
void Get_Triple_Via_Object_C8(void* self, std::uint64_t param2, float* out) {
    auto* owner = static_cast<OwnerC8*>(self);
    void* object = owner->Object_c8;
    void* first = game::Get_Hierarchy_Model( object);
    const std::uint32_t index = static_cast<std::uint32_t>(leaf::Find_Owner_String_Index_RW(first, reinterpret_cast<const char*>(param2)));
    void* second = game::Get_Hierarchy_Model( object);
    FloatTriple30 buffer{};
    leaf::alHModel_Copy_Matrix_NF(second, index, &buffer);
    out[0] = buffer.A_c;
    out[2] = buffer.C_2c;
    out[1] = buffer.B_1c;
}
REIMPL_REPLACE(0x14034be40, Get_Triple_Via_Object_C8);

// ---- 0x14034c510 -----------------------------------------------------------
// Original name unknown. Calls 0x140239500 with the global at 0x140b2bc90 as
// the object, key and four local words. When it succeeds, stores the four
// words through the four output pointers and returns true.
bool Query_Four_Words(std::uint64_t key, std::uint32_t* out0, std::uint32_t* out1,
                      std::uint32_t* out2, std::uint32_t* out3) {
    std::uint32_t a = 0;
    std::uint32_t b = 0;
    std::uint32_t c = 0;
    std::uint32_t d = 0;
    const bool ok = static_cast<bool>(leaf::Find_Name_Values_KQ(atlas::Command_Bar_As<void>(), reinterpret_cast<const char*>(key), &a,
                                       &b, &c, &d));
    if (!ok) {
        return false;
    }
    *out0 = a;
    *out1 = b;
    *out2 = c;
    *out3 = d;
    return true;
}
REIMPL_REPLACE(0x14034c510, Query_Four_Words);

// ---- 0x14034c8e0 -----------------------------------------------------------
// Original name unknown. Returns the text width ratio of (text, font) from
// 0x14025b900 (leaf_f::Measure_Text_Width_Ratio, extra = 0) times
// float(0x14025e960()) times the float global at 0x140b28f60 times scale. The
// multiplications run in the original's order: factor first, then the global,
// then scale, and the product with the first result comes last. text and font
// are full 64-bit pointers (0x14025b900 reads rcx and rdx as pointers).
float Scaled_Text_Width_Ratio(const std::wstring* text, void* font, float scale) {return engine::ui::Scaled_Component_Text_Width(text,font,scale);}
REIMPL_REPLACE(0x14034c8e0, Scaled_Text_Width_Ratio);

// ---- 0x14034c930 -----------------------------------------------------------
// Original name unknown. Returns the float at +0x398 of the object at +0x80,
// or 1.0 when that object is null.
float Get_Sub_Value_398_Or_One(void* self) {
    auto* owner = static_cast<Owner80*>(self);
    if (owner->Sub_80 != nullptr) {
        return owner->Sub_80->Value_398;
    }
    return 1.0f;  // 0x3f800000 in .rdata at 0x1407ffaf8
}
REIMPL_REPLACE(0x14034c930, Get_Sub_Value_398_Or_One);

// ---- 0x1403534a0 -----------------------------------------------------------
// Original name unknown. Stores value at self+0x28. When value is nonzero it
// tail-calls slot 0x78 (index 15) of self with rdx = value with its low byte
// set to 1. The zero path returns 0 here; the original returns the entry rax.
std::uint64_t Store_Value_28_And_Notify(void* self, std::uint64_t value) {
    auto* obj = static_cast<Obj28*>(self);
    obj->Value_28 = value;
    if (value == 0) {
        return 0;
    }
    using Method = std::uint64_t (*)(void*, std::uint64_t);
    const std::uint64_t flag_arg = (value & ~std::uint64_t{0xff}) | 1;  // mov dl, 1
    return (*static_cast<Method**>(self))[15](self, flag_arg);
}
REIMPL_REPLACE(0x1403534a0, Store_Value_28_And_Notify);

// ---- 0x14035d4f0 -----------------------------------------------------------
// Original name unknown. Calls slot 0x240 (index 72) of self, which returns a
// bool. If it is true and element index (0 <= index < count at +0x190) of the
// array at +0x198 is nonnull, calls 0x1404c1560 with that element.
// The vtable's class is not identified; the call is made through the vtable
// with a signature (this) -> bool confirmed by the disassembly.
void Notify_Item_If_Ready(void* self, std::int32_t index) {
    // edx still holds the index at the virtual call.
    using Method = bool (*)(void*, std::int32_t);
    const bool ready = (*static_cast<Method**>(self))[72](self, index);
    if (!ready) {
        return;
    }
    auto* owner = static_cast<Owner190*>(self);
    if (owner->Items_198 == nullptr || index < 0 || index >= owner->Count_190) {
        return;
    }
    void* item = owner->Items_198[index];
    if (item == nullptr) {
        return;
    }
    engine::application::Observe_Scout_Reveal(self, index, nullptr, "grid_before");
    leaf::Advance_Fog_Ages_CC(item);
    engine::application::Observe_Scout_Reveal(self, index, nullptr, "grid_after");
}
REIMPL_REPLACE(0x14035d4f0, Notify_Item_If_Ready);

// ---- 0x140371310 -----------------------------------------------------------
// Original name unknown. Returns the float at +0x16b4 when it is positive,
// otherwise the float global at 0x140b16cb0.
float Positive_Value_16b4_Or_Default(void* self) {
    auto* owner = static_cast<Owner16b4*>(self);
    if (0.0f < owner->Value_16b4) {
        return owner->Value_16b4;
    }
    return *engine::config::Game_Constants_Field<float,0x14b0>();
}
REIMPL_REPLACE(0x140371310, Positive_Value_16b4_Or_Default);

// ---- 0x140371df0 -----------------------------------------------------------
// Original name unknown. Calls 0x140371be0 for two float outputs and tail-calls
// 0x140776d48 with the sum of their squares (the square root in the callee).
float Length_From_Two_Outputs(std::uint64_t a) {
    float first[2] = {};
    float second[4] = {};
    leaf::Get_Type_Dimensions_YX(reinterpret_cast<void*>(a), &first[0], &second[0]);
    const float sum = first[0] * first[0] + second[0] * second[0];
    return foundation::Square_Root(sum);
}
REIMPL_REPLACE(0x140371df0, Length_From_Two_Outputs);

// ---- 0x140383af0 -----------------------------------------------------------
// Original name unknown. Asks 0x14012d2c0 for the entry of the object at
// self->+0x10->+0x2a0 with index self->+0x38 and the global at 0x140b2c318. On
// failure it writes a zero OutPair. On success it passes the three globals
// 0x140b2c318, 0x140b2c328 and 0x140b2c338 (as a float triple), with a zero
// qword and a zero dword, to 0x14020acd0 and returns out either way.


// ---- 0x1403846c0 -----------------------------------------------------------
// Original name unknown. When *slot is nonnull, clears *slot, and when the
// object is none of self's references at +0xc0, +0xa8, +0x40 and +0x50, calls
// 0x140220eb0 twice with the manager from 0x140058570, the item at +0x38, self
// and a flag (0x28, then 1).
void Clear_Slot_And_Notify_Two(void* self, void** slot) {
    if (slot == nullptr) {
        return;
    }
    void* item = *slot;
    if (item == nullptr) {
        return;
    }
    *slot = nullptr;
    auto* owner = static_cast<RefOwner*>(self);
    if (item == owner->Ref_c0 || item == owner->Ref_a8 || item == owner->Ref_40 ||
        item == owner->Ref_50) {
        return;
    }
    auto* entry = static_cast<Item38*>(item);
    void* manager = statics::Signal_Generator();  // 0x140058570
    leaf::Find_Dword_Key_Or_Return_Self_JZ_Call(manager, &entry->Field_38, self, std::uint32_t{0x28});
    manager = statics::Signal_Generator();
    leaf::Find_Dword_Key_Or_Return_Self_JZ_Call(manager, &entry->Field_38, self, std::uint32_t{1});
}
REIMPL_REPLACE(0x1403846c0, Clear_Slot_And_Notify_Two);

// ---- 0x1403856a0 -----------------------------------------------------------
// Original name unknown. When the flag at +0x6d is clear, or the reference at
// +0x40 is null or has no sub object at +0x2a0, the function goes to the
// fallback: when the reference at +0x50 has a sub object, calls its slot 0x38
// (index 7) for a float record and 0x140383ba0(self, {+0xc, +0x1c, +0x2c}); on
// success it returns the reference at +0x50. Otherwise it returns null. In the
// other case it returns the reference at +0x40.
void* Select_Owner_Object(void* self) {
    auto* owner = static_cast<RefOwner*>(self);
    void* ref40 = owner->Ref_40;
    if (owner->Flag_6d == 0 || ref40 == nullptr ||
        static_cast<Ref2a0*>(ref40)->Sub_2a0 == nullptr) {
        if (owner->Ref_50 != nullptr) {
            void* sub = static_cast<Ref2a0*>(owner->Ref_50)->Sub_2a0;
            if (sub != nullptr) {
                using Method = void* (*)(void*);
                void* record = (*static_cast<Method**>(sub))[7](sub);
                auto* floats = static_cast<FloatTriple30*>(record);
                float block[3] = {floats->A_c, floats->B_1c, floats->C_2c};
                if (static_cast<bool>(leaf::Within_Attachment_Angles_UC(self, block))) {
                    return owner->Ref_50;
                }
            }
        }
        return nullptr;
    }
    return ref40;
}
REIMPL_REPLACE(0x1403856a0, Select_Owner_Object);

// ---- 0x140385ac0 -----------------------------------------------------------
// Original name unknown. Returns the byte at +0xd0 when the sub object at +0x20
// is set and its byte at +0x50 is nonzero, otherwise 0. The result is a
// zero-extended byte (movzx).
std::uint32_t Get_Byte_D0_If_Sub_Flagged(void* self) {
    auto* owner = static_cast<Owner20*>(self);
    if (owner->Sub_20 != nullptr && owner->Sub_20->Flag_50 != 0) {
        return owner->Byte_d0;
    }
    return 0;
}
REIMPL_REPLACE(0x140385ac0, Get_Byte_D0_If_Sub_Flagged);

// ---- 0x14038e480 -----------------------------------------------------------
// Original name unknown. Returns 0 when the flags at +0x3a0 have bit 2 set.
// Otherwise asks slot 0x10 (index 2) of self for a pointer with argument 4 and
// tail-calls 0x140431680(pointer, self) when it is nonnull; if not, it asks
// with argument 5 and tail-calls 0x1404f3930(pointer, self); otherwise returns
// 1. The bool paths return the values 0 and 1 in full rax.
std::uint64_t Dispatch_By_Flags_Or_Vcall(void* self) {
    auto* owner = static_cast<FlagsOwner3a0*>(self);
    if ((owner->Flags_3a0 & 2) != 0) {
        return 0;
    }
    using Method = void* (*)(void*, std::uint32_t);
    void* first = (*static_cast<Method**>(self))[2](self, std::uint32_t{4});
    if (first != nullptr) {
        return static_cast<std::uint64_t>(leaf::Containment_Has_Active_Child_CI(first, self));
    }
    void* second = (*static_cast<Method**>(self))[2](self, std::uint32_t{5});
    if (second != nullptr) {
        return static_cast<std::uint64_t>(leaf::Any_Entry_Accepts_Object(second, self));
    }
    return 1;
}
REIMPL_REPLACE(0x14038e480, Dispatch_By_Flags_Or_Vcall);

// ---- 0x1403963c0 -----------------------------------------------------------
// Original name unknown. Returns the float at +0xf8 of the object at +0xf0
// when the byte at +0x341 is not 0xff and that object is set, otherwise 0.
float Get_Sub_Value_F8_Or_Zero(void* self) {
    auto* owner = static_cast<ViewOwner*>(self);
    if (owner->Byte_341 != 0xff && owner->Sub_f0 != nullptr) {
        return owner->Sub_f0->Value_f8;
    }
    return 0.0f;
}
REIMPL_REPLACE(0x1403963c0, Get_Sub_Value_F8_Or_Zero);

// minss / maxss: the result is the source operand when the comparison fails
// or either input is NaN.
float Min_Ss(float dst, float src) {
    return dst < src ? dst : src;
}

float Max_Ss(float dst, float src) {
    return dst > src ? dst : src;
}

// ---- 0x140396560 -----------------------------------------------------------
// Original name unknown. Ratio of the float at +0xf8 (limit) to the value
// 0x140372320(ref at +0x298, self) clamped to [0, 1]. Returns 0 when the byte at
// +0x341 is 0xff, the sub object at +0xf0 or the reference at +0x298 is null,
// or the value is not positive. Clamping uses minss/maxss semantics.
float Clamped_Ratio_Of_Ref298(void* self) {
    auto* owner = static_cast<ViewOwner*>(self);
    if (owner->Byte_341 == 0xff || owner->Sub_f0 == nullptr) {
        return 0.0f;
    }
    const float limit = owner->Sub_f0->Value_f8;
    void* ref = owner->Ref_298;
    if (ref == nullptr) {
        return 0.0f;
    }
    const float value = static_cast<float>(leaf::Get_Modified_Other_Speed_RJ(ref, self));
    // comiss 0, value; jae: taken (return 0) when 0 >= value and ordered.
    if (0.0f >= value) {
        return 0.0f;
    }
    const float clipped = Max_Ss(0.0f, Min_Ss(value, limit));
    const float quotient = clipped / value;
    return Min_Ss(1.0f, Max_Ss(0.0f, quotient));  // 1.0f is .rdata 0x1407ffaf8
}
REIMPL_REPLACE(0x140396560, Clamped_Ratio_Of_Ref298);

}  // namespace

namespace leaf {

// ---- 0x140177bd0 (leaf::) --------------------------------------------------
// Original name unknown. Tail-calls slot 0x198 (index 51) of the object in the
// global at 0x140a6d480 with (object, a, b, a). The original keeps the low
// dword of the first argument in r9.
std::uint64_t Forward_U32_U64_To_Global_Slot51(std::uint32_t a, std::uint64_t b) {
    using Method = std::uint64_t (*)(void*, std::uint32_t, std::uint64_t, std::uint32_t);
    void* object = *engine::graphics::Device_Field<void*>();
    return (*static_cast<Method**>(object))[51](object, a, b, a);
}

// ---- 0x140177bf0 (leaf::) --------------------------------------------------
// Original name unknown. Tail-calls slot 0x1a8 (index 53) of the object in the
// global at 0x140a6d480 with (object, a, b, a); r9 keeps the low dword of a.
std::uint64_t Forward_U32_U32_To_Global_Slot53(std::uint32_t a, std::uint32_t b) {
    using Method = std::uint64_t (*)(void*, std::uint32_t, std::uint32_t, std::uint32_t);
    void* object = *engine::graphics::Device_Field<void*>();
    return (*static_cast<Method**>(object))[53](object, a, b, a);
}

// ---- 0x14017ff00 (leaf::) --------------------------------------------------
// Original name unknown. Stores 0x140185400(global 0x140a6fe50, a) into
// *first and 0x1401ace10(global 0x140a6fe60, b) into *second; returns true.
bool Store_Global_Lookup_Pair(std::uint32_t a, std::uint64_t* first, std::uint32_t b,
                              std::uint64_t* second) {
    *first = reinterpret_cast<std::uint64_t>(leaf::Lock_Vertex_Stream36_BY(*engine::graphics::Primitive_Buffer_Field<void*,0x50>(), a));
    *second = reinterpret_cast<std::uintptr_t>(leaf::Lock_Index_Buffer_Range_BS(*engine::graphics::Primitive_Buffer_Field<void*,0x60>(), b));
    return true;
}

// ---- 0x1401d2890 (leaf::) --------------------------------------------------
// Original name unknown. Erases the 16-bit entry at index from a vector with
// count at +0xc: moves the entries after it down by one through memmove
// (0x14076bd80), decrements the count and sets the byte at +0x18. Returns false
// when the vector is empty or index is outside [0, count).
bool Remove_Short_Entry_At(void* self, std::int32_t index) {
    auto* vector = static_cast<ShortVector*>(self);
    const std::int32_t count = vector->Count_c;
    if (count == 0 || index < 0 || index >= count) {
        return false;
    }
    std::uint16_t* slot = vector->Data_0 + index;
    foundation::Move_Bytes( slot, slot + 1,
                        static_cast<std::uint64_t>(count - index) * 2);
    vector->Count_c = count - 1;
    vector->Dirty_18 = 1;
    return true;
}

// Entry point for other groups (0x14038e480 is registered above).
std::uint64_t Dispatch_By_Flags_Or_Vcall(void* self) {
    return ::Dispatch_By_Flags_Or_Vcall(self);
}

}  // namespace leaf

REIMPL_REPLACE(0x140177bd0, leaf::Forward_U32_U64_To_Global_Slot51);
REIMPL_REPLACE(0x140177bf0, leaf::Forward_U32_U32_To_Global_Slot53);
REIMPL_REPLACE(0x14017ff00, leaf::Store_Global_Lookup_Pair);
REIMPL_REPLACE(0x1401d2890, leaf::Remove_Short_Entry_At);

// ---- 0x14030ef20 (added in review; callee in this file) --------------------
// Original name unknown. Only when the mode at +0x211c is 1: stores `flag` at
// +0x26a4, then dispatches !flag to table entry 0x5a (only when the global
// object at 0x140b2eea0 has state 3 at +0x44) and to entry 0 through
// 0x140347bf0. r8/r9 are never written and reach the dispatch as the caller
// left them (the second dispatch after the first one sees whatever the first
// call left; the entry values are passed here). When flag is clear it also
// calls 0x1402f4970(self, 1), then 0x1403dd680 if the byte at +0x2268 is set
// and 0x1403dd790 if the byte at +0x10c0 is set.
struct ModeOwner_30ef20 {
    std::uint8_t Unknown0000[0x10c0];
    std::uint8_t Flag_10C0;
    std::uint8_t Unknown10C1[0x211c - 0x10c1];
    std::int32_t Mode_211C;
    std::uint8_t Unknown2120[0x2268 - 0x2120];
    std::uint8_t Flag_2268;
    std::uint8_t Unknown2269[0x26a4 - 0x2269];
    std::uint8_t Flag_26A4;
};
static_assert(offsetof(ModeOwner_30ef20, Flag_10C0) == 0x10c0);
static_assert(offsetof(ModeOwner_30ef20, Mode_211C) == 0x211c);
static_assert(offsetof(ModeOwner_30ef20, Flag_2268) == 0x2268);
static_assert(offsetof(ModeOwner_30ef20, Flag_26A4) == 0x26a4);

struct ZoomState_30ef20 {
    std::uint8_t Unknown00[0x44];
    std::int32_t State_44;
};
static_assert(offsetof(ZoomState_30ef20, State_44) == 0x44);

void Set_Mode_Flag_And_Dispatch(void* self, std::uint8_t flag, std::uint64_t r8, std::uint64_t r9) {
    auto* owner = static_cast<ModeOwner_30ef20*>(self);
    if (owner->Mode_211C != 1) {
        return;
    }
    owner->Flag_26A4 = flag;
    const std::uint64_t inverse = static_cast<std::uint8_t>(flag ^ 1);
    if ((engine::graphics::Galactic_Camera<ZoomState_30ef20>())->State_44 == 3) {
        Dispatch_Table72_Slot15(0x5a, inverse, r8, r9);
    }
    Dispatch_Table72_Slot15(0, inverse, r8, r9);
    if (flag != 0) {
        return;
    }
    leaf::Clear_Text_Button_Entries_VV(self, std::uint8_t{1});
    if (owner->Flag_2268 != 0) {
        leaf::Remove_Pending_Selection_OZ(self);
    }
    if (owner->Flag_10C0 != 0) {
        leaf::Attach_Pending_Scene_OY(self);
    }
}
REIMPL_REPLACE(0x14030ef20, Set_Mode_Flag_And_Dispatch);
namespace leaf { float Clamped_Ratio_Of_Ref298_Entry(void* self) { return Clamped_Ratio_Of_Ref298(self); } }  // 0x140396560
namespace leaf { void Notify_Item_If_Ready_Entry(void* self, std::int32_t index) { ::Notify_Item_If_Ready(self, index); } }  // 0x14035d4f0
namespace leaf { float Length_From_Two_Outputs_LB_Entry(std::uint64_t self) { return Length_From_Two_Outputs(self); } } // 0x140371df0

namespace leaf { void* Select_Owner_Object_AK(void* self) { return ::Select_Owner_Object(self); } }

namespace leaf { void Get_Triple_Via_Object_C8_AK(void* self, std::uint64_t name, float* out) { ::Get_Triple_Via_Object_C8(self, name, out); } }

namespace leaf { void Clear_Weapon_Reference_AK(void* self,void** slot){::Clear_Slot_And_Notify_Two(self,slot);} }
