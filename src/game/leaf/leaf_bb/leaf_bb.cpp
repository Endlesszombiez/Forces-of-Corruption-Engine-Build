#include "game/config/game_constants.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include <bit>
#include "game/foundation/name_references.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/string_case.hpp"
#include "game/render/model_hierarchy.hpp"
// Leaf group bb: small original routines called from many places. Each struct
// below declares only the fields the disassembly touches, at the offsets the
// original uses. Original names are unknown. Routines that could not be
// reproduced exactly are listed in the group report, not written here.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bb/leaf_api_bb.hpp"
#include "game/leaf/leaf_s/leaf_api_s.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_am/leaf_api_am.hpp"
#include "game/leaf/leaf_ac/leaf_api_ac.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_uo/leaf_api_uo.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/leaf/leaf_yo/leaf_api_yo.hpp"
#include "game/leaf/leaf_yz/leaf_api_yz.hpp"

namespace {

// ---- layouts ----------------------------------------------------------------

// std::string as stored at +0x18 of an object: a 16-byte buffer (holding a
// char* in its first 8 bytes once the capacity is 0x10 or more), size at +0x28
// and capacity at +0x30.
struct NamedObject {
    std::uint8_t Pad0[0x18];
    char Buf_18[0x10];
    std::uint64_t Size_28;
    std::uint64_t Capacity_30;
};
static_assert(offsetof(NamedObject, Buf_18) == 0x18);
static_assert(offsetof(NamedObject, Size_28) == 0x28);
static_assert(offsetof(NamedObject, Capacity_30) == 0x30);

// The C string of the string at +0x18: the inline buffer, or the heap pointer
// stored in it when the capacity is at least 0x10 (the original's `0xf < cap`).
const char* String_CStr(const NamedObject* object) {
    if (object->Capacity_30 >= 0x10) {
        return *reinterpret_cast<const char* const*>(object->Buf_18);
    }
    return object->Buf_18;
}

// Manager with a vector of object pointers: begin at +0x1a98, end at +0x1aa0.
struct NameLookupManager {
    std::uint8_t Pad0[0x1a98];
    NamedObject** Begin_1a98;
    NamedObject** End_1aa0;
};
static_assert(offsetof(NameLookupManager, Begin_1a98) == 0x1a98);
static_assert(offsetof(NameLookupManager, End_1aa0) == 0x1aa0);

// Owner with the name list manager at +0x18.
struct NameLookupOwner {
    std::uint8_t Pad0[0x18];
    NameLookupManager* Manager_18;
};
static_assert(offsetof(NameLookupOwner, Manager_18) == 0x18);

// Cycle state: enable byte at +0x114, index at +0x118, count at +0x11c and a
// direction byte at +0x120.
struct CycleState {
    std::uint8_t Pad0[0x114];
    std::uint8_t Enabled_114;
    std::uint8_t Pad115[0x3];
    std::int32_t Index_118;
    std::int32_t Count_11c;
    std::uint8_t Reverse_120;
};
static_assert(offsetof(CycleState, Enabled_114) == 0x114);
static_assert(offsetof(CycleState, Index_118) == 0x118);
static_assert(offsetof(CycleState, Count_11c) == 0x11c);
static_assert(offsetof(CycleState, Reverse_120) == 0x120);

// Object whose state is at +0x48.
struct StateObject {
    std::uint8_t Pad0[0x48];
    std::int32_t State_48;
};
static_assert(offsetof(StateObject, State_48) == 0x48);

// The manager at 0x140b15418 with an int counter at +0x10.
struct CounterObject {
    std::uint8_t Pad0[0x10];
    std::int32_t Value_10;
};
static_assert(offsetof(CounterObject, Value_10) == 0x10);

// Owner with a state object at +0x20 and bounds at +0x58, +0x5c and +0x68.
struct FractionOwner {
    std::uint8_t Pad0[0x20];
    StateObject* State_20;
    std::uint8_t Pad28[0x30];
    std::int32_t Max_58;
    std::int32_t Other_5c;
    std::uint8_t Pad60[0x8];
    std::int32_t Min_68;
};
static_assert(offsetof(FractionOwner, State_20) == 0x20);
static_assert(offsetof(FractionOwner, Max_58) == 0x58);
static_assert(offsetof(FractionOwner, Other_5c) == 0x5c);
static_assert(offsetof(FractionOwner, Min_68) == 0x68);

// Child object at +0xc0 with a qword at +0x50.
struct FlagChild {
    std::uint8_t Pad0[0x50];
    std::uint64_t Value_50;
};
static_assert(offsetof(FlagChild, Value_50) == 0x50);

struct ByteFlagOwner {
    std::uint8_t Pad0[0xc0];
    FlagChild* Child_c0;
    std::uint8_t Pad_c8[0x333 - 0xc8];
    std::uint8_t Byte_333;
    std::uint8_t Pad334[0x2];
    std::uint8_t Byte_336;
    std::uint8_t Pad337[0x3a0 - 0x337];
    std::uint8_t Flags_3a0;
};
static_assert(offsetof(ByteFlagOwner, Child_c0) == 0xc0);
static_assert(offsetof(ByteFlagOwner, Byte_333) == 0x333);
static_assert(offsetof(ByteFlagOwner, Byte_336) == 0x336);
static_assert(offsetof(ByteFlagOwner, Flags_3a0) == 0x3a0);

// Object with a mask at +0x1648, a flag byte at +0x13 and a float at +0x23ec.
struct MaskObject {
    std::uint8_t Pad0[0x13];
    std::uint8_t Byte_13;
    std::uint8_t Pad14[0x1648 - 0x14];
    std::uint64_t Mask_1648;
    std::uint8_t Pad1650[0x23ec - 0x1650];
    float Float_23ec;
};
static_assert(offsetof(MaskObject, Byte_13) == 0x13);
static_assert(offsetof(MaskObject, Mask_1648) == 0x1648);
static_assert(offsetof(MaskObject, Float_23ec) == 0x23ec);

// Node with two links at +0x8 and +0x10 (both must be null).
struct NodePair {
    std::uint8_t Pad0[0x8];
    void* Next_8;
    void* Next_10;
};
static_assert(offsetof(NodePair, Next_10) == 0x10);

struct MaskOwner {
    std::uint8_t Pad0[0x150];
    NodePair* Node_150;
    std::uint8_t Pad158[0x298 - 0x158];
    MaskObject* Object_298;
    std::uint8_t Pad2a0[0x387 - 0x2a0];
    std::uint8_t Byte_387;
    std::uint8_t Pad388[0x3a2 - 0x388];
    std::uint8_t Flags_3a2;
};
static_assert(offsetof(MaskOwner, Node_150) == 0x150);
static_assert(offsetof(MaskOwner, Object_298) == 0x298);
static_assert(offsetof(MaskOwner, Byte_387) == 0x387);
static_assert(offsetof(MaskOwner, Flags_3a2) == 0x3a2);

// Link object with three uint32 coordinates at +0x78, +0x7c and +0x80 and the
// link world at +0x2a0.
struct LinkObject {
    std::uint8_t Pad0[0x78];
    std::uint32_t X_78;
    std::uint32_t Y_7c;
    std::uint32_t Z_80;
    std::uint8_t Pad84[0x2a0 - 0x84];
    void* World_2a0;
};
static_assert(offsetof(LinkObject, X_78) == 0x78);
static_assert(offsetof(LinkObject, World_2a0) == 0x2a0);

// Child with a gate byte at +0xa4 and a float at +0x1d6c.
struct GatedChild {
    std::uint8_t Pad0[0xa4];
    std::uint8_t Gate_a4;
    std::uint8_t Pad_a5[0x1d6c - 0xa5];
    float Value_1d6c;
};
static_assert(offsetof(GatedChild, Gate_a4) == 0xa4);
static_assert(offsetof(GatedChild, Value_1d6c) == 0x1d6c);

struct GatedOwner {
    std::uint8_t Pad0[0x298];
    GatedChild* Child_298;
};
static_assert(offsetof(GatedOwner, Child_298) == 0x298);

// Bone link: the three floats are copied from the link's coordinate fields.
// Object with flags at +0x41, +0x55 and +0x6b.
struct ChildArrayFlags {
    std::uint8_t Pad0[0x41];
    std::uint8_t Byte_41;
    std::uint8_t Pad42[0x55 - 0x42];
    std::uint8_t Byte_55;
    std::uint8_t Pad56[0x6b - 0x56];
    std::uint8_t Byte_6b;
};
static_assert(offsetof(ChildArrayFlags, Byte_41) == 0x41);
static_assert(offsetof(ChildArrayFlags, Byte_55) == 0x55);
static_assert(offsetof(ChildArrayFlags, Byte_6b) == 0x6b);

// Array of child pointers at +0x278 with a signed byte count at +0x288 and a
// flags object at +0x298.
struct ChildArrayOwner {
    std::uint8_t Pad0[0x278];
    void** Children_278;
    std::uint8_t Pad280[0x288 - 0x280];
    std::int8_t Count_288;
    std::uint8_t Pad289[0x298 - 0x289];
    ChildArrayFlags* Flags_298;
};
static_assert(offsetof(ChildArrayOwner, Children_278) == 0x278);
static_assert(offsetof(ChildArrayOwner, Count_288) == 0x288);
static_assert(offsetof(ChildArrayOwner, Flags_298) == 0x298);

// Holder with an object pointer at +0xf0.
struct LinkHolder {
    std::uint8_t Pad0[0xf0];
    void* Object_f0;
};
static_assert(offsetof(LinkHolder, Object_f0) == 0xf0);

// Object with an int at +0x2cc.
struct ChildWithInt {
    std::uint8_t Pad0[0x2cc];
    std::int32_t Int_2cc;
};
static_assert(offsetof(ChildWithInt, Int_2cc) == 0x2cc);

// Object with a byte at +0x28e.
struct ChildWithByte {
    std::uint8_t Pad0[0x28e];
    std::uint8_t Byte_28e;
};
static_assert(offsetof(ChildWithByte, Byte_28e) == 0x28e);

// Owner with a byte-holding child at +0xa8 and an int-holding child at +0x100.
struct FlagPairOwner {
    std::uint8_t Pad0[0xa8];
    ChildWithByte* Child_a8;
    std::uint8_t Pad_b0[0x100 - 0xb0];
    ChildWithInt* Child_100;
};
static_assert(offsetof(FlagPairOwner, Child_a8) == 0xa8);
static_assert(offsetof(FlagPairOwner, Child_100) == 0x100);

// Owner with a sub object at +0x100 (the call receives it at +0x8) and a byte
// at +0x36f.
struct ChildPointerOwner {
    std::uint8_t Pad0[0x100];
    void* Child_100;
    std::uint8_t Pad108[0x36f - 0x108];
    std::uint8_t Byte_36f;
};
static_assert(offsetof(ChildPointerOwner, Child_100) == 0x100);
static_assert(offsetof(ChildPointerOwner, Byte_36f) == 0x36f);

// Object at +0xf8 with flags at +0x381, +0x382 and +0x388.
struct TailObject {
    std::uint8_t Pad0[0xf8];
    void* Child_f8;
    std::uint8_t Pad100[0x381 - 0x100];
    std::uint8_t Byte_381;
    std::uint8_t Byte_382;
    std::uint8_t Pad383[0x388 - 0x383];
    std::uint8_t Byte_388;
};
static_assert(offsetof(TailObject, Child_f8) == 0xf8);
static_assert(offsetof(TailObject, Byte_381) == 0x381);
static_assert(offsetof(TailObject, Byte_388) == 0x388);

// Owner with an object at +0x2b0 and a flag byte at +0x3a7.
struct TailOwner {
    std::uint8_t Pad0[0x2b0];
    TailObject* Object_2b0;
    std::uint8_t Pad2b8[0x3a7 - 0x2b8];
    std::uint8_t Byte_3a7;
};
static_assert(offsetof(TailOwner, Object_2b0) == 0x2b0);
static_assert(offsetof(TailOwner, Byte_3a7) == 0x3a7);

// Child with a float at +0x8c.
struct FloatChild {
    std::uint8_t Pad0[0x8c];
    float Float_8c;
};
static_assert(offsetof(FloatChild, Float_8c) == 0x8c);

// Owner with a float child at +0x100.
struct FloatChildOwner {
    std::uint8_t Pad0[0x100];
    FloatChild* Child_100;
};
static_assert(offsetof(FloatChildOwner, Child_100) == 0x100);

// Child with three uint32 values at +0x18, +0x1c and +0x20.
struct Vec3Child {
    std::uint8_t Pad0[0x18];
    std::uint32_t X_18;
    std::uint32_t Y_1c;
    std::uint32_t Z_20;
};
static_assert(offsetof(Vec3Child, X_18) == 0x18);
static_assert(offsetof(Vec3Child, Z_20) == 0x20);

// Owner with a vec3 child at +0x1a8.
struct Vec3Owner {
    std::uint8_t Pad0[0x1a8];
    Vec3Child* Child_1a8;
};
static_assert(offsetof(Vec3Owner, Child_1a8) == 0x1a8);

// Event data fields +0x48..+0x58.
struct EventFields {
    std::uint8_t Pad0[0x48];
    std::uint32_t Field_48;
    std::uint32_t Field_4c;
    std::uint32_t Field_50;
    std::uint32_t Field_54;
    std::uint8_t Field_58;
};
static_assert(offsetof(EventFields, Field_48) == 0x48);
static_assert(offsetof(EventFields, Field_54) == 0x54);
static_assert(offsetof(EventFields, Field_58) == 0x58);

// ---- helpers ----------------------------------------------------------------

using Get_Process_Heap_Fn = void* (*)();
using Heap_Free_Fn = std::int32_t (*)(void*, std::uint32_t, void*);

// Releases the buffer held by the global at ptr_va: operator delete, or
// HeapFree on the process heap when bit 31 of the flag at flag_va is set. Then
// the flag keeps only bit 31, the pointer is cleared and the count at count_va
// is zeroed. Nothing happens when the pointer is null.

}  // namespace

namespace leaf {

// Original name unknown. Returns 20 times the float from 0x140373b50, which
// is called with the same this.
float Scale_Callee_Float_By_20(void* self) {
    return static_cast<float>(leaf::Get_Type_Footprint_YZ(self)) * 20.0f;
}

// Original name unknown. The two static buffers are released in turn.
void Release_Two_Static_Buffers() {
    foundation::Clear_Name_Reference_Registries();
}

// Original name unknown. Walks the first list (count at 0x140a28580) with
// 0x1404c4ec0 and the second (count at 0x140a28598) with 0x1404c4e30. The
// counts are read once, the list pointers on every pass.
void Call_Entries_Of_Two_Lists() {
    foundation::Resolve_All_Primary_Name_References();
}

// Original name unknown. Linear search of the name list of owner->Manager_18
// with a case-insensitive compare (0x140775fec is _stricmp). A null name
// returns null.
void* Find_Named_Object_In_Manager(void* self, const char* name) {
    if (name == nullptr) {
        return nullptr;
    }
    auto* owner = static_cast<NameLookupOwner*>(self);
    NameLookupManager* manager = owner->Manager_18;
    for (NamedObject** it = manager->Begin_1a98; it != manager->End_1aa0; ++it) {
        NamedObject* entry = *it;
        if (entry != nullptr &&
            foundation::Compare_Case_Insensitive(name, String_CStr(entry)) == 0) {
            return entry;
        }
    }
    return nullptr;
}

// Original name unknown. Accessor for the string at +0x18 (c_str of a member).
const char* Get_Name_CStr(void* self) {
    return String_CStr(static_cast<NamedObject*>(self));
}

// Original name unknown. Steps the wrapping index when enabled and the count is
// non-zero. The reverse direction keeps the original's rule: a positive index
// is used as the base, otherwise the count; then index = base - 1. The forward
// direction increments and wraps to 0 at the count. Then 0x14037f6f0 runs with
// self (it writes rdx and r8 before reading them, so they are not arguments).
void Step_Cycle_Index(void* self) {
    auto* state = static_cast<CycleState*>(self);
    if (state->Enabled_114 == 0) {
        return;
    }
    const std::int32_t count = state->Count_11c;
    if (count == 0) {
        return;
    }
    if (state->Reverse_120 != 0) {
        std::int32_t base = count;
        if (state->Index_118 > 0) {
            base = state->Index_118;
        }
        state->Index_118 = base - 1;
    } else {
        std::int32_t next = static_cast<std::int32_t>(static_cast<std::uint32_t>(state->Index_118) + 1u);
        if (count <= next) {
            next = 0;
        }
        state->Index_118 = next;
    }
    leaf::Update_Line_Segments_CF(self);
}

// Original name unknown. Returns 0.0 when the state is outside 5..10, 1.0 when
// both bounds are zero, otherwise (counter - min) / ((max - min) + counter)
// where the counter is the int at +0x10 of the manager at 0x140b15418 (0 when
// there is no manager).
float Fraction_Of_Counter(void* self) {
    auto* owner = static_cast<FractionOwner*>(self);
    if (owner->State_20 == nullptr ||
        static_cast<std::uint32_t>(owner->State_20->State_48 - 5) > 5u) {
        return 0.0f;
    }
    if (owner->Max_58 == 0 && owner->Other_5c == 0) {
        return 1.0f;
    }
    void* manager = *engine::modes::Manager_Field<void*,0x38>();
    std::int32_t counter = 0;
    if (manager != nullptr) {
        counter = static_cast<CounterObject*>(manager)->Value_10;
    }
    const std::int32_t numerator = counter - owner->Min_68;
    const std::int32_t denominator = (owner->Max_58 - owner->Min_68) + counter;
    return static_cast<float>(numerator) / static_cast<float>(denominator);
}

// Original name unknown. False when the byte at +0x333 is 0xff or bit 1 of
// +0x3a0 is set. True when the byte at +0x336 is 0xff. Otherwise true only when
// the qword at +0x50 of the child at +0xc0 is zero.
bool Check_Byte_Flags_And_Child(void* self) {
    auto* owner = static_cast<ByteFlagOwner*>(self);
    if (owner->Byte_333 == 0xff || (owner->Flags_3a0 & 2) != 0) {
        return false;
    }
    if (owner->Byte_336 == 0xff) {
        return true;
    }
    return owner->Child_c0->Value_50 == 0;
}

// Original name unknown. True when the mask at object+0x1648 (object at +0x298)
// overlaps mask, bit 3 of +0x3a2 is clear, the byte at +0x387 is 0xff, the float
// at +0x23ec is not positive, the byte at +0x13 is zero, and the node at +0x150
// (if any) has null links at +0x8 and +0x10. The float test is `!(x > 0)`, so a
// NaN passes, as the original's ja branch does.
bool Test_Mask_And_Flags(void* self, std::uint64_t mask) {
    auto* owner = static_cast<MaskOwner*>(self);
    MaskObject* object = owner->Object_298;
    if ((object->Mask_1648 & mask) == 0) {
        return false;
    }
    if ((owner->Flags_3a2 & 8) != 0 || owner->Byte_387 != 0xff) {
        return false;
    }
    if (object->Float_23ec > 0.0f || object->Byte_13 != 0) {
        return false;
    }
    NodePair* node = owner->Node_150;
    if (node == nullptr) {
        return true;
    }
    return node->Next_8 == nullptr && node->Next_10 == nullptr;
}

// Original name unknown. Calls virtual slot 0x228 of the manager at
// 0x140b15418 (dereferenced without a check, as in the original). When the
// result is non-null, 0x140426140 runs with the result and self and its rax is
// returned; otherwise 0.
std::int64_t Forward_Manager_Target_To_Tail(void* self) {
    void* manager = *engine::modes::Manager_Field<void*,0x38>();
    using Manager_Target_Fn = void* (*)(void*);
    void** vtable = *static_cast<void***>(manager);
    void* target = reinterpret_cast<Manager_Target_Fn>(vtable[0x228 / 8])(manager);
    if (target == nullptr) {
        return 0;
    }
    return reinterpret_cast<std::int64_t>(leaf::Find_Group_For_Object_BX(target, self));
}

// Original name unknown. Returns 0 when the child's gate byte at +0xa4 is zero.
// Otherwise the mode is the int from virtual slot 0xe0 of the manager at
// 0x140b15418, or the global int at 0x140b153fc when there is no manager. A
// mode other than 1 returns the child's float at +0x1d6c; mode 1 tail-calls
// 0x1403722a0 with the child and self.
float Manager_Gated_Value(void* self) {
    auto* owner = static_cast<GatedOwner*>(self);
    if (owner->Child_298->Gate_a4 == 0) {
        return 0.0f;
    }
    std::int32_t mode;
    void* manager = *engine::modes::Manager_Field<void*,0x38>();
    if (manager != nullptr) {
        using Mode_Fn = std::int32_t (*)(void*);
        void** vtable = *static_cast<void***>(manager);
        mode = reinterpret_cast<Mode_Fn>(vtable[0xe0 / 8])(manager);
    } else {
        mode = *engine::modes::Manager_Field<std::int32_t,0x1c>();
    }
    GatedChild* child = owner->Child_298;  // re-read after the manager call
    if (mode != 1) {
        return child->Value_1d6c;
    }
    return static_cast<float>(leaf::Scale_By_Lookup_Or_One(child, reinterpret_cast<std::uintptr_t>(self)));
}

// Original name unknown. Copies the three uint32 coordinates at +0x78..+0x80 to
// out. When the link world at +0x2a0 exists and 0x14012d2a0 finds the
// "HP_trac_bone" link in it, 0x14012d2c0 fills a 3x4 matrix, and the translation
// column (elements 3, 7 and 11) replaces out (as raw 32-bit values).
void Read_Link_Bone_Position(void* self, std::uint32_t* out) {
    auto* link = static_cast<LinkObject*>(self);
    out[0] = link->X_78;
    out[1] = link->Y_7c;
    out[2] = link->Z_80;
    if (link->World_2a0 == nullptr) {
        return;
    }
    void* world = game::Get_Hierarchy_Model( link->World_2a0);
    if (world == nullptr) {
        return;
    }
    constexpr char bone_name[] = "HP_trac_bone";
    const std::int32_t index = static_cast<std::int32_t>(leaf::Find_Owner_String_Index_RW(world, bone_name));
    if (index < 0) {
        return;
    }
    float matrix[12] = {};
    if (!static_cast<bool>(leaf::alHModel_Copy_Matrix_NF(world, index, matrix))) {
        return;
    }
    std::memcpy(&out[0], &matrix[3], sizeof(float));
    std::memcpy(&out[1], &matrix[7], sizeof(float));
    std::memcpy(&out[2], &matrix[11], sizeof(float));
}

// Original name unknown. Calls virtual slot 0xb0 on each child of the array at
// +0x278 (count re-read each pass) and returns true on the first non-zero
// result. Otherwise the flags object at +0x298: null is false; byte +0x55 equal
// to 1 is true; false when +0x41 or +0x6b is zero; else true.
bool Any_Child_Or_Owner_Flag(void* self) {
    auto* owner = static_cast<ChildArrayOwner*>(self);
    using Child_Fn = std::uint8_t (*)(void*);
    for (std::int32_t i = 0; i < owner->Count_288; ++i) {
        void* child = owner->Children_278[i];
        void** vtable = *static_cast<void***>(child);
        if (reinterpret_cast<Child_Fn>(vtable[0xb0 / 8])(child) != 0) {
            return true;
        }
    }
    ChildArrayFlags* flags = owner->Flags_298;
    if (flags == nullptr) {
        return false;
    }
    if (flags->Byte_55 == 1) {
        return true;
    }
    if (flags->Byte_41 == 0 || flags->Byte_6b == 0) {
        return false;
    }
    return true;
}

// Original name unknown. When the int at +0x2cc of the object at +0x100 is
// non-zero, returns 1. Otherwise returns the byte at +0x28e of the object at
// +0xa8, or 0 when that object is null. The original's al is a bool on the first
// path and a byte on the second; uint32 is declared because the byte path is
// zero-extended.
std::uint32_t Owner_Flag_Or_Zero(void* self) {
    auto* owner = static_cast<FlagPairOwner*>(self);
    ChildWithInt* primary = owner->Child_100;
    if (primary != nullptr && primary->Int_2cc != 0) {
        return 1;
    }
    ChildWithByte* secondary = owner->Child_a8;
    if (secondary == nullptr) {
        return 0;
    }
    return secondary->Byte_28e;
}

// The linked component at +0xf0 is sensor-jammed while its nonnegative
// timestamp at +0x194 is within the configured jamming duration.
bool Link_Ratio_Check(void* self) {
    auto* holder = static_cast<LinkHolder*>(self);
    if (holder->Object_f0 == nullptr) {
        return false;
    }
    // The linked component records the last sensor-jamming frame at +0x194.
    // Preserve signed invalid stamps and unsigned-wrapping frame subtraction.
    std::int32_t stamp;std::memcpy(&stamp,static_cast<unsigned char*>(holder->Object_f0)+0x194,sizeof stamp);
    if(stamp<0)return false;
    const auto elapsed=*engine::simulation::Synchronizer_Field<std::uint32_t,0>()-static_cast<std::uint32_t>(stamp);
    const auto seconds=static_cast<float>(std::bit_cast<std::int32_t>(elapsed))/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
    return seconds<*engine::config::Game_Constants_Field<float,0x12090>();
}

// Original name unknown. Calls 0x14037d0d0 with the sub object at +0x8 of the
// child at +0x100, when that child is non-null. Then, when the byte at +0x36f
// is not 0xff, calls virtual slot 2 with argument 0x3d and tail-calls
// 0x140501860 on a non-null result.
void Forward_Child_Then_Slot(void* self) {
    auto* owner = static_cast<ChildPointerOwner*>(self);
    if (owner->Child_100 != nullptr) {
        leaf::Refresh_Abilities_UU(static_cast<std::uint8_t*>(owner->Child_100) + 8);
    }
    if (owner->Byte_36f == 0xff) {
        return;
    }
    using Slot_Fn = void* (*)(void*, std::int32_t);
    void** vtable = *static_cast<void***>(self);
    void* result = reinterpret_cast<Slot_Fn>(vtable[2])(self, 0x3d);
    if (result != nullptr) {
        leaf::Apply_Owner_Render_Color_YO(result);
    }
}

// Original name unknown. When the owner's byte at +0x3a7 is set and the object
// at +0x2b0 is non-null, and its child at +0xf8 is non-null and its flags at
// +0x381, +0x382 or +0x388 are not all 0xff, tail-calls 0x14037a8d0 with the
// child, the object, self and a zero byte, and returns its rax. Otherwise 0.
std::uint64_t Forward_Object_Tail(void* self) {
    auto* owner = static_cast<TailOwner*>(self);
    if (owner->Byte_3a7 == 0) {
        return 0;
    }
    TailObject* object = owner->Object_2b0;
    if (object == nullptr) {
        return 0;
    }
    if (object->Byte_381 == 0xff && object->Byte_382 == 0xff && object->Byte_388 == 0xff) {
        return 0;
    }
    if (object->Child_f8 == nullptr) {
        return 0;
    }
    return static_cast<std::uint64_t>(leaf::Remove_And_Reset_Object_UO(object->Child_f8, object, self, std::uint8_t{0}));
}

// Original name unknown. Stores value as the float at +0x8c of the child at
// +0x100, when that child is non-null.
void Set_Float_8c_Of_Child(void* self, float value) {
    auto* owner = static_cast<FloatChildOwner*>(self);
    if (owner->Child_100 != nullptr) {
        owner->Child_100->Float_8c = value;
    }
}

// Original name unknown. Copies three uint32 values from src to +0x18, +0x1c
// and +0x20 of the child at +0x1a8, when that child is non-null.
void Copy_Vec3_To_Child_18(void* self, const std::uint32_t* src) {
    auto* owner = static_cast<Vec3Owner*>(self);
    Vec3Child* dest = owner->Child_1a8;
    if (dest != nullptr) {
        dest->X_18 = src[0];
        dest->Y_1c = src[1];
        dest->Z_20 = src[2];
    }
}

// Original name unknown. Copies three uint32 values from src to +0x48, +0x4c
// and +0x50, then stores c at +0x54 and d at +0x58. Probably a setter of the
// event data (its callers are the move-to-position events).
void Set_Event_Fields_48(void* self, const std::uint32_t* src, std::uint32_t c, std::uint8_t d) {
    auto* fields = static_cast<EventFields*>(self);
    fields->Field_48 = src[0];
    fields->Field_4c = src[1];
    fields->Field_50 = src[2];
    fields->Field_54 = c;
    fields->Field_58 = d;
}

}  // namespace leaf

REIMPL_REPLACE(0x140373b10, leaf::Scale_Callee_Float_By_20);
REIMPL_REPLACE(0x140378ac0, leaf::Release_Two_Static_Buffers);
REIMPL_REPLACE(0x140378dd0, leaf::Call_Entries_Of_Two_Lists);
REIMPL_REPLACE(0x14037bd90, leaf::Find_Named_Object_In_Manager);
REIMPL_REPLACE(0x14037bf40, leaf::Get_Name_CStr);
REIMPL_REPLACE(0x140380110, leaf::Step_Cycle_Index);
REIMPL_REPLACE(0x140385c00, leaf::Fraction_Of_Counter);
REIMPL_REPLACE(0x14038e360, leaf::Check_Byte_Flags_And_Child);
REIMPL_REPLACE(0x140395c10, leaf::Test_Mask_And_Flags);
REIMPL_REPLACE(0x140397260, leaf::Forward_Manager_Target_To_Tail);
REIMPL_REPLACE(0x1403979d0, leaf::Manager_Gated_Value);
REIMPL_REPLACE(0x140397b60, leaf::Read_Link_Bone_Position);
REIMPL_REPLACE(0x14039ac80, leaf::Any_Child_Or_Owner_Flag);
REIMPL_REPLACE(0x14039ad10, leaf::Owner_Flag_Or_Zero);
REIMPL_REPLACE(0x14039b2f0, leaf::Link_Ratio_Check);
REIMPL_REPLACE(0x14039fc40, leaf::Forward_Child_Then_Slot);
REIMPL_REPLACE(0x1403a56b0, leaf::Forward_Object_Tail);
REIMPL_REPLACE(0x1403a7b90, leaf::Set_Float_8c_Of_Child);
REIMPL_REPLACE(0x1403a8b40, leaf::Copy_Vec3_To_Child_18);
REIMPL_REPLACE(0x1403ad330, leaf::Set_Event_Fields_48);
