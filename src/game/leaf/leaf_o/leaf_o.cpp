#include "game/gameobject/animation_state.hpp"
#include <bit>
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_o/next_mode_value.hpp"
#include "game/leaf/leaf_o/model_index_flag.hpp"
#include "game/leaf/leaf_o/leaf_api_o.hpp"
#include "game/foundation/movement_order_fallback.hpp"
#include "game/gameobject/definition_scale.hpp"
#include "game/ai/the_ai.hpp"
#include "game/ui/named_metadata.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/config/game_constants.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/foundation/string_case.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/datapack/dp_b/flagship_data_pack.hpp"
#include <new>
// Leaf group o: small original routines whose owning classes are unknown.
// Each struct below declares only the fields the disassembly touches, at the
// offsets the original uses. Original names are unknown unless noted.
#include <cstddef>
#include <cstdint>

#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_x/leaf_api_x.hpp"
#include "game/leaf/leaf_e/leaf_api_e.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"

namespace {

// Calls virtual slot `slot` of an object whose class is not declared here.
// The caller states the slot's signature: the slot receives only the object
// (plus `args`) and returns R in the register the original reads.
template <class R, class... A>
R Call_Virtual(void* object, std::size_t slot, A... args) {
    void** vtable = *static_cast<void***>(object);
    auto fn = reinterpret_cast<R (*)(void*, A...)>(vtable[slot]);
    return fn(object, args...);
}

// ---- 0x14028a780 ----------------------------------------------------------
// Original name unknown. rcx is not set before the call to 0x14028a7a0, so
// the routine passes its own `this` through to it. Returns the int32 at +4
// of the object that call returns, or -1 when that object is null.
struct Field4Object {
    std::uint8_t Pad0[4];
    std::int32_t Value_4;
};
static_assert(offsetof(Field4Object, Value_4) == 0x4);

std::int32_t Get_Child_Value_4_Or_Minus_One(void* self) {
    auto* child = static_cast<Field4Object*>(static_cast<void*>(leaf::Next_Mode_Record_PA(self)));
    if (child == nullptr) {
        return -1;
    }
    return child->Value_4;
}
REIMPL_REPLACE(0x14028a780, Get_Child_Value_4_Or_Minus_One);

// ---- 0x14028bb80 ----------------------------------------------------------
// Original name unknown. While the count at +0x2c is zero, sets the float at
// +0x24 to (uint32 global 0x140b0a320) / (int32 global 0x140b0a340), resets
// the object returned by 0x14028a5d0 through 0x1404d9fa0, and calls virtual
// slot 7 on the object 0x14028a950 returns for this. Then adds one to the
// count, with the sum clamped to zero when it is not positive. Returns the
// new count (the original leaves it in eax).
struct StepScaleOwner {
    std::uint8_t Pad0[0x24];
    float Scale_24;
    std::uint8_t Pad1[0x2c - 0x28];
    std::int32_t Count_2c;
};
static_assert(offsetof(StepScaleOwner, Scale_24) == 0x24);
static_assert(offsetof(StepScaleOwner, Count_2c) == 0x2c);

std::int32_t Step_Scale_And_Count(void* self) {
    auto* owner = static_cast<StepScaleOwner*>(self);
    if (owner->Count_2c == 0) {
        owner->Scale_24 = static_cast<float>(*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>()) /
                          static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
        void* first = engine::ai::Get_The_AI();  // 0x14028a5d0
        leaf::Set_Indexed_Byte_RW(first, std::int32_t{0}, std::int32_t{0});
        void* child = leaf::Find_Child_By_Id(self, 0);
        if (child != nullptr) {
            Call_Virtual<void>(child, 7);
        }
    }
    // inc eax with signed wrap, then cmovle to zero.
    std::int32_t next = static_cast<std::int32_t>(static_cast<std::uint32_t>(owner->Count_2c) + 1u);
    if (next <= 0) {
        next = 0;
    }
    owner->Count_2c = next;
    return next;
}
REIMPL_REPLACE(0x14028bb80, Step_Scale_And_Count);

// ---- 0x14029bc60 (leaf) ---------------------------------------------------
// Original name unknown. Adds `item` to the set at owner+0x178, keyed by
// item+0x18, unless the key is already present. When the insert returns 1
// the item's vtable slot 0 is called with no flags. Returns false for a null
// item or a present key, true otherwise.
struct ListItem {
    void* Vtable_0;
    std::uint8_t Pad8[0x10];
    std::uint8_t Key_18[1];
};
static_assert(offsetof(ListItem, Key_18) == 0x18);

struct SetOwner178 {
    std::uint8_t Pad0[0x178];
    std::uint8_t Set_178[1];
};
static_assert(offsetof(SetOwner178, Set_178) == 0x178);

}  // namespace

namespace leaf {

bool Add_Item_Once_To_Set_178(void* owner, void* item) {
    auto* set_owner = static_cast<SetOwner178*>(owner);
    auto* list_item = static_cast<ListItem*>(item);
    if (list_item == nullptr) {
        return false;
    }
    void* key = static_cast<void*>(&list_item->Key_18);
    if (leaf::Value_List_Contains(static_cast<void*>(&set_owner->Set_178), key)) {
        return false;
    }
    if (static_cast<std::uint8_t>(leaf::Attach_Intrusive_Membership_BP(static_cast<void*>(&set_owner->Set_178), key,
                                   std::uint8_t{1})) == 1) {
        Call_Virtual<void>(item, 0);
    }
    return true;
}

}  // namespace leaf

namespace {

REIMPL_REPLACE(0x14029bc60, leaf::Add_Item_Once_To_Set_178);

// ---- 0x14029bfe0 ----------------------------------------------------------
// Original name unknown. Adds a non-null `item` to the set at owner+0xe8
// (keyed by item+0x18) and calls its vtable slot 0 when the insert returns 1.
// Unlike 0x14029bc60 there is no presence check.
struct SetOwnerE8 {
    std::uint8_t Pad0[0xe8];
    std::uint8_t Set_e8[1];
};
static_assert(offsetof(SetOwnerE8, Set_e8) == 0xe8);

void Add_Item_To_Set_E8(void* self, void* item) {
    if (item == nullptr) {
        return;
    }
    auto* set_owner = static_cast<SetOwnerE8*>(self);
    auto* list_item = static_cast<ListItem*>(item);
    if (static_cast<std::uint8_t>(leaf::Attach_Intrusive_Membership_BP(static_cast<void*>(&set_owner->Set_e8),
                                   static_cast<void*>(&list_item->Key_18), std::uint8_t{1})) == 1) {
        Call_Virtual<void>(item, 0);
    }
}
REIMPL_REPLACE(0x14029bfe0, Add_Item_To_Set_E8);

// ---- 0x1402d03d0 ----------------------------------------------------------
// Original name unknown. Copies the two dwords at *source into owner+0x18 and
// owner+0x1c, then tail-jumps to 0x1402d0670 with dl = 1. The target reads
// only that byte of the flag argument.
struct Pair8 {
    std::uint32_t First;
    std::uint32_t Second;
};

struct PairOwner18 {
    std::uint8_t Pad0[0x18];
    std::uint32_t First_18;
    std::uint32_t Second_1c;
};
static_assert(offsetof(PairOwner18, First_18) == 0x18);
static_assert(offsetof(PairOwner18, Second_1c) == 0x1c);

} // namespace

void Copy_Pair_To_18_Then_Refresh(void* self, const void* raw_source) {
    const auto* source=static_cast<const Pair8*>(raw_source);
    auto* owner = static_cast<PairOwner18*>(self);
    owner->First_18 = source->First;
    owner->Second_1c = source->Second;
    leaf::Refresh_Terrain_Height_NF(self, std::uint8_t{1});
}
REIMPL_REPLACE(0x1402d03d0, Copy_Pair_To_18_Then_Refresh);

namespace {

// ---- 0x14030a6a0 ----------------------------------------------------------
// Original name unknown. With mode == 1 returns true only when the flag byte
// at +0x26a4 is clear. Otherwise returns true only when mode - 2 is 0 or 1
// (unsigned) and the int32 at +0x26a0 is positive.
struct ModeOwner {
    std::uint8_t Pad0[0x211c];
    std::int32_t Mode_211c;
    std::uint8_t Pad1[0x26a0 - 0x2120];
    std::int32_t Count_26a0;
    std::uint8_t Flag_26a4;
};
static_assert(offsetof(ModeOwner, Mode_211c) == 0x211c);
static_assert(offsetof(ModeOwner, Count_26a0) == 0x26a0);
static_assert(offsetof(ModeOwner, Flag_26a4) == 0x26a4);

bool Mode_Allows_Action(void* self) {
    auto* owner = static_cast<ModeOwner*>(self);
    if (owner->Mode_211c == 1) {
        return owner->Flag_26a4 == 0;
    }
    const std::uint32_t adjusted = static_cast<std::uint32_t>(owner->Mode_211c) - 2u;
    if (adjusted > 1u) {
        return false;
    }
    return owner->Count_26a0 > 0;
}
REIMPL_REPLACE(0x14030a6a0, Mode_Allows_Action);

// ---- 0x140347b70 ----------------------------------------------------------
// Original name unknown. Scans a static table of 0x48-byte entries (name
// pointer first) and returns the first entry whose name matches `key` under
// _stricmp(key, name) == 0. Entries with a null name are skipped. A null key
// returns null.
struct NamedTableEntry {
    const char* Name_0;
    std::uint8_t Pad8[0x40];
};
static_assert(sizeof(NamedTableEntry) == 0x48);

void* Find_Named_Table_Entry(const char* key) {
    if (key == nullptr) {
        return nullptr;
    }
    for (auto& entry : engine::ui::Named_Metadata()) {
        if (foundation::Compare_Case_Insensitive(key, entry.Name) == 0) return &entry;
    }
    return nullptr;
}
REIMPL_REPLACE(0x140347b70, Find_Named_Table_Entry);

// ---- 0x14034ba10 ----------------------------------------------------------
// Original name unknown. When the pointer at +0xc8 is set, passes it through
// 0x1402648b0 and then calls 0x14012d430 (leaf::Set_Bit1_Of_Byte_At in leaf_e)
// with the result, `index` and `flag`.
struct ForwardOwnerC8 {
    std::uint8_t Pad0[0xc8];
    void* Sub_c8;
};
static_assert(offsetof(ForwardOwnerC8, Sub_c8) == 0xc8);

void Forward_Index_Flag_To_Sub_C8(void* self, std::int32_t index, std::uint8_t flag) {
    auto* owner = static_cast<ForwardOwnerC8*>(self);
    if (owner->Sub_c8 == nullptr) {
        return;
    }
    void* target = game::Get_Hierarchy_Model( owner->Sub_c8);
    leaf::Set_Bit1_Of_Byte_At(target, index, flag);
}
REIMPL_REPLACE(0x14034ba10, Forward_Index_Flag_To_Sub_C8);

// ---- 0x14034c050 ----------------------------------------------------------
// Original name unknown. Returns null when the block pointer at +0x80 is
// null. Otherwise returns the address of +0x300 when the runtime float at
// 0x140b28f78 is below the runtime float at 0x140818d1c (1.75f), or when the
// floats at +0x308 and +0x30c both equal the constant at 0x140800804. In
// every other case returns the address of +0x308. Unordered compares count
// as "below", as the original jb does.
struct SubfieldBlock {
    std::uint8_t Pad0[0x300];
    float Value_300;
    std::uint8_t Pad1[4];
    float Value_308;
    float Value_30c;
};
static_assert(offsetof(SubfieldBlock, Value_300) == 0x300);
static_assert(offsetof(SubfieldBlock, Value_308) == 0x308);
static_assert(offsetof(SubfieldBlock, Value_30c) == 0x30c);

struct SubfieldOwner80 {
    std::uint8_t Pad0[0x80];
    SubfieldBlock* Block_80;
};
static_assert(offsetof(SubfieldOwner80, Block_80) == 0x80);

void* Select_Subfield_300_Or_308(void* self) {
    auto* owner = static_cast<SubfieldOwner80*>(self);
    SubfieldBlock* block = owner->Block_80;
    if (block == nullptr) {
        return nullptr;
    }
    const float threshold = (1.75f);
    const float sample = *engine::ui::Command_Bar_At<float,0x140b28f78>();
    const float sentinel = (0x1.bc16d6p+59f);
    if (!(sample >= threshold)) {
        return &block->Value_300;
    }
    if (block->Value_308 == sentinel && block->Value_30c == sentinel) {
        return &block->Value_300;
    }
    return &block->Value_308;
}
REIMPL_REPLACE(0x14034c050, Select_Subfield_300_Or_308);

// ---- 0x140372230 ----------------------------------------------------------
// Original name unknown. Returns 1 when the byte at +0x5e is 1. Otherwise
// uses `mode`; when mode is -1 it takes the value from the global mode source:
// virtual slot 28 of the object at 0x140b15418 when that pointer is set,
// else the int32 at 0x140b153fc. Mode 1 returns the byte at +0x60, mode 2
// returns the byte at +0x5f, and any other mode returns 0. Only al is defined
// on the 1 path, so the result is a byte.
struct ModeFlagOwner {
    std::uint8_t Pad0[0x5e];
    std::uint8_t Flag_5e;
    std::uint8_t Flag_5f;
    std::uint8_t Flag_60;
};
static_assert(offsetof(ModeFlagOwner, Flag_5e) == 0x5e);
static_assert(offsetof(ModeFlagOwner, Flag_5f) == 0x5f);
static_assert(offsetof(ModeFlagOwner, Flag_60) == 0x60);

std::uint8_t Get_Mode_Flag_60_Or_5f(void* self, std::int32_t mode) {
    auto* owner = static_cast<ModeFlagOwner*>(self);
    if (owner->Flag_5e == 1) {
        return 1;
    }
    std::int32_t value = mode;
    if (value == -1) {
        void* source = *engine::modes::Manager_Field<void*,0x38>();
        value = source != nullptr ? Call_Virtual<std::int32_t>(source, 28)
                                  : *engine::modes::Manager_Field<std::int32_t,0x1c>();
    }
    if (value == 1) {
        return owner->Flag_60;
    }
    if (value == 2) {
        return owner->Flag_5f;
    }
    return 0;
}
REIMPL_REPLACE(0x140372230, Get_Mode_Flag_60_Or_5f);

// ---- 0x1403724d0 ----------------------------------------------------------
// Original name unknown. Starts from 1.0f. When bit 0 of byte +1 of the state
// at +0x790 is clear, replaces it with one of three runtime floats chosen by
// the global mode source (see 0x140372230): mode 2 uses 0x140b16dc0, mode 1
// 0x140b16dc4, mode 0 0x140b16dbc; then multiplies by the global float at
// 0x140a28568 (writable .data, 1.0 in the file).
// Finally multiplies by the float at +0x394.
struct ScaleState {
    std::uint8_t Pad0[1];
    std::uint8_t Flags_1;
};
static_assert(offsetof(ScaleState, Flags_1) == 0x1);

struct ScaledOwner {
    std::uint8_t Pad0[0x394];
    float Scale_394;
    std::uint8_t Pad1[0x790 - 0x398];
    ScaleState* State_790;
};
static_assert(offsetof(ScaledOwner, Scale_394) == 0x394);
static_assert(offsetof(ScaledOwner, State_790) == 0x790);

float Scale_By_Mode_Table(void* self) {
    auto* owner = static_cast<ScaledOwner*>(self);
    float value = 1.0f;  // file constant at 0x1407ffaf8
    if ((owner->State_790->Flags_1 & 1) == 0) {
        void* source = *engine::modes::Manager_Field<void*,0x38>();
        const std::int32_t mode = source != nullptr
                                      ? Call_Virtual<std::int32_t>(source, 28)
                                      : *engine::modes::Manager_Field<std::int32_t,0x1c>();
        if (mode == 2) {
            value = *engine::config::Game_Constants_Field<float,0x15c0>();
        } else if (mode == 1) {
            value = *engine::config::Game_Constants_Field<float,0x15c4>();
        } else if (mode == 0) {
            value = *engine::config::Game_Constants_Field<float,0x15bc>();
        }
        value *= *(&engine::gameobject::Definition_Scale());  // .data global (1.0 in the file)
    }
    value *= owner->Scale_394;
    return value;
}
REIMPL_REPLACE(0x1403724d0, Scale_By_Mode_Table);

// ---- 0x140378e50 (leaf) ---------------------------------------------------
// Original name unknown. True when the int32 at +0xc48 is above 1. Otherwise
// looks at the first two pointers of the vector at +0x1ab0..+0x1ab8 (8-byte
// elements): true when the first element's int32 at +0x18 is 0x3c, or, when
// there are at least two elements, when the second one's is 0x3c. False when
// the vector is empty or the needed element is null.
struct FrontEntry {
    std::uint8_t Pad0[0x18];
    std::int32_t Type_18;
};
static_assert(offsetof(FrontEntry, Type_18) == 0x18);

struct FrontListOwner {
    std::uint8_t Pad0[0xc48];
    std::int32_t Level_c48;
    std::uint8_t Pad1[0x1ab0 - 0xc4c];
    FrontEntry** Begin_1ab0;
    FrontEntry** End_1ab8;
};
static_assert(offsetof(FrontListOwner, Level_c48) == 0xc48);
static_assert(offsetof(FrontListOwner, Begin_1ab0) == 0x1ab0);
static_assert(offsetof(FrontListOwner, End_1ab8) == 0x1ab8);

}  // namespace

namespace leaf {

bool Front_Entry_Is_Type_3C(void* owner) {
    auto* list = static_cast<FrontListOwner*>(owner);
    if (list->Level_c48 > 1) {
        return true;
    }
    // Byte difference shifted right by 3 (signed), as the original does.
    const std::int64_t count =
        (reinterpret_cast<std::intptr_t>(list->End_1ab8) - reinterpret_cast<std::intptr_t>(list->Begin_1ab0)) >> 3;
    const auto count32 = static_cast<std::int32_t>(count);
    if (count == 0 || count32 <= 0) {
        return false;
    }
    FrontEntry* first = list->Begin_1ab0[0];
    if (first != nullptr && first->Type_18 == 0x3c) {
        return true;
    }
    if (count32 <= 1) {
        return false;
    }
    FrontEntry* second = list->Begin_1ab0[1];
    if (second == nullptr) {
        return false;
    }
    return second->Type_18 == 0x3c;
}

}  // namespace leaf

namespace {

REIMPL_REPLACE(0x140378e50, leaf::Front_Entry_Is_Type_3C);

// ---- 0x140385c70 ----------------------------------------------------------
// Original name unknown. Member-style function returning a 12-byte struct
// through the hidden pointer in rdx (returned in rax), so it is written as a
// free function that returns its out pointer. Zeroes *out, then when the
// index is non-negative (index at +0x2c, or +0x38 when +0x2c is negative and
// that one is not) calls 0x14012d2c0 on the object at +0x10->+0x2a0 and, on
// success, copies X from sample +0xc, Y from +0x1c and Z from +0x2c.
struct Vec3f {
    float X;
    float Y;
    float Z;
};
static_assert(sizeof(Vec3f) == 12);

struct SampleOut30 {
    std::uint8_t Pad0[0xc];
    float Value_c;
    std::uint8_t Pad1[0xc];
    float Value_1c;
    std::uint8_t Pad2[0xc];
    float Value_2c;
};
static_assert(sizeof(SampleOut30) == 0x30);
static_assert(offsetof(SampleOut30, Value_c) == 0xc);
static_assert(offsetof(SampleOut30, Value_1c) == 0x1c);
static_assert(offsetof(SampleOut30, Value_2c) == 0x2c);

struct SampleHolder {
    std::uint8_t Pad0[0x2a0];
    void* Target_2a0;
};
static_assert(offsetof(SampleHolder, Target_2a0) == 0x2a0);

struct SampleOwner {
    std::uint8_t Pad0[0x10];
    SampleHolder* Holder_10;
    std::uint8_t Pad1[0x2c - 0x18];
    std::int32_t Index_2c;
    std::uint8_t Pad2[0x38 - 0x30];
    std::int32_t Fallback_38;
};
static_assert(offsetof(SampleOwner, Holder_10) == 0x10);
static_assert(offsetof(SampleOwner, Index_2c) == 0x2c);
static_assert(offsetof(SampleOwner, Fallback_38) == 0x38);

Vec3f* Sample_Vec3_By_Index(void* self, Vec3f* out) {
    auto* owner = static_cast<SampleOwner*>(self);
    std::int32_t index = owner->Index_2c;
    if (index < 0) {
        index = owner->Fallback_38;
    }
    std::uint8_t ok = 0;
    SampleOut30 sample{};
    if (index >= 0) {
        void* component = game::Get_Hierarchy_Model( owner->Holder_10->Target_2a0);
        ok = static_cast<std::uint8_t>(leaf::alHModel_Copy_Matrix_NF(component, index, static_cast<void*>(&sample)));
    }
    out->X = 0.0f;
    out->Y = 0.0f;
    out->Z = 0.0f;
    if (ok == 1) {
        out->X = sample.Value_c;
        out->Y = sample.Value_1c;
        out->Z = sample.Value_2c;
    }
    return out;
}
REIMPL_REPLACE(0x140385c70, Sample_Vec3_By_Index);

// ---- 0x140390740 ----------------------------------------------------------
// Original name unknown. Returns the child pointer at +0xf8. When it is null,
// allocates 0x38 bytes through operator new, constructs the object there with
// 0x140379bd0, stores the result at +0xf8 and returns it. A failed allocation
// stores and returns null.
struct ChildOwnerF8 {
    std::uint8_t Pad0[0xf8];
    void* Child_f8;
};
static_assert(offsetof(ChildOwnerF8, Child_f8) == 0xf8);

void* Ensure_Child_At_F8(void* self) {
    auto* owner = static_cast<ChildOwnerF8*>(self);
    if (owner->Child_f8 != nullptr) {
        return owner->Child_f8;
    }
    void* memory = reimpl::call<void*>(0x140769c58, std::size_t{0x38});
    if (memory == nullptr) {
        owner->Child_f8 = nullptr;
        return nullptr;
    }
    void* created = new (memory) FlagshipDataPackClass();
    owner->Child_f8 = created;
    return created;
}
REIMPL_REPLACE(0x140390740, Ensure_Child_At_F8);

// ---- 0x140394e10 (leaf) ---------------------------------------------------
// Original name unknown. Walks the pointer array of the list at +0x2d0 (count
// int32 at list+0x10, items at list+0x8) and returns the first element whose
// sub-object at +0x20 has an int32 +0x20 equal to `id`. Returns null when the
// list is null or empty.
struct IdHolder {
    std::uint8_t Pad0[0x20];
    std::int32_t Id_20;
};
static_assert(offsetof(IdHolder, Id_20) == 0x20);

struct FoundEntry {
    std::uint8_t Pad0[0x20];
    IdHolder* Sub_20;
};

struct EntryList {
    std::uint8_t Pad0[8];
    FoundEntry** Items_8;
    std::int32_t Count_10;
};
static_assert(offsetof(EntryList, Items_8) == 0x8);
static_assert(offsetof(EntryList, Count_10) == 0x10);

struct EntryListOwner {
    std::uint8_t Pad0[0x2d0];
    EntryList* List_2d0;
};
static_assert(offsetof(EntryListOwner, List_2d0) == 0x2d0);

}  // namespace

namespace leaf {

void* Find_Listed_Entry_By_Id(void* owner, std::int32_t id) {
    auto* self = static_cast<EntryListOwner*>(owner);
    EntryList* list = self->List_2d0;
    if (list == nullptr || list->Count_10 < 1) {
        return nullptr;
    }
    const std::int64_t count = list->Count_10;
    for (std::int64_t i = 0; i < count; ++i) {
        FoundEntry* entry = list->Items_8[i];
        if (entry != nullptr && entry->Sub_20 != nullptr && entry->Sub_20->Id_20 == id) {
            return entry;
        }
    }
    return nullptr;
}

}  // namespace leaf

namespace {

REIMPL_REPLACE(0x140394e10, leaf::Find_Listed_Entry_By_Id);

// ---- 0x140396420 (leaf) ---------------------------------------------------
// Original name unknown. Returns 0.0f when the byte at +0x342 is 0xff or the
// pointer at +0xf0 is null. Otherwise returns the float at +0xfc of that object.
struct FloatSub {
    std::uint8_t Pad0[0xfc];
    float Value_fc;
};
static_assert(offsetof(FloatSub, Value_fc) == 0xfc);

struct FloatOwner {
    std::uint8_t Pad0[0xf0];
    FloatSub* Sub_f0;
    std::uint8_t Pad1[0x342 - 0xf8];
    std::uint8_t Flag_342;
};
static_assert(offsetof(FloatOwner, Sub_f0) == 0xf0);
static_assert(offsetof(FloatOwner, Flag_342) == 0x342);

}  // namespace

namespace leaf {

float Read_Float_FC_Or_Zero(void* owner) {
    auto* self = static_cast<FloatOwner*>(owner);
    if (self->Flag_342 == 0xff) {
        return 0.0f;
    }
    FloatSub* sub = self->Sub_f0;
    if (sub == nullptr) {
        return 0.0f;
    }
    return sub->Value_fc;
}

}  // namespace leaf

namespace {

REIMPL_REPLACE(0x140396420, leaf::Read_Float_FC_Or_Zero);

// ---- 0x140397040 ----------------------------------------------------------
// Original name unknown. Returns the byte at +0x108 of the child at +0x2a0
// (through 0x140264910, a tail call), or 0 when there is no child. The 0
// path only defines al, so the result is a byte.
struct ChildOwner2a0 {
    std::uint8_t Pad0[0x2a0];
    void* Child_2a0;
};
static_assert(offsetof(ChildOwner2a0, Child_2a0) == 0x2a0);

std::uint8_t Get_Flag_108_Of_Child_2a0(void* self) {
    auto* owner = static_cast<ChildOwner2a0*>(self);
    if (owner->Child_2a0 == nullptr) {
        return 0;
    }
    return (+[](void* receiver) -> std::uint8_t { return static_cast<std::uint8_t>(::tiny::Get_Byte_Field<0x108>(receiver)); })(owner->Child_2a0);
}
REIMPL_REPLACE(0x140397040, Get_Flag_108_Of_Child_2a0);

// ---- 0x1403f8af0 ----------------------------------------------------------
// Original name unknown. The first argument (rcx) is unused and passed
// through by the original. Reads the object at +0xb8 of `self`. Returns the
// int32 at +0x160 of the object at its +0xb8 when the int32 at its +0x130 is
// positive, else 0.
struct CountTarget {
    std::uint8_t Pad0[0x130];
    std::int32_t Count_130;
    std::uint8_t Pad1[0x160 - 0x134];
    std::int32_t Value_160;
};
static_assert(offsetof(CountTarget, Count_130) == 0x130);
static_assert(offsetof(CountTarget, Value_160) == 0x160);

struct TargetOwnerB8 {
    std::uint8_t Pad0[0xb8];
    CountTarget* Target_b8;
};
static_assert(offsetof(TargetOwnerB8, Target_b8) == 0xb8);

std::int32_t Get_Value_160_When_Count_130_Positive(void* /*unused rcx*/, void* self) {
    auto* owner = static_cast<TargetOwnerB8*>(self);
    CountTarget* target = owner->Target_b8;
    if (target->Count_130 > 0) {
        return target->Value_160;
    }
    return 0;
}
REIMPL_REPLACE(0x1403f8af0, Get_Value_160_When_Count_130_Positive);

// ---- 0x1403f9610 ----------------------------------------------------------
// Original name unknown. Returns 0.0f when `obj` is null or its +0xb8 pointer
// is null. When 0x14050b2a0(obj, -1) is nonzero, tail-calls 0x1403f68b0 with
// (self, obj, 0) and returns its float. Otherwise returns the int32 from
// 0x1403733c0(obj->+0x298, obj) converted to float, or 0.0f when the +0x298
// pointer is null.
struct ComponentOwner {
    std::uint8_t Pad0[0xb8];
    void* Field_b8;
    std::uint8_t Pad1[0x298 - 0xc0];
    void* Component_298;
};
static_assert(offsetof(ComponentOwner, Field_b8) == 0xb8);
static_assert(offsetof(ComponentOwner, Component_298) == 0x298);

float Query_Component_Value(void* self, void* obj) {
    auto* object = static_cast<ComponentOwner*>(obj);
    if (object == nullptr || object->Field_b8 == nullptr) {
        return 0.0f;
    }
    if (static_cast<std::uint8_t>(leaf::Result_Has_Flag_8_Or_15(obj, std::uint32_t{0xffffffff})) != 0) {
        return static_cast<float>(leaf::Compute_Production_Income_UB(self, obj, std::int32_t{0}));
    }
    void* component = object->Component_298;
    if (component == nullptr) {
        return 0.0f;
    }
    const std::int32_t value = leaf::Int_From_Owner_Or_Object_Sub(component, obj);
    return static_cast<float>(value);
}
REIMPL_REPLACE(0x1403f9610, Query_Component_Value);

// ---- 0x14041a580 ----------------------------------------------------------
// Original name unknown. Element size is 104 bytes (the original divides the
// byte span between the pointers at +0xf8 and +0x100 by 104 using a signed
// magic multiply). Returns the begin pointer when the count is nonzero, else
// the address of an empty static sentinel at 0x140a289c0.
struct SpanOwnerF8 {
    std::uint8_t Pad0[0xf8];
    void* Begin_f8;
    void* End_100;
};
static_assert(offsetof(SpanOwnerF8, Begin_f8) == 0xf8);
static_assert(offsetof(SpanOwnerF8, End_100) == 0x100);

void* Begin_Or_Empty_Sentinel_F8(void* self) {
    auto* owner = static_cast<SpanOwnerF8*>(self);
    const auto first = reinterpret_cast<std::uintptr_t>(owner->Begin_f8);
    const auto last = reinterpret_cast<std::uintptr_t>(owner->End_100);
    const auto bytes = std::bit_cast<std::int64_t>(last - first);
    if (bytes / 104 != 0) {
        return owner->Begin_f8;
    }
    return foundation::Movement_Order_Fallback();
}
REIMPL_REPLACE(0x14041a580, Begin_Or_Empty_Sentinel_F8);

}  // namespace

namespace leaf {
void* Sample_Vec3_By_Index(void* self, void* out) { return ::Sample_Vec3_By_Index(self, static_cast<Vec3f*>(out)); }
}
namespace leaf { float Scale_By_Mode_Table_KT_Entry(void* self) { return ::Scale_By_Mode_Table(self); } } // 0x1403724d0

namespace leaf {void Add_Item_To_Set_E8(void* owner,void* item){::Add_Item_To_Set_E8(owner,item);}}

namespace leaf { void* Select_Subfield_300_Or_308_Entry(void* self) { return ::Select_Subfield_300_Or_308(self); } }

namespace leaf {
void Forward_Index_Flag_To_Sub_C8_Entry(void* self, std::int32_t index, std::uint8_t flag) {
    ::Forward_Index_Flag_To_Sub_C8(self, index, flag);
}
}

namespace leaf {
std::int32_t Get_Child_Value_4_Or_Minus_One_O(void* self) {
    return ::Get_Child_Value_4_Or_Minus_One(self);
}
}

void* foundation::First_Movement_Order(void* self) noexcept { return ::Begin_Or_Empty_Sentinel_F8(self); }

std::uint8_t gameobject::Model_Flag_108(void* object) { return ::Get_Flag_108_Of_Child_2a0(object); }

namespace leaf {std::uint8_t Type_Mode_Flag_O(void* type,std::int32_t mode){return ::Get_Mode_Flag_60_Or_5f(type,mode);}}

namespace leaf {bool Mode_Allows_Action_O(void* self){return ::Mode_Allows_Action(self);}}

namespace leaf {float Query_Component_Value_Entry(void* self,void* object){return ::Query_Component_Value(self,object);}}

namespace leaf {std::int32_t Get_Value_160_When_Count_130_Positive_Entry(void* self,void* object){return ::Get_Value_160_When_Count_130_Positive(self,object);}}
