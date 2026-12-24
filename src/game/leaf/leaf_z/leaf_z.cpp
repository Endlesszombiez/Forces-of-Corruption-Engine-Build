#include <cwctype>
#include "game/lua/script/target_recovery.hpp"
#include "game/application/build_version.hpp"
#include "game/render/texture_rect.hpp"
#include "game/text/text_record.hpp"
#include "game/render/light_context.hpp"
#include "game/net/packet.hpp"
#include "game/net/float_quantizer.hpp"
// Leaf group z: small original routines called from many places. Each struct
// below declares only the fields the disassembly touches, at the offsets the
// original uses. Original names are unknown unless noted. Routines that could
// not be reproduced exactly are listed in the group report, not written here.
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>

#include <emmintrin.h>

#include "core/hook.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_z/leaf_api_z.hpp"
#include "game/lua/lua_c/leaf_api_lua_c.hpp"
#include "game/leaf/leaf_u/leaf_api_u.hpp"

#include "game/lua/lua_api.hpp"

namespace {

// ---- 0x1401cea90 (leaf::) ---------------------------------------------------
// Original name unknown. Returns the id stored at the start of the entry
// selected by the index at +0xc4 in the pointer array at +0xa8, or -1 when the
// object is inactive. Quirk kept: the guard compares the count at +0x198 with
// 1 (not the index with the count), so an index past the end is read as-is.
struct SelectedEntryId {
    std::int32_t Id_00;
};
static_assert(sizeof(SelectedEntryId) == 4);

struct SelectionOwner {
    std::uint8_t Pad0[0xa8];
    SelectedEntryId** Entries_a8;
    std::uint8_t Pad_b0[0xc1 - 0xb0];
    std::uint8_t Flag_c1;
    std::uint8_t Pad_c2[0xc4 - 0xc2];
    std::int32_t Index_c4;
    std::uint8_t Flag_c8;
    std::uint8_t Pad_c9[0x198 - 0xc9];
    std::int32_t Count_198;
};
static_assert(offsetof(SelectionOwner, Entries_a8) == 0xa8);
static_assert(offsetof(SelectionOwner, Flag_c1) == 0xc1);
static_assert(offsetof(SelectionOwner, Index_c4) == 0xc4);
static_assert(offsetof(SelectionOwner, Flag_c8) == 0xc8);
static_assert(offsetof(SelectionOwner, Count_198) == 0x198);

}  // namespace

namespace leaf {

std::int32_t Selected_Entry_Id_Or_Minus1(void* self) {
    auto* owner = static_cast<SelectionOwner*>(self);
    if (owner->Flag_c8 == 0 || owner->Count_198 < 1 || owner->Index_c4 < 0 || owner->Flag_c1 == 0) {
        return -1;
    }
    return owner->Entries_a8[owner->Index_c4]->Id_00;
}

}  // namespace leaf

namespace {
REIMPL_REPLACE(0x1401cea90, leaf::Selected_Entry_Id_Or_Minus1);

// ---- 0x140216630 ------------------------------------------------------------
// Original name unknown. Returns whether the CRT wide character classifier
// 0x140786000 (iswctype with mask 0x117) is nonzero for the value passed in
// rcx. rcx is forwarded untouched, so the full 64-bit register is kept.
bool Wide_Char_Is_Class_0x117(std::uint64_t ch) {return std::iswctype(static_cast<wint_t>(static_cast<std::uint16_t>(ch)),0x117)!=0;}
REIMPL_REPLACE(0x140216630, Wide_Char_Is_Class_0x117);

// ---- 0x14021cef0 ------------------------------------------------------------
// Original name unknown. Returns the float at the first field of entry `index`
// of a 20-byte-stride table at +0xfa0, or 1.0 for index > 3 (the constant at
// .rdata 0x1407ffaf8 is 1.0).
struct ScaleEntry {
    float F_00;
    std::uint8_t Pad4[16];
};
static_assert(sizeof(ScaleEntry) == 20);

struct ScaleOwner {
    std::uint8_t Pad0[0xfa0];
    ScaleEntry Entries_fa0[4];
};
static_assert(offsetof(ScaleOwner, Entries_fa0) == 0xfa0);

float Scale_Entry_Or_One(void* self, std::uint32_t index) {
    if (index > 3) {
        return 1.0f;
    }
    return static_cast<ScaleOwner*>(self)->Entries_fa0[index].F_00;
}
REIMPL_REPLACE(0x14021cef0, Scale_Entry_Or_One);

// ---- 0x14021dbe0 ------------------------------------------------------------
// Original name unknown. Sets three global string pointers (0x140a7e0d8,
// 0x140a7e0e0, 0x140a7e0e8) from the value of 0x140216870 (a pointer getter).
// When the getter returns null, the base is the version literal at 0x140852e90
// ("{0FC0F8BD-...} Insert version number here..."), and the third global
// points at that base + 0xa8. The +0xa0, +0xa4 and +0xa8 offsets are the
// fixed positions of the version fields inside that buffer. The getter is
// called once to test and again for the value, in the same order as the
// original.
void Init_Version_String_Globals() {
    engine::build::Current().Bind_Fields();
}
REIMPL_REPLACE(0x14021dbe0, Init_Version_String_Globals);

// ---- 0x14022fcc0 ------------------------------------------------------------
// Original name unknown. Erases element `index` from a vector of 12-byte
// records (begin at +0x10, end pointer at +0x18): moves the later elements
// down one slot and shrinks the end by one record. Only the element copy is
// the same as std::vector::erase for a trivially copyable 12-byte type.
struct Triple {
    std::int32_t A;
    std::int32_t B;
    std::int32_t C;
};
static_assert(sizeof(Triple) == 12);

struct TripleVector {
    std::uint8_t Pad0[0x10];
    Triple* Begin_10;
    Triple* End_18;
};
static_assert(offsetof(TripleVector, Begin_10) == 0x10);
static_assert(offsetof(TripleVector, End_18) == 0x18);

void Triple_Vector_Erase_At(void* self, std::uint32_t index) {
    auto* vec = static_cast<TripleVector*>(self);
    Triple* dst = vec->Begin_10 + index;
    Triple* src = vec->Begin_10 + (static_cast<std::uint64_t>(index) + 1);
    if (src != vec->End_18) {
        do {
            *dst = *src;
            ++dst;
            ++src;
        } while (src != vec->End_18);
    }
    vec->End_18 -= 1;
}
REIMPL_REPLACE(0x14022fcc0, Triple_Vector_Erase_At);

// ---- 0x1402321c0 ------------------------------------------------------------
// Original name unknown. Copies a 0x30-byte header from src to dst, zeroes the
// qword at +0x30 and the dword at +0x38, sets the float at +0x3c to 1.0, and
// returns dst.
struct Record40 {
    std::int32_t Dwords_00[12];
    std::uint64_t Qword_30;
    std::int32_t Dword_38;
    float Float_3c;
};
static_assert(sizeof(Record40) == 0x40);
static_assert(offsetof(Record40, Qword_30) == 0x30);
static_assert(offsetof(Record40, Float_3c) == 0x3c);

void* Copy_Record_Reset_Tail(void* dst, const void* src) {
    auto* out = static_cast<Record40*>(dst);
    const auto* in = static_cast<const Record40*>(src);
    for (int i = 0; i < 12; ++i) {
        out->Dwords_00[i] = in->Dwords_00[i];
    }
    out->Qword_30 = 0;
    out->Dword_38 = 0;
    out->Float_3c = 1.0f;
    return dst;
}
REIMPL_REPLACE(0x1402321c0, Copy_Record_Reset_Tail);

// ---- 0x140236500 ------------------------------------------------------------
// Original name unknown. dst[i] += src[i] * s, for three floats, where
// s = 1.0f / 0.2820949852466583f (the two constants are at .rdata
// 0x1407ffaf8 = 1.0 and 0x140854f5c). All three source values are read before
// any destination is written.
void Vec3_Add_Scaled_Unit(float* dst, const float* src) {engine::graphics::Add_Ambient_SH(dst,src);}

// ---- 0x14023be00 (leaf::) ---------------------------------------------------
// Original name unknown. Resets the control block at 0x70..0xa4. The value at
// +0x80 comes from the global at 0x140a156fc (an int32, read at run time).
struct FieldBlock70 {
    std::uint8_t Pad0[0x10];
    std::uint64_t Qword_10;
    std::uint8_t Pad18[0x74 - 0x18];
    std::int32_t Int_74;
    std::int32_t Int_78;
    std::int32_t Int_7c;
    std::int32_t Int_80;
    std::uint8_t Bytes_84[8];  // unaligned qword zeroed at +0x84
    std::int32_t Int_8c;
    std::uint8_t Pad90[0x94 - 0x90];
    std::int32_t Int_94;
    std::uint8_t Pad98[0xa0 - 0x98];
    std::int32_t Int_a0;
};
static_assert(offsetof(FieldBlock70, Qword_10) == 0x10);
static_assert(offsetof(FieldBlock70, Int_74) == 0x74);
static_assert(offsetof(FieldBlock70, Int_80) == 0x80);
static_assert(offsetof(FieldBlock70, Bytes_84) == 0x84);
static_assert(offsetof(FieldBlock70, Int_8c) == 0x8c);
static_assert(offsetof(FieldBlock70, Int_94) == 0x94);
static_assert(offsetof(FieldBlock70, Int_a0) == 0xa0);

}  // namespace

namespace leaf {


// ---- 0x140241980 (leaf::) ---------------------------------------------------
// Original name unknown. self holds (min, max, step) floats. Clamps `value` to
// [min, max] (min/max compared the way minss/maxss do), returns the rounded
// position (clamped - min) / step + 0.5, truncated toward zero (cvttsd2si).
}  // namespace

namespace leaf {

std::int64_t Float_Range_Index(void* self, float value) {
    return net::Encode_Float_Range(self, value);
}

}  // namespace leaf

namespace {
REIMPL_REPLACE(0x140241980, leaf::Float_Range_Index);

// ---- 0x1402419c0 (leaf::) ---------------------------------------------------
// Original name unknown. v = base + index * step (base at +0, step at +8). Returns
// v when |v| >= step (or when the comparison is unordered), otherwise 0.0.
}  // namespace

namespace leaf {

float Float_Step_Value_Or_Zero(void* self, std::uint32_t index) {
    return net::Decode_Float_Range(self, index);
}

}  // namespace leaf

namespace {
REIMPL_REPLACE(0x1402419c0, leaf::Float_Step_Value_Or_Zero);

// ---- 0x140244000 ------------------------------------------------------------
// Original name unknown. Calls 0x1407b9990(object, 0) on the object at +0x58
// (no null check), then on the first pointer of every 64-byte record of the
// vector at +0x40..+0x48 that is not null. The count is recomputed from the
// vector bounds after every call, as the original does.
struct SlotRecord {
    void* Object_00;
    std::uint8_t Pad8[0x38];
};
static_assert(sizeof(SlotRecord) == 0x40);

struct SlotOwner {
    std::uint8_t Pad0[0x40];
    SlotRecord* Begin_40;
    SlotRecord* End_48;
    std::uint8_t Pad50[0x58 - 0x50];
    void* Object_58;
};
static_assert(offsetof(SlotOwner, Begin_40) == 0x40);
static_assert(offsetof(SlotOwner, End_48) == 0x48);
static_assert(offsetof(SlotOwner, Object_58) == 0x58);

std::int32_t Slot_Count(const SlotOwner* owner) {
    return static_cast<std::int32_t>(
        (reinterpret_cast<std::intptr_t>(owner->End_48) - reinterpret_cast<std::intptr_t>(owner->Begin_40)) >> 6);
}

void Release_Slot_Objects(void* self) {
    auto* owner = static_cast<SlotOwner*>(self);
    auto* state=static_cast<lua50::lua_State*>(owner->Object_58);
    engine::lua::With_Target_Recovery(state,[&]{leaf::lua_setgcthreshold(state,0);});
    if (Slot_Count(owner) > 0) {
        std::int32_t i = 0;
        do {
            SlotRecord* record = owner->Begin_40 + i;
            if (record->Object_00 != nullptr) {
                auto* thread=static_cast<lua50::lua_State*>(record->Object_00);
                engine::lua::With_Target_Recovery(thread,[&]{leaf::lua_setgcthreshold(thread,0);});
            }
            ++i;
        } while (i < Slot_Count(owner));
    }
}
REIMPL_REPLACE(0x140244000, Release_Slot_Objects);

// ---- 0x1402607a0 ------------------------------------------------------------
// Original name unknown. Stores four floats: the 2nd to 4th arguments in xmm1
// to xmm3 go to +0x80, +0x84 and +0x88, and the 5th argument (on the stack)
// goes to +0x8c.
struct FloatQuad {
    std::uint8_t Pad0[0x80];
    float F_80;
    float F_84;
    float F_88;
    float F_8c;
};
static_assert(offsetof(FloatQuad, F_80) == 0x80);
static_assert(offsetof(FloatQuad, F_8c) == 0x8c);

void Set_Four_Floats(void* self, float a, float b, float c, float d) {
    engine::graphics::Set_Texture_Rect_UV(self,a,b,c,d);
}
REIMPL_REPLACE(0x1402607a0, Set_Four_Floats);

// ---- 0x1402647a0 ------------------------------------------------------------
// Original name unknown. Returns -1.0f (.rdata 0x14080080c = 0xbf800000) when
// the pointer at +0xb8 is null, otherwise the float at +0xd0.
struct GatedFloat {
    std::uint8_t Pad0[0xb8];
    void* Ptr_b8;
    std::uint8_t Pad_c0[0xd0 - 0xc0];
    float Float_d0;
};
static_assert(offsetof(GatedFloat, Ptr_b8) == 0xb8);
static_assert(offsetof(GatedFloat, Float_d0) == 0xd0);

float Gated_Float_Or_Minus1(void* self) {
    auto* gated = static_cast<GatedFloat*>(self);
    if (gated->Ptr_b8 == nullptr) {
        return -1.0f;
    }
    return gated->Float_d0;
}
REIMPL_REPLACE(0x1402647a0, Gated_Float_Or_Minus1);

// ---- 0x14027b4d0 ------------------------------------------------------------
// Original name unknown. self is a table of 24-byte entries at +0x10, each with
// a begin and end (int64 values, as the original reads them). Returns the number
// of 8-byte items in entry `index`: (end - begin) >> 3, arithmetic. The index is
// not checked.
struct RangeEntry {
    std::int64_t Begin_00;
    std::int64_t End_08;
    std::int64_t Cap_10;
};
static_assert(sizeof(RangeEntry) == 0x18);

struct RangeTable {
    std::uint8_t Pad0[0x10];
    RangeEntry Entries_10[1];  // further entries are indexed past this declared element
};
static_assert(offsetof(RangeTable, Entries_10) == 0x10);



// ---- 0x140264a40 ------------------------------------------------------------
// Original name unknown. Returns 0 when the pointer at +0xb0 is null, otherwise
// tail-jumps to 0x14027b4d0 with that pointer and the caller's index (edx is
// passed through untouched).
struct RangeOwner {
    std::uint8_t Pad0[0xb0];
    void* Table_b0;
};
static_assert(offsetof(RangeOwner, Table_b0) == 0xb0);



// ---- 0x14026ce70 ------------------------------------------------------------
// Original name unknown. Zeroes a 0x50-byte record (the +0x28 qword is left as
// it is), sets the qword at +0x38 to 7, and returns self.
struct Record50 {
    std::uint64_t Qword_00;
    std::uint64_t Qword_08;
    std::uint64_t Qword_10;
    std::uint64_t Qword_18;
    std::uint64_t Qword_20;
    std::uint8_t Pad28[8];
    std::uint64_t Qword_30;
    std::uint64_t Qword_38;
    std::uint16_t Word_40;
    std::uint8_t Byte_42;
    std::uint8_t Pad43;
    std::uint8_t Bytes_44[8];
    std::uint32_t Dword_4c;
};
static_assert(offsetof(Record50, Qword_30) == 0x30);
static_assert(offsetof(Record50, Qword_38) == 0x38);
static_assert(offsetof(Record50, Word_40) == 0x40);
static_assert(offsetof(Record50, Bytes_44) == 0x44);
static_assert(offsetof(Record50, Dword_4c) == 0x4c);
static_assert(sizeof(Record50) == 0x50);

void* Init_Record50_Defaults(void* self) {
    return engine::text::Initialize_Text_Record(self);
}
REIMPL_REPLACE(0x14026ce70, Init_Record50_Defaults);

}  // namespace

namespace leaf {

// Entry point for other groups (0x14021dbe0 is registered above).
void Init_Version_String_Globals() {
    ::Init_Version_String_Globals();
}

}  // namespace leaf

float leaf::Gated_Float_Or_Minus1(void* self) {
    return ::Gated_Float_Or_Minus1(self);
}



namespace leaf { void Release_Slot_Objects(void* self) { ::Release_Slot_Objects(self); } }  // 0x140244000

namespace leaf { void Init_Version_String_Globals_Entry() { ::Init_Version_String_Globals(); } }  // 0x14021dbe0
namespace leaf { float Scale_Entry_Or_One_Entry(void* self, std::uint32_t index) { return ::Scale_Entry_Or_One(self, index); } }  // 0x14021cef0
namespace leaf { void Vec3_Add_Scaled_Unit_Entry(float* dst, const float* src) { Vec3_Add_Scaled_Unit(dst, src); } }  // 0x140236500
namespace leaf { void* Init_Record50_Defaults_Entry(void* self) { return Init_Record50_Defaults(self); } }  // 0x14026ce70

namespace leaf { void* Copy_Record_Reset_Tail_Entry(void* dst, const void* src) { return Copy_Record_Reset_Tail(dst, src); } }  // 0x1402321c0
