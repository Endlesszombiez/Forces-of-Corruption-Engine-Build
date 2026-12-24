#include "game/players/color_lookup.hpp"
#include <stdexcept>
#include "game/players/player_colors.hpp"
#include "game/config/production.hpp"
#include "game/render/draw_primitive.hpp"
#include "game/render/draw_queue.hpp"
#include "game/render/shader_quality.hpp"
#include "game/render/player_palette.hpp"
#include "game/net/float_quantizer.hpp"
// Leaf group j: small original routines whose owning classes are unknown.
// Each struct below declares only the fields the disassembly touches, at the
// offsets the original uses. Original names are unknown unless noted.
#include <cstddef>
#include <cstdint>

#include "core/hook.hpp"
#include "game/leaf/leaf_j/leaf_api_j.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/lua/lua_c/leaf_api_lua_c.hpp"
#include "game/lua/lua_b/leaf_api_lua_b.hpp"
#include "game/lua/lua_a/leaf_api_lua_a.hpp"
#include "game/leaf/leaf_z/leaf_api_z.hpp"

#include "game/lua/lua_api.hpp"
#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/leaf/leaf_rh/leaf_api_rh.hpp"
#include "game/leaf/leaf_wf/leaf_api_wf.hpp"
#include "game/leaf/leaf_yj/leaf_api_yj.hpp"

// Recovered in leaf_a (REIMPL_REPLACE 0x1401fe0d0): base + index * 16 with the
// index sign-extended. Declared here so this group calls it directly.
void* Element16_At(void* base, std::int32_t index);

// Recovered in leaf_a (REIMPL_REPLACE 0x1401f92f0): sets the four floats to 1.0.
float* Float4_Set_One(float* out);

namespace {

// Shared layout: a 16-byte flagged object. Flag at +0x62, a second flag at
// +0x180. Original class unknown.
struct FlaggedObject {
    std::uint8_t Pad0[0x62];
    std::uint8_t Flag_62;
    std::uint8_t Pad1[0x180 - 0x63];
    std::uint8_t Flag_180;
};
static_assert(offsetof(FlaggedObject, Flag_62) == 0x62);
static_assert(offsetof(FlaggedObject, Flag_180) == 0x180);

// Begin/End pointer pair of a vector of FlaggedObject pointers.
struct FlaggedObjectList {
    FlaggedObject** Begin;  // +0x00
    FlaggedObject** End;    // +0x08
};
static_assert(offsetof(FlaggedObjectList, End) == 0x08);

// Begin/End pair inside a 24-byte table slot (see Slot_Pointer_At_Or_Null).
struct PointerRangeSlot {
    void** Begin;  // +0x00 from the pair's start
    void** End;    // +0x08
};
static_assert(sizeof(PointerRangeSlot) == 0x10);

// ---- 0x14023bc10 ----------------------------------------------------------
// 16-byte element: min at +0, max at +4, step at +8. The second argument is
// a float (xmm1), which the original leaves untouched for 0x140241980 (the
// quantizer encode: clamp to [min, max], scale by the step); the result goes
// to the decoder 0x1402419c0 as a tail call, so this snaps `value` to the
// field's grid. rdx is unused because the second parameter is a float.
struct QuantRange16 {
    float Min_00;
    float Max_04;
    float Step_08;
    std::uint8_t Pad_0c[4];
};
static_assert(sizeof(QuantRange16) == 0x10);
static_assert(offsetof(QuantRange16, Step_08) == 0x08);

float Quantized_Range_Value(void* self, float value, std::int32_t index) {
    return net::Quantize_Range(self, value, index);
}
REIMPL_REPLACE(0x14023bc10, Quantized_Range_Value);

// ---- 0x140246fb0 ----------------------------------------------------------
// Object at +0x58. rdx is not written before the first call, so it reaches
// 0x1407b9540 unchanged and is passed through. The second call sets edx to
// 0xffffd8ef (-10001). The tail call passes the flag byte, r8b = 1, r9b = 0.
struct Owner58 {
    std::uint8_t Pad0[0x58];
    void* Object_58;
};
static_assert(offsetof(Owner58, Object_58) == 0x58);

void* Forward_Object58_Flag(void* self, void* passthrough, std::uint8_t flag) {
    void* object = static_cast<Owner58*>(self)->Object_58;
    leaf::lua_pushstring(static_cast<lua50::lua_State*>(object), static_cast<const char*>(passthrough));
    leaf::lua_gettable(static_cast<lua50::lua_State*>(object), static_cast<std::int32_t>(0xffffd8efu));
    return static_cast<void*>(leaf::Read_Lua_Value_YJ(object, flag, std::uint8_t{1}, std::uint8_t{0}));
}
REIMPL_REPLACE(0x140246fb0, Forward_Object58_Flag);

// ---- 0x140247000 ----------------------------------------------------------
// Object at +0x58 gets the third argument first (0x1407b9540), then the second
// (0x140247700), then the tail call 0x1407b9a60 with -10001.
void Forward_Object58_Two_Pointers(void* self, void* first, void* second) {
    void* object = static_cast<Owner58*>(self)->Object_58;
    leaf::lua_pushstring(static_cast<lua50::lua_State*>(object), static_cast<const char*>(second));
    leaf::Push_Script_Value_WF(object, first);
    leaf::lua_settable(static_cast<lua50::lua_State*>(object), static_cast<std::int32_t>(0xffffd8efu));
}
REIMPL_REPLACE(0x140247000, Forward_Object58_Two_Pointers);

// ---- 0x140261bd0 ----------------------------------------------------------
// Copies 12 dwords from the source block into +0x10..+0x3f, then tail-calls
// 0x140261c20 with the object at +0x40 and the unchanged source pointer.
struct Block48Owner {
    std::uint8_t Pad0[0x10];
    std::uint32_t Block_10[12];
    void* Object_40;
};
static_assert(offsetof(Block48Owner, Block_10) == 0x10);
static_assert(offsetof(Block48Owner, Object_40) == 0x40);

void Copy_Block48_Then_Forward_Object40(void* self, const std::uint32_t* source) {
    auto* owner = static_cast<Block48Owner*>(self);
    for (std::size_t i = 0; i < 12; ++i) {
        owner->Block_10[i] = source[i];
    }
    leaf::Set_Camera_Transform_RH(owner->Object_40, source);
}
REIMPL_REPLACE(0x140261bd0, Copy_Block48_Then_Forward_Object40);

// ---- 0x14027b5e0 ----------------------------------------------------------
// Switch on an int32 (jump table over 0..0x52, default for everything else).
// Only these values return true; the list is read from the decoded cases.
bool Kind_In_Accept_Set(std::int32_t kind) {
    switch (kind) {
    case 0:
    case 1:
    case 0x47:
    case 0x4d:
    case 0x4e:
    case 0x4f:
    case 0x50:
    case 0x51:
    case 0x52:
        return true;
    default:
        return false;
    }
}
REIMPL_REPLACE(0x14027b5e0, Kind_In_Accept_Set);

// ---- 0x140264cb0 ----------------------------------------------------------
// Returns true when the pointer at +0x48 is null; otherwise bit 0 of the byte
// at +0x30 of the object it points to.
struct Flag30Target {
    std::uint8_t Pad0[0x30];
    std::uint8_t Flag_30;
};
static_assert(offsetof(Flag30Target, Flag_30) == 0x30);

struct Owner48Flag {
    std::uint8_t Pad0[0x48];
    Flag30Target* Target_48;
};
static_assert(offsetof(Owner48Flag, Target_48) == 0x48);

bool Target48_Flag30_Or_True(void* self) {
    auto* owner = static_cast<Owner48Flag*>(self);
    if (owner->Target_48 == nullptr) {
        return true;
    }
    return (owner->Target_48->Flag_30 & 1) != 0;
}
REIMPL_REPLACE(0x140264cb0, Target48_Flag30_Or_True);

// ---- 0x14026ed80 ----------------------------------------------------------
// Constructor body of DrawPrimitiveClass (vtable 0x140859b80, from the
// original vftable name). The sub-object at +8 is set to four floats of 1.0
// by 0x1401f92f0, which ignores rdx.
struct DrawPrimitiveLayout {
    void* Vtable_00;
    std::uint8_t Sub_08[0x10];
    std::uint64_t Value_18;
    std::uint64_t Value_20;
    std::uint32_t Value_28;
    float Value_2c;
    std::uint8_t Flag_30;
    std::uint8_t Pad_31[7];
    std::uint64_t Value_38;
};
static_assert(offsetof(DrawPrimitiveLayout, Sub_08) == 0x08);
static_assert(offsetof(DrawPrimitiveLayout, Value_18) == 0x18);
static_assert(offsetof(DrawPrimitiveLayout, Value_28) == 0x28);
static_assert(offsetof(DrawPrimitiveLayout, Flag_30) == 0x30);
static_assert(offsetof(DrawPrimitiveLayout, Value_38) == 0x38);

void* Construct_DrawPrimitive_Base(void* self) {
    return engine::graphics::Construct_Draw_Primitive(self);
}
REIMPL_REPLACE(0x14026ed80, Construct_DrawPrimitive_Base);

// ---- 0x140278e50 ----------------------------------------------------------
// Initializes a 0x30-byte record and returns it. Field roles are unknown. The
// qwords at +0x0c and +0x24 are unaligned, so the struct is packed.
#pragma pack(push, 1)
struct Record30 {
    std::uint64_t Value_00;
    std::uint32_t Value_08;
    std::int64_t Value_0c;
    std::int32_t Value_14;
    std::int32_t Value_18;
    float Value_1c;
    std::uint8_t Flag_20;
    std::uint8_t Pad_21[3];
    std::uint64_t Value_24;
    std::uint32_t Value_2c;
};
#pragma pack(pop)
static_assert(offsetof(Record30, Value_0c) == 0x0c);
static_assert(offsetof(Record30, Value_14) == 0x14);
static_assert(offsetof(Record30, Value_24) == 0x24);
static_assert(offsetof(Record30, Value_2c) == 0x2c);


// ---- 0x140289050 ----------------------------------------------------------
// 1 when the byte at +0x62 is zero (cmove), else the byte at global
// 0x140b15b20, zero-extended.
std::uint32_t Flag62_Zero_Or_Global_Byte(void* self) {
    auto* owner = static_cast<FlaggedObject*>(self);
    if (owner->Flag_62 == 0) {
        return 1;
    }
    return engine::config::Current_Production_Configuration().Pay_As_You_Go;
}
REIMPL_REPLACE(0x140289050, Flag62_Zero_Or_Global_Byte);

// ---- 0x14028a910 ----------------------------------------------------------
// Dword at +8 of the object returned by 0x14028a7a0 (called with the same
// this), or -1 when that object is null.
struct Object8 {
    std::uint8_t Pad0[8];
    std::int32_t Value_08;
};
static_assert(offsetof(Object8, Value_08) == 0x08);

std::int32_t Lookup_Value08_Or_Minus_One(void* self) {
    void* object = static_cast<void*>(leaf::Next_Mode_Record_PA(self));
    if (object == nullptr) {
        return -1;
    }
    return static_cast<Object8*>(object)->Value_08;
}
REIMPL_REPLACE(0x14028a910, Lookup_Value08_Or_Minus_One);

// ---- 0x14028af80 ----------------------------------------------------------
// True when the pointer at +0x38 is set, the int at +0x18 is 1..4 and not 3,
// and the int at +0x20 is not 1. The +0x18 range test is (value - 1) & ~3 == 0.
struct ModeOwner {
    std::uint8_t Pad0[0x18];
    std::int32_t Mode_18;
    std::uint8_t Pad1[0x20 - 0x1c];
    std::int32_t Field_20;
    std::uint8_t Pad2[0x38 - 0x24];
    void* Object_38;
};
static_assert(offsetof(ModeOwner, Mode_18) == 0x18);
static_assert(offsetof(ModeOwner, Field_20) == 0x20);
static_assert(offsetof(ModeOwner, Object_38) == 0x38);

bool Object38_Mode18_Check(void* self) {
    auto* owner = static_cast<ModeOwner*>(self);
    if (owner->Object_38 == nullptr) {
        return false;
    }
    const auto minus_one = static_cast<std::uint32_t>(owner->Mode_18) - 1u;
    return (minus_one & 0xfffffffcu) == 0 && owner->Mode_18 != 3 && owner->Field_20 != 1;
}
REIMPL_REPLACE(0x14028af80, Object38_Mode18_Check);

// ---- 0x140294a00 ----------------------------------------------------------
// First element of the list whose byte at +0x62 is nonzero, or null. Null
// elements are skipped.
void* First_Flagged62_Element(void* self) {
    auto* list = static_cast<FlaggedObjectList*>(self);
    const auto span = reinterpret_cast<std::intptr_t>(list->End) - reinterpret_cast<std::intptr_t>(list->Begin);
    const auto count = static_cast<std::uint64_t>(span >> 3);
    for (std::uint64_t i = 0; i < count; ++i) {
        FlaggedObject* element = list->Begin[i];
        if (element != nullptr && element->Flag_62 != 0) {
            return element;
        }
    }
    return nullptr;
}
REIMPL_REPLACE(0x140294a00, First_Flagged62_Element);

// ---- 0x140294b80 ----------------------------------------------------------
// Number of non-null elements whose bytes at +0x62 and +0x180 are both nonzero.
// The count is the 32-bit truncation of the byte span shifted by 3.
std::int32_t Count_Flagged62_And_180(void* self) {
    auto* list = static_cast<FlaggedObjectList*>(self);
    const auto span = reinterpret_cast<std::intptr_t>(list->End) - reinterpret_cast<std::intptr_t>(list->Begin);
    const auto count = static_cast<std::int32_t>(span >> 3);
    std::int32_t matches = 0;
    for (std::int32_t i = 0; i < count; ++i) {
        FlaggedObject* element = list->Begin[i];
        if (element != nullptr && element->Flag_62 != 0 && element->Flag_180 != 0) {
            ++matches;
        }
    }
    return matches;
}
REIMPL_REPLACE(0x140294b80, Count_Flagged62_And_180);

// ---- 0x140294dc0 ----------------------------------------------------------
// Element of the 16-byte table at 0x140a16fc0 when the index is below the count
// at 0x140a16fc8. Otherwise the index selects a dword from the table at
// 0x140a16e30, and the element is taken from the object at 0x140a7bca0 with
// Element16_At (leaf_a), a tail call in the original.
void* Table16_Element_Or_Lookup(std::int32_t index) {
    if(index<0)throw std::out_of_range("Player color index");
    if(index<::players::Color_Count())return ::players::Color_At(index);
    return ::players::Fallback_Color(index);
}
REIMPL_REPLACE(0x140294dc0, Table16_Element_Or_Lookup);

}  // namespace

namespace leaf {

bool Target48_Flag30_Or_True_J_Entry(void* self) { return ::Target48_Flag30_Or_True(self); }

// Pointer Begin[index] of slot `group`. Slots are 24 bytes apart, and each
// slot's Begin/End pair sits 16 bytes into its stride. A group above 0x76 (an
// unsigned compare, as in the original) or an index not below the count gives
// null. The count is the 32-bit truncation of the byte span shifted by 3.


}  // namespace leaf

// Untyped entry point for other groups (leaf_api.hpp).
std::uint32_t leaf::Flag62_Zero_Or_Global_Byte(void* self) {
    return ::Flag62_Zero_Or_Global_Byte(self);
}



std::int32_t leaf::Count_Flagged62_And_180(void* self) { return ::Count_Flagged62_And_180(self); }
namespace leaf { void* Construct_DrawPrimitive_Base_Entry(void* self) { return Construct_DrawPrimitive_Base(self); } }  // 0x14026ed80
namespace leaf { void* Forward_Object58_Flag_Entry(void* self, void* passthrough, std::uint8_t flag) { return ::Forward_Object58_Flag(self, passthrough, flag); } }  // 0x140246fb0
namespace leaf { void Forward_Object58_Two_Pointers_Entry(void* self, void* first, void* second) { ::Forward_Object58_Two_Pointers(self, first, second); } }  // 0x140247000
namespace leaf { void* First_Flagged62_Element_Entry(void* self) { return ::First_Flagged62_Element(self); } }  // 0x140294a00
namespace leaf { std::int32_t Lookup_Value08_Or_Minus_One_LE_Entry(void* self) { return ::Lookup_Value08_Or_Minus_One(self); } }  // 0x14028a910
namespace leaf { void Copy_Block48_LS_Entry(void* self, const std::uint32_t* source) { Copy_Block48_Then_Forward_Object40(self, source); } } // 0x140261bd0

namespace players {
void* Lookup_Color(std::int32_t index) { return ::Table16_Element_Or_Lookup(index); }
}
