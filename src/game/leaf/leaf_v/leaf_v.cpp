#include "game/modes/planet_connections.hpp"
#include "game/ai/conflict_evaluation.hpp"
#include "game/gameobject/animation_state.hpp"
#include "game/leaf/leaf_v/configuration_flags.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/audio/timed_streams.hpp"
#include "game/statics/msvc_stl.hpp"
// Leaf group v: small original routines called from many places. Each struct
// below declares only the fields the disassembly touches, at the offsets the
// original uses. Original names are unknown unless noted. Routines that could
// not be reproduced exactly are listed in the group report, not written here.
#include "game/players/registry_access.hpp"
#include <bit>
#include <cstddef>
#include <cstdint>

#include "core/hook.hpp"
#include "leaf_api_v.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_jl/leaf_api_jl.hpp"
#include "game/leaf/leaf_bz/leaf_api_bz.hpp"
#include "game/leaf/leaf_jq/leaf_api_jq.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_uz/leaf_api_uz.hpp"
#include "game/leaf/leaf_vm/leaf_api_vm.hpp"
#include "game/leaf/leaf_xn/leaf_api_xn.hpp"
#include "game/leaf/leaf_yr/leaf_api_yr.hpp"
#include "game/leaf/leaf_zi/leaf_api_zi.hpp"

namespace {

// ---- 0x14021d0b0 ----------------------------------------------------------
// Original name unknown. When the flag byte at +0 is set, passes the provider
// at +0xff8 and the float argument to the Miles 3D rolloff setter (0x1407fdbd8),
// then stores the float at +0x1028. Nothing happens when the flag is clear.
using Set3DRolloffFactorFn = void (*)(void* provider, float factor);
constexpr reimpl::Import kAilSet3DRolloffFactor = reimpl::Import::mss64_AIL_set_3D_rolloff_factor;

struct Sound3DState {
    std::uint8_t Enabled_00;
    std::uint8_t Pad1[0xff7];
    void* Provider_ff8;
    std::uint8_t Pad1000[0x28];
    float Rolloff_1028;
};
static_assert(offsetof(Sound3DState, Provider_ff8) == 0xff8);
static_assert(offsetof(Sound3DState, Rolloff_1028) == 0x1028);

void Set_Sound3D_Rolloff_Store(void* self, float factor) {
    auto* state = static_cast<Sound3DState*>(self);
    if (state->Enabled_00 == 0) {
        return;
    }
    (*reimpl::at<Set3DRolloffFactorFn>(kAilSet3DRolloffFactor))(state->Provider_ff8, factor);
    state->Rolloff_1028 = factor;
}
REIMPL_REPLACE(0x14021d0b0, Set_Sound3D_Rolloff_Store);

// ---- 0x14022bf10 (leaf::Pause_And_Close_Stream_Pair) ----------------------
// Miles stream pause (0x1407fdb08, pause flag 1) followed by close
// (0x1407fdc20), applied to two stream slots.
using AilPauseStreamFn = void (*)(void* stream, std::int32_t pause);
using AilCloseStreamFn = void (*)(void* stream);
constexpr reimpl::Import kAilPauseStream = reimpl::Import::mss64_AIL_pause_stream;
constexpr reimpl::Import kAilCloseStream = reimpl::Import::mss64_AIL_close_stream;

struct StreamPairState {
    std::uint64_t Check_00;
    std::uint8_t Pad08[0x10];
    void* Stream_18;
    std::uint8_t Pad20[0x8];
    std::uint32_t Dword_28;
    std::uint8_t Byte_2c;
    std::uint8_t Pad2d[0x3];
    std::uint32_t Dword_30;
    std::uint8_t Pad34[0x4];
    void* Stream_38;
    std::uint8_t Pad40[0x8];
    std::uint32_t Dword_48;
    std::uint8_t Byte_4c;
    std::uint8_t Pad4d[0x3];
    std::uint32_t Dword_50;
};
static_assert(offsetof(StreamPairState, Stream_18) == 0x18);
static_assert(offsetof(StreamPairState, Dword_28) == 0x28);
static_assert(offsetof(StreamPairState, Byte_2c) == 0x2c);
static_assert(offsetof(StreamPairState, Dword_30) == 0x30);
static_assert(offsetof(StreamPairState, Stream_38) == 0x38);
static_assert(offsetof(StreamPairState, Dword_48) == 0x48);
static_assert(offsetof(StreamPairState, Byte_4c) == 0x4c);
static_assert(offsetof(StreamPairState, Dword_50) == 0x50);

void Pause_And_Close_One_Stream(void* stream) {
    audio::Miles_Streams().Pause(stream, 1);
    audio::Miles_Streams().Close(stream);
}

// ---- 0x1402308d0 ----------------------------------------------------------
// Original name unknown. Copies the 0x1c-byte entry at index (signed, scaled
// by 0x1c) of the array at owner+0x90 into `out`, and returns `out`.
struct Entry28 {
    std::uint32_t Words[7];
};
static_assert(sizeof(Entry28) == 0x1c);

struct Entry28Owner {
    std::uint8_t Pad0[0x90];
    Entry28* Begin_90;
};
static_assert(offsetof(Entry28Owner, Begin_90) == 0x90);

Entry28* Copy_Entry28_At_Index(void* self, Entry28* out, std::int32_t index) {
    auto* owner = static_cast<Entry28Owner*>(self);
    *out = owner->Begin_90[index];
    return out;
}
REIMPL_REPLACE(0x1402308d0, Copy_Entry28_At_Index);

// ---- 0x140239660 ----------------------------------------------------------
// Original name unknown. Recursively releases a chain of 0x80-byte nodes that
// starts at `node` and ends at the first node whose flag byte at +0x19 is set.
// Each node first releases its child at +0x10 (with the same two extra
// arguments), then clears +0x78, runs the helper 0x1402396e0 on its member at
// +0x28, and frees itself with the sized delete (0x140769c94, size 0x80).
struct ChainNode {
    ChainNode* Next_00;
    std::uint8_t Pad08[0x8];
    ChainNode* Child_10;
    std::uint8_t Pad18;
    std::uint8_t Flag_19;
    std::uint8_t Pad1a[0xe];
    std::uint8_t Member_28[0x50];
    std::uint64_t Zero_78;
};
static_assert(sizeof(ChainNode) == 0x80);
static_assert(offsetof(ChainNode, Child_10) == 0x10);
static_assert(offsetof(ChainNode, Flag_19) == 0x19);
static_assert(offsetof(ChainNode, Member_28) == 0x28);
static_assert(offsetof(ChainNode, Zero_78) == 0x78);



// ---- 0x1402618e0 and 0x140261a80 ------------------------------------------
// Both work on the sub-object at owner+0x40, whose dwords at +0x44 (zeroed),
// +0x48 and +0x4c hold float values in the setter.
struct Sub44 {
    std::uint8_t Pad0[0x44];
    std::uint32_t Zero_44;
    std::uint32_t Bits_48;
    std::uint32_t Bits_4c;
};
static_assert(offsetof(Sub44, Zero_44) == 0x44);
static_assert(offsetof(Sub44, Bits_48) == 0x48);
static_assert(offsetof(Sub44, Bits_4c) == 0x4c);

struct SubHolder40 {
    std::uint8_t Pad0[0x40];
    Sub44* Sub_40;
};
static_assert(offsetof(SubHolder40, Sub_40) == 0x40);

// Original name unknown. Writes the dwords at sub+0x48 and sub+0x4c to *out1 and
// *out2 when those pointers are non-null.
void Read_Sub_Words_48_4c(void* self, std::uint32_t* out1, std::uint32_t* out2) {
    Sub44* sub = static_cast<SubHolder40*>(self)->Sub_40;
    if (out1 != nullptr) {
        *out1 = sub->Bits_48;
    }
    if (out2 != nullptr) {
        *out2 = sub->Bits_4c;
    }
}
REIMPL_REPLACE(0x1402618e0, Read_Sub_Words_48_4c);

// Original name unknown. Stores the two float arguments in the sub-object,
// clears +0x44, then calls 0x140141260 and tail-calls 0x1401417c0 on it.
void Set_Sub_Floats_And_Refresh(void* self, float a, float b) {
    Sub44* sub = static_cast<SubHolder40*>(self)->Sub_40;
    sub->Bits_48 = std::bit_cast<std::uint32_t>(a);
    sub->Bits_4c = std::bit_cast<std::uint32_t>(b);
    sub->Zero_44 = 0;
    leaf::Dispatch_Box_Layout_By_Mode(static_cast<void*>(sub));
    leaf::Update_Camera_Frusta_QP(static_cast<void*>(sub));
}
REIMPL_REPLACE(0x140261a80, Set_Sub_Floats_And_Refresh);

// ---- 0x14027b4f0 ----------------------------------------------------------
// Original name unknown. True for the type codes 5 + {0, 0x14, 0x15, 0x1a,
// 0x1c, 0x1d, 0x1e, 0x20, 0x21, 0x22, 0x23, 0x28, 0x29, 0x2a, 0x3a, 0x3b}
// (the jump table at 0x140000000 + 0x27b520 maps the code to these cases).
bool Is_Listed_Type_Code(const std::int32_t* code) {
    switch (static_cast<std::uint32_t>(*code) - 5u) {
        case 0:
        case 0x14:
        case 0x15:
        case 0x1a:
        case 0x1c:
        case 0x1d:
        case 0x1e:
        case 0x20:
        case 0x21:
        case 0x22:
        case 0x23:
        case 0x28:
        case 0x29:
        case 0x2a:
        case 0x3a:
        case 0x3b:
            return true;
        default:
            return false;
    }
}
REIMPL_REPLACE(0x14027b4f0, Is_Listed_Type_Code);

// ---- 0x14028ab20 ----------------------------------------------------------
// Original name unknown. Maps 1 -> 0, 2 -> 1, 3 -> 2, 4 -> 1 and anything else
// to -1.
std::int32_t Map_Code_To_Index(std::int32_t value) {
    if (value == 1) {
        return 0;
    }
    if (value != 2) {
        if (value == 3) {
            return 2;
        }
        if (value != 4) {
            return -1;
        }
    }
    return 1;
}
REIMPL_REPLACE(0x14028ab20, Map_Code_To_Index);

// ---- 0x14028af30 ----------------------------------------------------------
// Original name unknown. True when the object at +0x38 is non-null, the mode at
// +0x18 is 1, 2 or 4 (not 3), and the level at +0x20 is 1.
struct ModeObject {
    std::uint8_t Pad0[0x18];
    std::int32_t Mode_18;
    std::uint8_t Pad1c[0x4];
    std::int32_t Level_20;
    std::uint8_t Pad24[0x14];
    void* Object_38;
};
static_assert(offsetof(ModeObject, Mode_18) == 0x18);
static_assert(offsetof(ModeObject, Level_20) == 0x20);
static_assert(offsetof(ModeObject, Object_38) == 0x38);

bool Is_Mode_In_Range_With_Object(void* self) {
    auto* obj = static_cast<ModeObject*>(self);
    if (obj->Object_38 == nullptr) {
        return false;
    }
    const std::uint32_t mode_minus_one = static_cast<std::uint32_t>(obj->Mode_18) - 1u;
    return (mode_minus_one & 0xfffffffcu) == 0 && obj->Mode_18 != 3 && obj->Level_20 == 1;
}
REIMPL_REPLACE(0x14028af30, Is_Mode_In_Range_With_Object);

// ---- 0x140346460 ----------------------------------------------------------
// Original name unknown. Operates on the object at self with the list header
// self+8. Count at +0x5c: when it is positive, calls 0x140341f40 and returns
// false. Otherwise a flag byte at +0x20 that is not 1 hands the request to
// 0x140344710 (tail call). With flag 1, returns whether the dword pair at
// +0x28/+0x2c equals (a, b).
struct FlagPairOwner {
    std::uint8_t Pad0[0x8];
    std::uint8_t Pad8[0x18];
    std::uint8_t Flag_20;
    std::uint8_t Pad21[0x7];
    std::uint32_t Key_28;
    std::int32_t Key_2c;
    std::uint8_t Pad30[0x2c];
    std::int32_t Count_5c;
};
static_assert(offsetof(FlagPairOwner, Flag_20) == 0x20);
static_assert(offsetof(FlagPairOwner, Key_28) == 0x28);
static_assert(offsetof(FlagPairOwner, Key_2c) == 0x2c);
static_assert(offsetof(FlagPairOwner, Count_5c) == 0x5c);

bool Flag_Lookup_Or_Tail(void* self, std::uint32_t a, std::int32_t b) {
    auto* owner = static_cast<FlagPairOwner*>(self);
    if (owner->Count_5c >= 1) {
        leaf::Add_Unique_Pair_BZ(self, a, b);
        return false;
    }
    if (owner->Flag_20 != 1) {
        return static_cast<bool>(leaf::Evaluate_Victory_YR(self, reinterpret_cast<std::uint8_t*>(self) + 8, a, b));
    }
    return owner->Key_28 == a && owner->Key_2c == b;
}
REIMPL_REPLACE(0x140346460, Flag_Lookup_Or_Tail);

// ---- 0x14028f570 ----------------------------------------------------------
// Original name unknown. Looks through the object at +0x38 (null gives false):
// its inner object at +0x28 is passed to 0x140346460 with the same two
// arguments (edx and r8d are passed through untouched in the original).
struct InnerHolder38 {
    std::uint8_t Pad0[0x38];
    void* Inner_38;
};
static_assert(offsetof(InnerHolder38, Inner_38) == 0x38);

struct Inner28 {
    std::uint8_t Pad0[0x28];
    void* Value_28;
};
static_assert(offsetof(Inner28, Value_28) == 0x28);

bool Lookup_Through_Inner_Value(void* self, std::uint32_t a, std::int32_t b) {
    auto* holder = static_cast<InnerHolder38*>(self);
    if (holder->Inner_38 == nullptr) {
        return false;
    }
    auto* inner = static_cast<Inner28*>(holder->Inner_38);
    return Flag_Lookup_Or_Tail(inner->Value_28, a, b);
}
REIMPL_REPLACE(0x14028f570, Lookup_Through_Inner_Value);

// ---- 0x1402c0ab0 ----------------------------------------------------------
// Original name unknown. Calls 0x1402c1270 with (self, p2, 0, 0); when it
// returns true, sets the byte at +0xbe to 1 and stores p3 at +0x14c.
struct Flags_C0 {
    std::uint8_t Pad0[0xbe];
    std::uint8_t Flag_be;
    std::uint8_t Pad_bf[0x8d];
    std::uint8_t Byte_14c;
};
static_assert(offsetof(Flags_C0, Flag_be) == 0xbe);
static_assert(offsetof(Flags_C0, Byte_14c) == 0x14c);

void Set_Flag_If_Ok(void* self, std::uintptr_t p2, std::uint8_t p3) {
    if (static_cast<bool>(leaf::Read_Configuration_UZ(self, reinterpret_cast<const void *>(p2), std::uint8_t{0}, std::uint8_t{0}))) {
        auto* flags = static_cast<Flags_C0*>(self);
        flags->Flag_be = 1;
        flags->Byte_14c = p3;
    }
}
REIMPL_REPLACE(0x1402c0ab0, Set_Flag_If_Ok);

// ---- 0x1402d28e0 ----------------------------------------------------------
// Original name unknown. When the flag byte at +0 is set, decrements the int at
// +4 by one, clamped so it never goes below zero (values <= 0 become 0).
struct CountedFlag {
    std::uint8_t Enabled_00;
    std::uint8_t Pad1[0x3];
    std::int32_t Count_04;
};
static_assert(offsetof(CountedFlag, Count_04) == 0x4);

void Decrement_Count_Clamped(void* self) {
    auto* state = static_cast<CountedFlag*>(self);
    if (state->Enabled_00 == 0) {
        return;
    }
    std::int32_t count = state->Count_04;
    if (count > 0) {
        --count;
    }
    if (count < 1) {
        count = 0;
    }
    state->Count_04 = count;
}
REIMPL_REPLACE(0x1402d28e0, Decrement_Count_Clamped);

// ---- 0x1402d4880 (leaf::Find_Map_Value_For_Key) ---------------------------
// Original name unknown. Looks `key` up in the tree whose header is at
// self+0x10 (sentinel at +0x18). Returns the qword at +0x18 of the found node,
// or 0 when the count at +0x20 is zero or the key is absent.
struct KeyedValueMap {
    std::uint8_t Pad0[0x10];
    std::uint8_t Header_10[0x8];
    void* Sentinel_18;
    std::uint64_t Count_20;
};
static_assert(offsetof(KeyedValueMap, Sentinel_18) == 0x18);
static_assert(offsetof(KeyedValueMap, Count_20) == 0x20);

struct MapNode {
    std::uint8_t Pad0[0x18];
    std::uint64_t Value_18;
};
static_assert(offsetof(MapNode, Value_18) == 0x18);

// ---- 0x1402f8bf0 ----------------------------------------------------------
// Original name unknown. Destroys every non-null entry of the pointer array at
// +0x2a20 (count at +0x2a28): 0x14034af40, then sized delete 0x7e8. Then clears
// the count, the byte at +0x26b2, the dword at +0x2a10 and the byte at +0x2a30.
struct ObjectBank {
    std::uint8_t Pad0[0x26b2];
    std::uint8_t Flag_26b2;
    std::uint8_t Pad26b3[0x35d];
    std::uint32_t Dword_2a10;
    std::uint8_t Pad2a14[0xc];
    void** Entries_2a20;
    std::int32_t Count_2a28;
    std::uint8_t Pad2a2c[0x4];
    std::uint8_t Flag_2a30;
};
static_assert(offsetof(ObjectBank, Flag_26b2) == 0x26b2);
static_assert(offsetof(ObjectBank, Dword_2a10) == 0x2a10);
static_assert(offsetof(ObjectBank, Entries_2a20) == 0x2a20);
static_assert(offsetof(ObjectBank, Count_2a28) == 0x2a28);
static_assert(offsetof(ObjectBank, Flag_2a30) == 0x2a30);

void Clear_Entries_Delete(void* self) {
    auto* bank = static_cast<ObjectBank*>(self);
    for (std::int32_t i = 0; i < bank->Count_2a28; ++i) {
        void* entry = bank->Entries_2a20[i];
        if (entry != nullptr) {
            leaf::Destroy_Text_Button_VM(entry);
            game_stl::Game_Delete(entry,0x7e8);
        }
    }
    bank->Count_2a28 = 0;
    bank->Flag_26b2 = 0;
    bank->Dword_2a10 = 0;
    bank->Flag_2a30 = 0;
}
REIMPL_REPLACE(0x1402f8bf0, Clear_Entries_Delete);

// ---- 0x140341f00 ----------------------------------------------------------
// Original name unknown. Appends one 0x30-byte element after the end pointer
// at owner+0x10 (the capacity end is at +0x18) by calling 0x140341250, or,
// when full, tail-calls 0x140340f30. The original returns whatever the callee
// leaves in rax on the append path (0x140341250 is void), so that value is
// returned as is.
struct Element48 {
    std::uint8_t Bytes[0x30];
};
static_assert(sizeof(Element48) == 0x30);

struct Element48Owner {
    std::uint8_t Pad0[0x10];
    Element48* End_10;
    Element48* Cap_18;
};
static_assert(offsetof(Element48Owner, End_10) == 0x10);
static_assert(offsetof(Element48Owner, Cap_18) == 0x18);

std::uint64_t Append_Element48_Or_Grow(void* self, std::uintptr_t p2) {
    auto* owner = static_cast<Element48Owner*>(self);
    std::uint8_t* header = reinterpret_cast<std::uint8_t*>(self) + 8;
    if (owner->End_10 != owner->Cap_18) {
        const std::uint64_t rax = reinterpret_cast<std::uint64_t>(leaf::Copy_String_Vector_Record_JZ(header, owner->End_10, reinterpret_cast<const void*>(p2)));
        owner->End_10 = owner->End_10 + 1;
        return rax;
    }
    return reinterpret_cast<std::uint64_t>(leaf::Insert_String_Vector_Record_TB(header, reinterpret_cast<void *>(reinterpret_cast<std::uintptr_t>(owner->End_10)), reinterpret_cast<const void *>(p2)));
}
REIMPL_REPLACE(0x140341f00, Append_Element48_Or_Grow);

// ---- 0x14035cd20 ----------------------------------------------------------
// Original name unknown. For x > 0: (int)(float(scale * x + 0.5)) + base, where
// base = 0x1404c2030() and scale = 0x1404c2050(); for x == -1.0 returns -1;
// otherwise 0. The int addition wraps.
std::int32_t Scale_Round_Plus_Base(void* /*unused*/, float x) {
    if (x > 0.0f) {
        const std::int32_t base = leaf::Get_Registry_Value10();
        const float scale = leaf::Get_Global_Count_As_Float_RV();
        const float product = scale * x + 0.5f;
        const auto truncated = static_cast<std::int64_t>(product);
        return static_cast<std::int32_t>(static_cast<std::uint32_t>(truncated) + static_cast<std::uint32_t>(base));
    }
    if (x == -1.0f) {
        return -1;
    }
    return 0;
}
REIMPL_REPLACE(0x14035cd20, Scale_Round_Plus_Base);

// ---- 0x14035e4d0 ----------------------------------------------------------
// Original name unknown. Returns item j of entry i of the table at +0x1e0
// (count at +0x1e8, entries 0x18 bytes each with the pointer array at +8 and
// the count at +0x10), or null when either index is out of range.
struct SlotEntry {
    std::uint8_t Pad0[0x8];
    void** Items_08;
    std::int32_t Count_10;
    std::uint8_t Pad14[0x4];
};
static_assert(sizeof(SlotEntry) == 0x18);

struct SlotTable {
    std::uint8_t Pad0[0x1e0];
    SlotEntry* Entries_1e0;
    std::int32_t Count_1e8;
};
static_assert(offsetof(SlotTable, Entries_1e0) == 0x1e0);
static_assert(offsetof(SlotTable, Count_1e8) == 0x1e8);

void* Get_Table_Item(void* self, std::int32_t i, std::int32_t j) {
    auto* table = static_cast<SlotTable*>(self);
    if (i >= 0 && i < table->Count_1e8 && j >= 0) {
        const SlotEntry& entry = table->Entries_1e0[i];
        if (j < entry.Count_10) {
            return entry.Items_08[j];
        }
    }
    return nullptr;
}
REIMPL_REPLACE(0x14035e4d0, Get_Table_Item);

// ---- 0x14037e910 ----------------------------------------------------------
// Original name unknown. Stores the int at +0x11c and sets the byte at +0x114
// to 1, unless the stored value already equals v and the flag is already set.
struct ValueFlagOwner {
    std::uint8_t Pad0[0x114];
    std::uint8_t Flag_114;
    std::uint8_t Pad115[0x7];
    std::int32_t Value_11c;
};
static_assert(offsetof(ValueFlagOwner, Flag_114) == 0x114);
static_assert(offsetof(ValueFlagOwner, Value_11c) == 0x11c);

void Set_Value_If_Changed(void* self, std::int32_t v) {
    auto* owner = static_cast<ValueFlagOwner*>(self);
    if (v != owner->Value_11c || owner->Flag_114 == 0) {
        owner->Flag_114 = 1;
        owner->Value_11c = v;
    }
}
REIMPL_REPLACE(0x14037e910, Set_Value_If_Changed);

// ---- 0x1403f7b30 ----------------------------------------------------------
// Original name unknown. Searches the table at obj+0xb8 (entries of 0x20 bytes
// starting at +0x58, count at +0x60) for an entry whose int at +0x10 equals the
// int at +0x50 of the second argument.
struct Entry20 {
    std::uint8_t Pad0[0x10];
    std::int32_t Key_10;
    std::uint8_t Pad14[0xc];
};
static_assert(sizeof(Entry20) == 0x20);

struct KeyTable {
    std::uint8_t Pad0[0x58];
    Entry20* Entries_58;
    std::int32_t Count_60;
};
static_assert(offsetof(KeyTable, Entries_58) == 0x58);
static_assert(offsetof(KeyTable, Count_60) == 0x60);

struct KeyTableHolder {
    std::uint8_t Pad0[0xb8];
    KeyTable* Table_b8;
};
static_assert(offsetof(KeyTableHolder, Table_b8) == 0xb8);

struct KeyHolder {
    std::uint8_t Pad0[0x50];
    std::int32_t Key_50;
};
static_assert(offsetof(KeyHolder, Key_50) == 0x50);

bool Table_Contains_Key(void* /*unused*/, void* self, void* key_holder) {
    KeyTable* table = static_cast<KeyTableHolder*>(self)->Table_b8;
    const std::int32_t count = table->Count_60;
    const std::int32_t key = static_cast<KeyHolder*>(key_holder)->Key_50;
    for (std::int32_t i = 0; i < count; ++i) {
        if (table->Entries_58[i].Key_10 == key) {
            return true;
        }
    }
    return false;
}
REIMPL_REPLACE(0x1403f7b30, Table_Contains_Key);

// ---- 0x1403f85e0 ----------------------------------------------------------
// Original name unknown. obj = self+0xb8, index = obj+0x6c. Unless index is -1,
// the slot 0x140294bc0(global 0x140a16fd0, index)
// is looked up and its qword at +0x68 returned when non-zero; otherwise (and for
// index -1) 0x140331cc0(global 0x140a172d0) is tail-called.
struct SlotIndexObject {
    std::uint8_t Pad0[0x6c];
    std::int32_t Index_6c;
};
static_assert(offsetof(SlotIndexObject, Index_6c) == 0x6c);

struct SlotIndexHolder {
    std::uint8_t Pad0[0xb8];
    SlotIndexObject* Object_b8;
};
static_assert(offsetof(SlotIndexHolder, Object_b8) == 0xb8);

struct GlobalSlot {
    std::uint8_t Pad0[0x68];
    std::intptr_t Value_68;
};
static_assert(offsetof(GlobalSlot, Value_68) == 0x68);

std::intptr_t Global_Slot_Value_Or_Tail(void* /*unused*/, void* self) {
    SlotIndexObject* obj = static_cast<SlotIndexHolder*>(self)->Object_b8;
    const std::int32_t index = obj->Index_6c;
    if (index != -1) {
        void* global = ::players::Primary_Field<void>();
        auto* slot = static_cast<GlobalSlot*>(collision::Find_Owner_By_Index(global, index));
        if (slot->Value_68 != 0) {
            return slot->Value_68;
        }
    }
    return reinterpret_cast<std::intptr_t>(leaf::First_Element_With_Flag_108((&engine::factions::Primary())));
}
REIMPL_REPLACE(0x1403f85e0, Global_Slot_Value_Or_Tail);

// ---- 0x1403f8a60 ----------------------------------------------------------
// Original name unknown. When self and the object at self+0x298 are non-null,
// returns (float) of 0x1403733c0(object, self) as int; otherwise 0.0f.
struct Holder298 {
    std::uint8_t Pad0[0x298];
    void* Object_298;
};
static_assert(offsetof(Holder298, Object_298) == 0x298);

float Float_Of_Int_Query(void* /*unused*/, void* self) {
    if (self == nullptr) {
        return 0.0f;
    }
    void* object = static_cast<Holder298*>(self)->Object_298;
    if (object == nullptr) {
        return 0.0f;
    }
    const std::int32_t value = static_cast<std::int32_t>(leaf::Int_From_Owner_Or_Object_Sub(object, self));
    return static_cast<float>(value);
}
REIMPL_REPLACE(0x1403f8a60, Float_Of_Int_Query);

}  // namespace

namespace leaf {

// Original name unknown. See leaf_api_v.hpp.
void Pause_And_Close_Stream_Pair(void* self) {
    auto* state = static_cast<StreamPairState*>(self);
    if (state->Check_00 == 0) {
        return;
    }
    if (state->Stream_18 != nullptr) {
        Pause_And_Close_One_Stream(state->Stream_18);
        state->Stream_18 = nullptr;
        state->Dword_28 = 0;
        state->Byte_2c = 0;
        state->Dword_30 = 0;
    }
    if (state->Stream_38 != nullptr) {
        Pause_And_Close_One_Stream(state->Stream_38);
        state->Stream_38 = nullptr;
        state->Dword_48 = 0;
        state->Byte_4c = 0;
        state->Dword_50 = 0;
    }
}

// Original name unknown. See leaf_api_v.hpp.
std::uint64_t Find_Map_Value_For_Key(void* self, std::uint32_t key) {
    auto* map = static_cast<KeyedValueMap*>(self);
    if (map->Count_20 == 0) {
        return 0;
    }
    void* found = nullptr;
    std::uint32_t key_slot = key;
    leaf::Find_Node_By_Key32_JL(static_cast<void*>(map->Header_10), &found, &key_slot);
    if (found != map->Sentinel_18) {
        return static_cast<MapNode*>(found)->Value_18;
    }
    return 0;
}

// Original name unknown. See leaf_api_v.hpp.
struct QueryOutput {
    std::uint64_t Value_00;
    std::uint32_t Dword_08;
};

void* Query_Object_And_Fill(void* self, void* arg, std::int32_t count) {
    if (arg == nullptr) {
        return nullptr;
    }
    struct Owner38D {
        std::uint8_t Pad0[0x58];
        std::int32_t Id_58;
        std::uint8_t Pad5c[0x1c];
        std::uint8_t Block_78[0xc];
        std::uint8_t Block_84[0x8];
        std::uint8_t Pad8c[0x22c];
        void* Manager_2b8;
    };
    static_assert(offsetof(Owner38D, Id_58) == 0x58);
    static_assert(offsetof(Owner38D, Block_78) == 0x78);
    static_assert(offsetof(Owner38D, Block_84) == 0x84);
    static_assert(offsetof(Owner38D, Manager_2b8) == 0x2b8);

    auto* owner = static_cast<Owner38D*>(self);
    void* result = static_cast<void*>(leaf::Create_Object_ZI(owner->Manager_2b8, arg, owner->Id_58,
                                       static_cast<void*>(owner->Block_78),
                                       static_cast<void*>(owner->Block_84), std::uint8_t{0}, std::uint8_t{0}));
    if (result == nullptr) {
        return nullptr;
    }
    QueryOutput out{};
    const std::int32_t clamped = count > 0 ? count : 0;
    leaf::Attach_To_Parent_XN(result, self, clamped, reinterpret_cast<const float*>(&out));
    return result;
}

}  // namespace leaf

REIMPL_REPLACE(0x14022bf10, leaf::Pause_And_Close_Stream_Pair);
REIMPL_REPLACE(0x1402d4880, leaf::Find_Map_Value_For_Key);
REIMPL_REPLACE(0x14038d190, leaf::Query_Object_And_Fill);

bool leaf::Lookup_Through_Inner_Value(void* self, std::uint32_t kind, std::int32_t player) {
    return ::Lookup_Through_Inner_Value(self, kind, player);
}

void leaf::Decrement_Count_Clamped(void* self) {
    ::Decrement_Count_Clamped(self);
}

void leaf::Set_Sound3D_Rolloff_Store(void* self, float factor) {
    ::Set_Sound3D_Rolloff_Store(self, factor);
}
namespace leaf { std::uint64_t Append_Element48_Or_Grow_Entry(void* self, std::uintptr_t p2) { return Append_Element48_Or_Grow(self, p2); } }  // 0x140341f00
namespace leaf { void Read_Sub_Words_48_4c_Entry(void* self, std::uint32_t* out1, std::uint32_t* out2) { Read_Sub_Words_48_4c(self, out1, out2); } }  // 0x1402618e0

namespace leaf { std::int32_t Scale_Round_Plus_Base_Entry(void* self, float value) { return Scale_Round_Plus_Base(self, value); } }  // 0x14035cd20
namespace leaf { void Set_Sub_Floats_LS_Entry(void* self, float a, float b) { Set_Sub_Floats_And_Refresh(self, a, b); } } // 0x140261a80

namespace leaf { void Clear_Entries_Delete_V_Entry(void* self){Clear_Entries_Delete(self);} }
namespace leaf {
void Set_Flag_If_Ok_V_Entry(void* self, const void* name, std::uint8_t flag) {
    ::Set_Flag_If_Ok(self, reinterpret_cast<std::uintptr_t>(name), flag);
}
}

namespace leaf {bool Flag_Lookup_Or_Tail_V_Entry(void* self,std::uint32_t kind,std::int32_t player){return ::Flag_Lookup_Or_Tail(self,kind,player);}}

bool gameobject::Animation_Is_Listed(const std::int32_t* code){return ::Is_Listed_Type_Code(code);}

namespace leaf {void Set_Line_Timer_V(void* self,std::int32_t value){::Set_Value_If_Changed(self,value);}}

namespace engine::ai {std::intptr_t Conflict_Faction(void* behavior,void* object){return ::Global_Slot_Value_Or_Tail(behavior,object);}}

namespace engine::modes {bool Planet_Connection_Contains(void* behavior,void* planet,void* other){return ::Table_Contains_Key(behavior,planet,other);}}
