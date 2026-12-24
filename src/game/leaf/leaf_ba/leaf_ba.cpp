#include "game/leaf/leaf_ba/count_kind.hpp"
#include "game/behaviors/planetary_rewards.hpp"
#include "game/leaf/leaf_ba/minimap_refresh.hpp"
#include "game/modes/world_callbacks.hpp"
#include "game/foundation/type_value_copy.hpp"
#include "game/render/startup_targets.hpp"
#include "game/config/game_constants.hpp"
#include "game/foundation/type_name_scratch.hpp"
#include "game/modes/manager.hpp"
#include "game/events/queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/window_state.hpp"
#include "game/render/device_state.hpp"
// Leaf group ba: small original routines called from many places. Each struct
// below declares only the fields the disassembly touches, at the offsets the
// original uses. Original names are unknown unless noted. Routines that could
// not be reproduced exactly are listed in the group report, not written here.
#include <cstddef>
#include <cstdint>

#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ba/leaf_api_ba.hpp"
#include "game/leaf/leaf_ok/leaf_api_ok.hpp"
#include "game/leaf/leaf_an/leaf_api_an.hpp"
#include "game/leaf/leaf_rh/leaf_api_rh.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_yp/leaf_api_yp.hpp"

namespace game {
// Recovered at 0x140215a30 in game/crc32.cpp; called directly.
std::uint32_t crc32_bytes(const void* source, std::uint32_t bytes, std::uint32_t previous) noexcept;
}  // namespace game

namespace {

// ---- layouts ----------------------------------------------------------------

// MSVC std::string as the game uses it: 16 bytes of inline buffer (heap pointer
// in the first qword when the capacity is 16 or more), size, capacity.
struct StringField {
    std::uint8_t Buf_0[0x10];
    std::uint64_t Size_10;
    std::uint64_t Capacity_18;
};
static_assert(sizeof(StringField) == 0x20);
static_assert(offsetof(StringField, Size_10) == 0x10);
static_assert(offsetof(StringField, Capacity_18) == 0x18);

// Narrow string data pointer: the heap pointer when capacity > 0xf, else the
// inline buffer.
const char* String_Data(const StringField* text) {
    if (text->Capacity_18 > 0xf) {
        return *reinterpret_cast<const char* const*>(text->Buf_0);
    }
    return reinterpret_cast<const char*>(text->Buf_0);
}

// Block at 0x140a6d3b0 / 0x140a6d3f8 used by 0x140177260; only the qword at +8
// is read.
struct Block16 {
    std::uint8_t Pad0[8];
    std::uint64_t Qword_8;
};
static_assert(offsetof(Block16, Qword_8) == 0x8);

// Object whose dword at +4 is read through a pointer stored in a global.
struct Dword4Object {
    std::uint8_t Pad0[4];
    std::uint32_t Dword_4;
};
static_assert(offsetof(Dword4Object, Dword_4) == 0x4);

// Object with a 0x40-entry array of item pointers at +0x38 (count at +0x40)
// and an int id at +0x1c.
struct ItemListOwner {
    std::uint8_t Pad0[0x1c];
    std::int32_t Id_1c;
    std::uint8_t Pad20[0x18];
    void** Items_38;
    std::int32_t Count_40;
};
static_assert(offsetof(ItemListOwner, Id_1c) == 0x1c);
static_assert(offsetof(ItemListOwner, Items_38) == 0x38);
static_assert(offsetof(ItemListOwner, Count_40) == 0x40);

// Item whose byte at +0x3a0 gets bit 0x20 set.
struct FlaggedItem {
    std::uint8_t Pad0[0x3a0];
    std::uint8_t Flags_3a0;
};
static_assert(offsetof(FlaggedItem, Flags_3a0) == 0x3a0);

// Global manager whose pointer at +0x18 is the object passed to 0x1402a6430.
struct Manager18 {
    std::uint8_t Pad0[0x18];
    void* Sub_18;
};
static_assert(offsetof(Manager18, Sub_18) == 0x18);

// Object with an int kind at +0x18, an int id at +0x1c and a flag byte at +0x7e.
struct KindIdOwner {
    std::uint8_t Pad0[0x18];
    std::int32_t Kind_18;
    std::int32_t Id_1c;
    std::uint8_t Pad20[0x5e];
    std::uint8_t Flag_7e;
};
static_assert(offsetof(KindIdOwner, Kind_18) == 0x18);
static_assert(offsetof(KindIdOwner, Id_1c) == 0x1c);
static_assert(offsetof(KindIdOwner, Flag_7e) == 0x7e);

// Object with a child pointer at +0x80.
struct ChildFlags {
    std::uint8_t Pad0[0x3e2];
    std::uint8_t Flags_3e2;
    std::uint8_t Pad3e3;
    std::uint8_t Flags_3e4;
};
static_assert(offsetof(ChildFlags, Flags_3e2) == 0x3e2);
static_assert(offsetof(ChildFlags, Flags_3e4) == 0x3e4);

struct ChildOwner {
    std::uint8_t Pad0[0x80];
    ChildFlags* Child_80;
};
static_assert(offsetof(ChildOwner, Child_80) == 0x80);

// Object whose int count at +0x28 scales a float.
struct CountOwner {
    std::uint8_t Pad0[0x28];
    std::int32_t Count_28;
};
static_assert(offsetof(CountOwner, Count_28) == 0x28);

// Object whose byte at +0x134 is set.
struct Target134 {
    std::uint8_t Pad0[0x134];
    std::uint8_t Byte_134;
};
static_assert(offsetof(Target134, Byte_134) == 0x134);

// Holder: the first qword is an object pointer; the dword at +0x4e8 is a flag.
struct Holder4e8 {
    void* Object_0;
    std::uint8_t Pad8[0x4e0];
    std::int32_t Flag_4e8;
};
static_assert(offsetof(Holder4e8, Flag_4e8) == 0x4e8);

// Object with an int count at +0xc.
struct CountC {
    std::uint8_t Pad0[0xc];
    std::int32_t Count_c;
};
static_assert(offsetof(CountC, Count_c) == 0xc);

// Object with a pending name: pointer at +0x2d8, string at +0x2e0 (its size
// at +0x2f0 is tested for zero), flag int at +0x2d4.
struct PendingNameOwner {
    std::uint8_t Pad0[0x2d4];
    std::int32_t Flag_2d4;
    void* Ptr_2d8;
    StringField Name_2e0;
};
static_assert(offsetof(PendingNameOwner, Flag_2d4) == 0x2d4);
static_assert(offsetof(PendingNameOwner, Ptr_2d8) == 0x2d8);
static_assert(offsetof(PendingNameOwner, Name_2e0) == 0x2e0);

// Global vector of 16-byte pairs at 0x140b2c1e0 (begin, end, capacity).
struct PairVector {
    void* Begin_0;
    std::uint64_t* End_8;
    std::uint64_t* Capacity_10;
};
static_assert(offsetof(PairVector, End_8) == 0x8);
static_assert(offsetof(PairVector, Capacity_10) == 0x10);

// 0x28-byte entries: a string at +0, an int at +0x20.
struct NamedIntEntry {
    StringField Name_0;
    std::int32_t Value_20;
    std::uint8_t Pad24[4];
};
static_assert(sizeof(NamedIntEntry) == 0x28);
static_assert(offsetof(NamedIntEntry, Value_20) == 0x20);

// Object with an int kind at +0x1664 and a float at +0x166c.
struct KindFloatOwner {
    std::uint8_t Pad0[0x1664];
    std::int32_t Kind_1664;
    std::uint8_t Pad1668[4];
    float Value_166c;
};
static_assert(offsetof(KindFloatOwner, Kind_1664) == 0x1664);
static_assert(offsetof(KindFloatOwner, Value_166c) == 0x166c);

// Object whose int kind at +0x110 is compared.
struct KindObject {
    std::uint8_t Pad0[0x110];
    std::int32_t Kind_110;
};
static_assert(offsetof(KindObject, Kind_110) == 0x110);

// Table of three id-keyed slots: each slot has an int id, a float or a string.
struct SlotTable {
    std::uint8_t Pad0[0x2464];
    std::int32_t Id_2464;
    std::uint8_t Pad2468[0x2530 - 0x2468];
    StringField Name_2530;
    std::uint8_t Pad2550[0x25e0 - 0x2550];
    float Value_25e0;
    std::uint8_t Pad25e4[0x2608 - 0x25e4];
    std::int32_t Id_2608;
    std::uint8_t Pad260c[0x26d0 - 0x260c];
    StringField Name_26d0;
    std::uint8_t Pad26f0[0x2780 - 0x26f0];
    float Value_2780;
    std::uint8_t Pad2784[0x27a8 - 0x2784];
    std::int32_t Id_27a8;
    std::uint8_t Pad27ac[0x2870 - 0x27ac];
    StringField Name_2870;
    std::uint8_t Pad2890[0x2920 - 0x2890];
    float Value_2920;
};
static_assert(offsetof(SlotTable, Id_2464) == 0x2464);
static_assert(offsetof(SlotTable, Value_25e0) == 0x25e0);
static_assert(offsetof(SlotTable, Name_2530) == 0x2530);
static_assert(offsetof(SlotTable, Id_2608) == 0x2608);
static_assert(offsetof(SlotTable, Name_26d0) == 0x26d0);
static_assert(offsetof(SlotTable, Value_2780) == 0x2780);
static_assert(offsetof(SlotTable, Id_27a8) == 0x27a8);
static_assert(offsetof(SlotTable, Name_2870) == 0x2870);
static_assert(offsetof(SlotTable, Value_2920) == 0x2920);

// Entry reached through a vector of pointers at +0x1ab0 / +0x1ab8.
struct IndexedEntry {
    std::uint8_t Pad0[0x88];
    std::uint32_t Value_88;
};
static_assert(offsetof(IndexedEntry, Value_88) == 0x88);

struct IndexedOwner {
    std::uint8_t Pad0[0x1ab0];
    IndexedEntry** Begin_1ab0;
    IndexedEntry** End_1ab8;
};
static_assert(offsetof(IndexedOwner, Begin_1ab0) == 0x1ab0);
static_assert(offsetof(IndexedOwner, End_1ab8) == 0x1ab8);

// Two qwords per entry, 13 entries starting at +0x1080.
struct QwordPair {
    std::uint64_t First_0;
    std::uint64_t Second_8;
};
static_assert(sizeof(QwordPair) == 0x10);

struct PairOwner {
    std::uint8_t Pad0[0x1080];
    QwordPair Slots_1080[13];
};
static_assert(offsetof(PairOwner, Slots_1080) == 0x1080);

// Object with a float scale at +0x658.
struct ScaleOwner {
    std::uint8_t Pad0[0x658];
    float Scale_658;
};
static_assert(offsetof(ScaleOwner, Scale_658) == 0x658);

// Output of the 0x...58 slot call: a float at +0x14.
// The original passes a 0x20-byte stack buffer (rsp+0x20..0x40).
struct DistanceOut {
    std::uint8_t Pad0[0x14];
    float Value_14;
    std::uint8_t Pad18[8];
};
static_assert(sizeof(DistanceOut) == 0x20);
static_assert(offsetof(DistanceOut, Value_14) == 0x14);

}  // namespace

namespace leaf {

// 0x140177260. Original name unknown. Calls slot 0x50 of the object in the
// global at 0x140a6d478 as (object, a, b, c, 0, 3, value), where the values
// come from the pair of globals selected by the byte at 0x140a6d390. Returns
// true when the result is 0. Used by other groups as leaf::Name.
bool Test_Global_Slot50_Result_Is_Zero(std::uint32_t value) {
    const bool use_first = *engine::graphics::Display_Field<std::uint8_t,0x0>() != 0;
    const auto* block = (use_first ? engine::graphics::Display_Field<Block16,0x20>() : engine::graphics::Fullscreen_Field<Block16>());
    const auto* side = *(use_first ? engine::graphics::Display_Field<Dword4Object*,0x10>() : engine::graphics::Display_Field<Dword4Object*,0x58>());
    const auto* source = *(use_first ? engine::graphics::Display_Field<std::uint32_t*,0x18>() : engine::graphics::Display_Field<std::uint32_t*,0x60>());
    void* object = *engine::graphics::Api_Field<void*>();
    const std::uint32_t high = static_cast<std::uint32_t>(block->Qword_8 >> 32);
    void** vtable = *static_cast<void***>(object);
    using SlotFn = std::int32_t (*)(void*, std::uint32_t, std::uint32_t, std::uint32_t,
                                    std::uint32_t, std::uint32_t, std::uint32_t);
    const std::int32_t result = reinterpret_cast<SlotFn>(vtable[0x50 / 8])(
        object, *source, side->Dword_4, high, 0U, 3U, value);
    return result == 0;
}
REIMPL_REPLACE(0x140177260, leaf::Test_Global_Slot50_Result_Is_Zero);

}  // namespace leaf

namespace {

// 0x14033fce0. Original name unknown. For each non-null item in the list, calls
// 0x1402a6430(manager+0x18, item, id, 0) where manager is the global at
// 0x140b15418 (read again for every item).
void Call_Item_Hook_For_Each(void* self) {
    auto* owner = static_cast<ItemListOwner*>(self);
    for (std::int32_t i = 0; i < owner->Count_40; ++i) {
        void* item = owner->Items_38[i];
        if (item != nullptr) {
            Manager18* manager = *engine::modes::Manager_Field<Manager18*,0x38>();
            leaf::Detach_Player_Membership_RH(manager->Sub_18, item, owner->Id_1c, std::uint32_t{0});
        }
    }
}
REIMPL_REPLACE(0x14033fce0, Call_Item_Hook_For_Each);

// 0x14033fe20. Original name unknown. True when the id is not -1 and the kind
// is 3.
bool Id_Set_And_Kind_Is_3(void* self) {
    auto* owner = static_cast<KindIdOwner*>(self);
    return owner->Id_1c != -1 && owner->Kind_18 == 3;
}
REIMPL_REPLACE(0x14033fe20, Id_Set_And_Kind_Is_3);

// 0x140340480. Original name unknown. Sets bit 0x20 of the byte at +0x3a0 of
// every non-null item in the list.
void Set_Flag_20_On_Each_Item(void* self) {
    auto* owner = static_cast<ItemListOwner*>(self);
    for (std::int32_t i = 0; i < owner->Count_40; ++i) {
        auto* item = static_cast<FlaggedItem*>(owner->Items_38[i]);
        if (item != nullptr) {
            item->Flags_3a0 = static_cast<std::uint8_t>(item->Flags_3a0 | 0x20);
        }
    }
}
REIMPL_REPLACE(0x140340480, Set_Flag_20_On_Each_Item);

// 0x1403408b0. Original name unknown. When id != -1, the object is not flagged
// at +0x7e, its id equals the argument and its kind is 1, creates a 0x50-byte
// object (0x140532570), sets it up with 0x140532620(object, id, true) and
// registers it with 0x1403b01f0 on the global at 0x140b2ed18. The registration
// happens even when the allocation returned null (object is then null).
void Create_Child_When_Id_Matches(void* self, std::int32_t id) {
    auto* owner = static_cast<KindIdOwner*>(self);
    if (id == -1 || owner->Flag_7e == 1 || owner->Id_1c != id || owner->Kind_18 != 1) {
        return;
    }
    void* created = nullptr;
    void* allocation = reimpl::call<void*>(0x140769c58, std::uintptr_t{0x50});
    if (allocation != nullptr) {
        created = static_cast<void*>(leaf::Construct_Retreat_Event(allocation));
    }
    leaf::Set_State_And_Flag_RX(created, id, true);
    leaf::Add_Outgoing_Event_SL(events::Outgoing_Field<void>(), created);
}
REIMPL_REPLACE(0x1403408b0, Create_Child_When_Id_Matches);

// 0x140340ac0. Original name unknown. Returns 0 when the count at +0x28 is not
// positive. Otherwise returns min(1.0, count / (float(global int at 0x140b0a340)
// * global float at 0x140b16db0)), with 0 when that quotient is negative. The
// min is an minss, so a NaN quotient is returned unchanged.
float Count_Ratio_Clamped(void* self) {
    auto* owner = static_cast<CountOwner*>(self);
    if (owner->Count_28 <= 0) {
        return 0.0f;
    }
    const float scale = static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>()) *
                        *engine::config::Game_Constants_Field<float,0x15b0>();
    const float quotient = static_cast<float>(owner->Count_28) / scale;
    if (0.0f > quotient) {
        return 0.0f;
    }
    return (1.0f < quotient) ? 1.0f : quotient;  // 0x1407ffaf8 is 1.0f
}
REIMPL_REPLACE(0x140340ac0, Count_Ratio_Clamped);

// 0x14034b330. Original name unknown. With a child at +0x80, returns bit 1 of
// the byte at +0x3e4 of that child; with no child, returns true.
bool Child_Flag_3e4_Bit1_Or_True(void* self) {
    auto* owner = static_cast<ChildOwner*>(self);
    if (owner->Child_80 != nullptr) {
        return ((owner->Child_80->Flags_3e4 >> 1) & 1) != 0;
    }
    return true;
}
REIMPL_REPLACE(0x14034b330, Child_Flag_3e4_Bit1_Or_True);

// 0x14034ceb0. Original name unknown. With a child at +0x80, returns bit 7 of
// the byte at +0x3e2 of that child; with no child, returns false.
bool Child_Flag_3e2_Bit7_Or_False(void* self) {
    auto* owner = static_cast<ChildOwner*>(self);
    if (owner->Child_80 != nullptr) {
        return (owner->Child_80->Flags_3e2 >> 7) != 0;
    }
    return false;
}
REIMPL_REPLACE(0x14034ceb0, Child_Flag_3e2_Bit7_Or_False);

// 0x140358610. Original name unknown. Calls 0x1402696f0 on the first qword of
// self, then tail-jumps to 0x140268fb0 with the same first qword. rdx, r8 and
// r9 are not read by either callee (leaf_vu); 0x140268fb0 is void, so the
// result is 0 (no direct caller reads rax).
std::uint64_t Forward_Inner_Then_Tail(void** self, std::uintptr_t /*rdx*/, std::uintptr_t /*r8*/,
                                      std::uintptr_t /*r9*/) {
    leaf::Update_Minimap_Terrain_VU(*self);
    leaf::Update_Minimap_Overlay_VU(*self);
    return 0;  // void tail callee; no direct caller reads rax
}
REIMPL_REPLACE(0x140358610, Forward_Inner_Then_Tail);

// 0x140358e90. Original name unknown. Sets the byte at +0x134 of the object
// held in the first qword of self, unless that qword is null.
void Set_Target_Byte_134(void** self, std::uint8_t value) {
    if (*self != nullptr) {
        static_cast<Target134*>(*self)->Byte_134 = value;
    }
}
REIMPL_REPLACE(0x140358e90, Set_Target_Byte_134);

// 0x140359a90. Original name unknown. When the dword at +0x4e8 is 0 and the
// object in the first qword is non-null, calls 0x14026add0(object, copy) where
// copy holds the three dwords at values. The original leaves r8 and r9 untouched
// for that call (0x14026add0 reads them), so they are parameters too.
void Submit_Vec3_If_Idle(void* self, const std::uint32_t* values, std::uint32_t r8,
                         std::uint32_t r9) {
    auto* holder = static_cast<Holder4e8*>(self);
    if (holder->Flag_4e8 == 0 && holder->Object_0 != nullptr) {
        std::uint32_t copy[3] = {values[0], values[1], values[2]};
        leaf::Write_Image_Pixel_OK(holder->Object_0, reinterpret_cast<const float*>(copy), r8, r9);
    }
}
REIMPL_REPLACE(0x140359a90, Submit_Vec3_If_Idle);

// 0x14035f6b0. Original name unknown. True when the count at +0xc is 1, 2 or 4.
bool Count_Is_1_2_Or_4(void* self) {
    const std::int32_t count = static_cast<CountC*>(self)->Count_c;
    return (((static_cast<std::uint32_t>(count) - 1U) & 0xfffffffcU) == 0) && count != 3;
}
REIMPL_REPLACE(0x14035f6b0, Count_Is_1_2_Or_4);

// 0x140362510. Original name unknown. When the pointer at +0x2d8 is null, the
// string at +0x2f0 (its size) is empty, param_2 is non-null, the name is
// non-null and the flag at +0x2d4 is 0, stores param_2 at +0x2d8, assigns the
// name to the string at +0x2e0 and returns true.
bool Set_Pending_Name_Once(void* self, void* pointer, const char* name) {
    auto* owner = static_cast<PendingNameOwner*>(self);
    if (owner->Ptr_2d8 != nullptr || owner->Name_2e0.Size_10 != 0 || pointer == nullptr ||
        name == nullptr || owner->Flag_2d4 != 0) {
        return false;
    }
    owner->Ptr_2d8 = pointer;
    std::size_t length = 0;
    while (name[length] != '\0') {
        ++length;
    }
    leaf::Assign_String_TA(static_cast<void*>(&owner->Name_2e0), name, length);
    return true;
}
REIMPL_REPLACE(0x140362510, Set_Pending_Name_Once);

// 0x140362ad0. Original name unknown. Appends the pair (first, second) to the
// global vector at 0x140b2c1e0: in place when there is room, otherwise through
// the reallocating insert 0x140117a40.
void Push_Pair_To_Global_Vector(std::uint64_t first, std::uint64_t second) {
    engine::modes::Queue_World_Callback({reinterpret_cast<void(*)(void*,void*)>(first),reinterpret_cast<void*>(second)});
}
REIMPL_REPLACE(0x140362ad0, Push_Pair_To_Global_Vector);

// 0x140362b20. Original name unknown. For each of the five globals at
// 0x140b2c1f8, 0x140b2c200, 0x140b2c208, 0x140b2c210 and 0x140b2c218 in order,
// calls vtable slot 1 of a non-null object and clears the global.
void Release_Five_Global_Objects() {engine::graphics::Release_Startup_Targets();}

REIMPL_REPLACE(0x140362b20, Release_Five_Global_Objects);

// 0x140366930. Original name unknown. Copies the entries in [first, last) to
// dest (0x28-byte entries: the string is assigned through 0x140022730 unless the
// destination is the source itself, then the int at +0x20 is copied). Returns
// the destination after the last entry.
NamedIntEntry* Copy_Named_Int_Entries(NamedIntEntry* first, NamedIntEntry* last,
                                      NamedIntEntry* dest) {
    for (; first != last; ++first, ++dest) {
        if (dest != first) {
            const char* source = String_Data(&first->Name_0);
            leaf::Assign_String_TA(static_cast<void*>(&dest->Name_0), source,
                               first->Name_0.Size_10);
        }
        dest->Value_20 = first->Value_20;
    }
    return dest;
}
REIMPL_REPLACE(0x140366930, Copy_Named_Int_Entries);

// 0x140370f70. Original name unknown. Returns the float at +0x166c of self when
// obj is non-null, its kind at +0x110 is not 1 and equals self's kind at +0x1664;
// otherwise 0.
float Value_If_Kind_Equals_Owner(void* self, void* obj) {
    auto* owner = static_cast<KindFloatOwner*>(self);
    if (obj != nullptr) {
        const std::int32_t kind = static_cast<KindObject*>(obj)->Kind_110;
        if (kind != 1 && kind == owner->Kind_1664) {
            return owner->Value_166c;
        }
    }
    return 0.0f;
}
REIMPL_REPLACE(0x140370f70, Value_If_Kind_Equals_Owner);

// 0x140370fa0. Original name unknown. Like 0x140370f70 but returns the float
// when the object's kind is not 1 and differs from self's kind at +0x1664.
float Value_If_Kind_Differs_From_Owner(void* self, void* obj) {
    auto* owner = static_cast<KindFloatOwner*>(self);
    if (obj != nullptr) {
        const std::int32_t kind = static_cast<KindObject*>(obj)->Kind_110;
        if (kind != 1 && kind != owner->Kind_1664) {
            return owner->Value_166c;
        }
    }
    return 0.0f;
}
REIMPL_REPLACE(0x140370fa0, Value_If_Kind_Differs_From_Owner);

// 0x140371650. Original name unknown. Returns the data of the string attached
// to the id (slots at 0x2464, 0x2608 and 0x27a8), or null when the id is -1 or
// matches no slot.
char* Name_Data_For_Id(void* self, std::int32_t id) {
    if (id == -1) {
        return nullptr;
    }
    auto* table = static_cast<SlotTable*>(self);
    if (id == table->Id_2464) {
        return const_cast<char*>(String_Data(&table->Name_2530));
    }
    if (id == table->Id_2608) {
        return const_cast<char*>(String_Data(&table->Name_26d0));
    }
    if (id == table->Id_27a8) {
        return const_cast<char*>(String_Data(&table->Name_2870));
    }
    return nullptr;
}
REIMPL_REPLACE(0x140371650, Name_Data_For_Id);

// 0x1403716b0. Original name unknown. Returns the float attached to the id
// (slots at 0x2464, 0x2608 and 0x27a8), or 0 when the id is -1 or matches no slot.
float Float_Value_For_Id(void* self, std::int32_t id) {
    if (id == -1) {
        return 0.0f;
    }
    auto* table = static_cast<SlotTable*>(self);
    if (id == table->Id_2464) {
        return table->Value_25e0;
    }
    if (id == table->Id_2608) {
        return table->Value_2780;
    }
    if (id == table->Id_27a8) {
        return table->Value_2920;
    }
    return 0.0f;
}
REIMPL_REPLACE(0x1403716b0, Float_Value_For_Id);

// 0x140371ba0. Original name unknown. Returns the uint32 at +0x88 of the entry
// at index in the pointer vector at +0x1ab0 (count = (end - begin) / 8), or 0
// when the index is out of range or the entry is null.
std::uint32_t Value_At_Index(void* self, std::int32_t index) {
    auto* owner = static_cast<IndexedOwner*>(self);
    const std::int64_t count = (reinterpret_cast<std::intptr_t>(owner->End_1ab8) -
                                reinterpret_cast<std::intptr_t>(owner->Begin_1ab0)) >>
                               3;
    if (count != 0 && index >= 0 && static_cast<std::int32_t>(count) > index) {
        IndexedEntry* entry = owner->Begin_1ab0[index];
        if (entry != nullptr) {
            return entry->Value_88;
        }
    }
    return 0U;
}
REIMPL_REPLACE(0x140371ba0, Value_At_Index);

// 0x140372bb0. Original name unknown. Copies the string into the global buffer
// at 0x140b2c260 (including its terminator), upper-cases it in place with the
// CRT routine at 0x14077fe18 and returns the CRC32 of the buffer, with the
// length taken from the low dword of the string size (crc32 seed 0).
std::uint32_t Crc32_Of_Uppercase_Name(const StringField* name) {
    const char* source = String_Data(name);
    char* buffer = foundation::Type_Name_Buffer();
    for (std::size_t i = 0;; ++i) {
        buffer[i] = source[i];
        if (buffer[i] == '\0') {
            break;
        }
    }
    foundation::Uppercase(buffer);
    return game::crc32_bytes(buffer, static_cast<std::uint32_t>(name->Size_10), 0U);
}
REIMPL_REPLACE(0x140372bb0, Crc32_Of_Uppercase_Name);

// 0x140372f60. Original name unknown. Chooses an id (vtable slot 0xe0 of the
// global at 0x140b15418 when it is set, else the dword at 0x140b153fc) and looks
// up an object with 0x1403729f0(self, id, 0, 0). A null result gives 0. Otherwise
// the object's vtable slot 0x58 fills a 20-byte output whose float at +0x14 is
// taken as absolute value (0x1407760bc, fabs) and multiplied by the float at
// +0x658 of self.
float Scaled_Distance_From_Lookup(void* self) {
    auto* owner = static_cast<ScaleOwner*>(self);
    std::uint32_t id;
    void* manager = *engine::modes::Manager_Field<void*,0x38>();
    if (manager != nullptr) {
        using IdFn = std::uint32_t (*)(void*);
        void** vtable = *static_cast<void***>(manager);
        id = reinterpret_cast<IdFn>(vtable[0xe0 / 8])(manager);
    } else {
        id = *engine::modes::Manager_Field<std::uint32_t,0x1c>();
    }
    void* found = static_cast<void*>(leaf::Get_Type_Model_YP(self, static_cast<std::int32_t>(id), nullptr));
    if (found == nullptr) {
        return 0.0f;
    }
    DistanceOut out{};
    void** vtable = *static_cast<void***>(found);
    reinterpret_cast<void (*)(void*, void*)>(vtable[0x58 / 8])(found, &out);
    const double magnitude = foundation::Absolute(static_cast<double>(out.Value_14));
    return static_cast<float>(magnitude) * owner->Scale_658;
}
REIMPL_REPLACE(0x140372f60, Scaled_Distance_From_Lookup);

// 0x140373800. Original name unknown. Returns the first qword of the pair at
// index + 0x108 (pairs of 16 bytes from +0x1080), or 0 when index > 12 (unsigned).
std::uint64_t Pair_First_At_Index(void* self, std::uint32_t index) {
    if (index > 0xc) {
        return 0;
    }
    return static_cast<PairOwner*>(self)->Slots_1080[index].First_0;
}
REIMPL_REPLACE(0x140373800, Pair_First_At_Index);

}  // namespace

namespace leaf {
std::uint32_t Crc32_Of_Uppercase_Name(const void* name) { return ::Crc32_Of_Uppercase_Name(static_cast<const StringField*>(name)); }
}

namespace leaf {
std::uint32_t Value_At_Index(void* self, std::int32_t index) { return ::Value_At_Index(self, index); }
}

namespace leaf {
std::uint64_t Forward_Inner_Then_Tail_BA_Entry(void** self, std::uintptr_t rdx, std::uintptr_t r8, std::uintptr_t r9) {
    return ::Forward_Inner_Then_Tail(self, rdx, r8, r9);
}
}

namespace leaf {
void Set_Target_Byte_134_BA_Entry(void* self, std::uint8_t value) {
    ::Set_Target_Byte_134(static_cast<void**>(self), value);
}
}

namespace leaf { void* Copy_Named_Int_Entries_BA(void* first,void* last,void* destination) { return ::Copy_Named_Int_Entries(static_cast<NamedIntEntry*>(first),static_cast<NamedIntEntry*>(last),static_cast<NamedIntEntry*>(destination)); } }

namespace leaf {
float Value_If_Kind_Equals_Owner_BA(void* self,void* object){return ::Value_If_Kind_Equals_Owner(self,object);}
float Value_If_Kind_Differs_From_Owner_BA(void* self,void* object){return ::Value_If_Kind_Differs_From_Owner(self,object);}
}

namespace leaf {float Scaled_Count_Ratio_BA(void* self){return ::Count_Ratio_Clamped(self);}}

namespace behaviors {float Planet_Credit_Reward(void* type,std::int32_t kind){return ::Float_Value_For_Id(type,kind);}}

namespace leaf {bool Count_Is_1_2_Or_4_BA(void* object){return ::Count_Is_1_2_Or_4(object);}}
