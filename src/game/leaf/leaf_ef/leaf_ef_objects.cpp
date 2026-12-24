#include "game/leaf/leaf_ef/maximum_technology.hpp"
#include "game/players/credit_queues.hpp"
#include "game/render/weather.hpp"
#include "game/ability/callbacks.hpp"
#include "game/render/occlusion_cache.hpp"
#include "game/simulation/auto_resolve.hpp"
#include "game/audio/sfx_manager.hpp"
// Leaf group ef: small object routines. Original names are unknown for all of
// them; the names describe what each routine does.

#include "game/players/registry_access.hpp"
#include "core/hook.hpp"

#include <algorithm>
#include <cstddef>
#include <cstdint>

#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ai/leaf_api_ai.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_kt/leaf_api_kt.hpp"
#include "game/leaf/leaf_ks/leaf_api_ks.hpp"
#include "game/leaf/leaf_lh/leaf_api_lh.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"

namespace leaf_ef {
namespace {

// Entry list (0x140489bb0, 0x14048b7d0, 0x14048b800). The owner keeps a list
// holder pointer at +0x30 (its first qword is the first node), a count at +0x38
// and a pointer vector at +0x68 (begin) and +0x70 (end) whose size must equal
// the count for the lookups to answer.
struct EntryListNode {
    std::uint8_t Unknown00[0x28];
    void* Value28;  // object of 0x60 bytes, destroyed and freed by Destroy_Entry_List
};
static_assert(offsetof(EntryListNode, Value28) == 0x28);

struct EntryListHead {
    EntryListNode* FirstNode00;
};
static_assert(offsetof(EntryListHead, FirstNode00) == 0x0);

struct EntryOwner {
    std::uint8_t Flag00;  // cleared when the list has been emptied
    std::uint8_t Unknown01[0x2f];
    EntryListHead* ListHead30;
    std::uintptr_t Count38;
    std::uint8_t Unknown40[0x28];
    void** Begin68;
    void** End70;
};
static_assert(offsetof(EntryOwner, Flag00) == 0x0);
static_assert(offsetof(EntryOwner, ListHead30) == 0x30);
static_assert(offsetof(EntryOwner, Count38) == 0x38);
static_assert(offsetof(EntryOwner, Begin68) == 0x68);
static_assert(offsetof(EntryOwner, End70) == 0x70);

// Number of pointer slots between Begin68 and End70 (the original's sar 3).
std::intptr_t Pointer_Slot_Count(const EntryOwner* self) {
    return (reinterpret_cast<std::intptr_t>(self->End70) - reinterpret_cast<std::intptr_t>(self->Begin68)) >> 3;
}

// Object of an entry-table element. Only the two pointers used here are named.
struct EntryObject {
    std::uint8_t Unknown00[0x1360];
    void* Pointer1360;
    std::uint8_t Unknown1368[0x8];
    void* Pointer1370;
};
static_assert(offsetof(EntryObject, Pointer1360) == 0x1360);
static_assert(offsetof(EntryObject, Pointer1370) == 0x1370);

// 0x78-byte element of an entry table.
struct Entry78 {
    std::uint8_t Unknown00[0x20];
    void* Object20;
    std::uint8_t Flag28;
    std::uint8_t Unknown29[0x17];
    std::int32_t Count40;
    std::uint8_t Unknown44[0x24];
    std::int32_t* Array68;
    std::uint8_t Unknown70[0x8];
};
static_assert(sizeof(Entry78) == 0x78);
static_assert(offsetof(Entry78, Object20) == 0x20);
static_assert(offsetof(Entry78, Flag28) == 0x28);
static_assert(offsetof(Entry78, Count40) == 0x40);
static_assert(offsetof(Entry78, Array68) == 0x68);

// Table of Entry78 elements: begin pointer at +0x20 and count at +0x28.
struct EntryTable {
    std::uint8_t Unknown00[0x20];
    Entry78* Entries20;
    std::int32_t Count28;
};
static_assert(offsetof(EntryTable, Entries20) == 0x20);
static_assert(offsetof(EntryTable, Count28) == 0x28);

// Global pointer vector at 0x140a16fd0 (begin, end). Its elements carry an
// int at +0x84 (0x140294bc0 returns the element for an index).
struct PointerVectorHeader {
    void** Begin00;
    void** End08;
};
static_assert(offsetof(PointerVectorHeader, End08) == 0x8);

struct OwnerEntry {
    std::uint8_t Unknown00[0x84];
    std::int32_t Value84;
};
static_assert(offsetof(OwnerEntry, Value84) == 0x84);

// Destroys every entry of the list (original name unknown). Each node's
// object at +0x28 gets its destructor (0x1405dcee0) and a 0x60-byte free; the
// node comes off through 0x140069ba0 and is freed as 0x30 bytes. Repeats until
// the count at +0x38 is zero, then clears the flag at +0.
void Destroy_Entry_List(void* self_void) {
    engine::graphics::Clear_Weather(*static_cast<engine::graphics::Weather_Database*>(self_void));
}

// Flag byte used by Set_Flag34_On_Entries: the global at 0x140a2aa38 holds the
// last value written, and each entry's object gets the value at +0x34.
struct FlaggedObject {
    std::uint8_t Unknown00[0x34];
    std::uint8_t Flag34;
};
static_assert(offsetof(FlaggedObject, Flag34) == 0x34);

struct FlaggedEntry {
    std::uint8_t Unknown00[0x18];
    FlaggedObject* Object18;
};
static_assert(sizeof(FlaggedEntry) == 0x20);
static_assert(offsetof(FlaggedEntry, Object18) == 0x18);

// Original name unknown. Stores value in the global byte at 0x140a2aa38, then
// writes it to +0x34 of the object at +0x18 of every entry of the global array
// at 0x140a2aa28 (count dword at 0x140a2aa30, stride 0x20).
void Set_Flag34_On_Entries(std::uint8_t value) {
    engine::graphics::Set_Occlusion_Enabled(value);
}

// Original name unknown. Returns the entry at index when the index is in
// range, the owner count (+0x38) equals the pointer-slot count, and the entry
// pointer is taken as is (null entries return null). Otherwise null.
void* Get_Entry_If_Count_Matches(void* self_void, std::int32_t index) {
    auto* self = static_cast<EntryOwner*>(self_void);
    if (index < 0) {
        return nullptr;
    }
    const std::intptr_t size = Pointer_Slot_Count(self);
    if (index >= static_cast<std::int32_t>(size)) {
        return nullptr;
    }
    if (static_cast<std::intptr_t>(self->Count38) != size) {
        return nullptr;
    }
    return self->Begin68[index];
}

// Original name unknown. Returns 0 when the flag at +0 is clear or when the
// count at +0x38 differs from the pointer-slot count; otherwise the count.
std::uintptr_t Get_Count_If_Flag_Set(void* self_void) {
    auto* self = static_cast<EntryOwner*>(self_void);
    if (self->Flag00 == 0) {
        return 0;
    }
    if (self->Count38 != static_cast<std::uintptr_t>(Pointer_Slot_Count(self))) {
        return 0;
    }
    return self->Count38;
}

// Compatibility entry for 48f1b0. Arguments must name callbacks with the
// canonical signatures in callbacks.hpp; production supplies the typed adapter.
bool Store_Three_Globals(std::uintptr_t first, std::uintptr_t second, std::uintptr_t third) {
    return engine::abilities::Initialize_Callbacks(
        reinterpret_cast<engine::abilities::Notification_Callback>(first),
        reinterpret_cast<engine::abilities::Slice_Callback>(second),
        reinterpret_cast<engine::abilities::Neutralize_Callback>(third));
}

// Table of 12-byte records; the kind is the dword at +4 of each record.
struct KindRecord {
    std::int32_t Unknown00;
    std::int32_t Kind04;
    std::int32_t Unknown08;
};
static_assert(sizeof(KindRecord) == 0xc);
static_assert(offsetof(KindRecord, Kind04) == 0x4);

struct KindTable {
    std::uint8_t Unknown00[0x18];
    KindRecord* Records18;
    std::uint8_t Unknown20[0x28];
    std::int32_t Count48;
};
static_assert(offsetof(KindTable, Records18) == 0x18);
static_assert(offsetof(KindTable, Count48) == 0x48);

// Original name unknown. Zeroes the three outputs, then counts the records by
// kind: kind 0 goes to the first output, kind 2 to the second and kind 1 to the
// third (the order the original stores them, not the usual 0/1/2 order).
void Count_Records_By_Kind(void* self_void, std::int32_t* kind0_count, std::int32_t* kind2_count,
                           std::int32_t* kind1_count) {
    auto* self = static_cast<KindTable*>(self_void);
    *kind0_count = 0;
    *kind2_count = 0;
    *kind1_count = 0;
    for (std::int32_t i = 0; i < self->Count48; ++i) {
        const std::int32_t kind = self->Records18[i].Kind04;
        if (kind == 0) {
            ++*kind0_count;
        } else if (kind == 1) {
            ++*kind1_count;
        } else if (kind == 2) {
            ++*kind2_count;
        }
    }
}

// Original name unknown. Creates a 0x2f8-byte object (operator new), runs its
// constructor 0x140490de0 when the allocation succeeded, and stores the four
// arguments and the object (or 0 when the allocation failed) in globals at
// 0x140b31410, 0x140b31418, 0x140b31420, 0x140b31408 and 0x140b31400.
void Install_Globals_With_New_Object(std::uintptr_t first, std::uintptr_t second, std::uintptr_t third,
                                     std::uintptr_t fourth) {
    engine::simulation::Install_Auto_Resolve(first,second,third,fourth);
}

// Ring holder initializer (0x1404967e0). Zeroes six qwords, sets the dword at
// +0x30 to -1, then initializes the two subobjects at +0x38 and +0x78 through
// the ring initializer leaf::Init_Ring_Object. The subobject sizes are not
// known; only their addresses are used.
struct RingHolder {
    std::uint64_t Q00;
    std::uint64_t Q08;
    std::uint64_t Q10;
    std::uint64_t Q18;
    std::uint64_t Q20;
    std::uint64_t Q28;
    std::int32_t Id30;
    std::uint8_t Unknown34[0x4];
    std::uint8_t Ring38[0x40];
    std::uint8_t Ring78[0x40];
};
static_assert(offsetof(RingHolder, Id30) == 0x30);
static_assert(offsetof(RingHolder, Ring38) == 0x38);
static_assert(offsetof(RingHolder, Ring78) == 0x78);

// Original name unknown. Returns the holder (rax = first argument).
void* Init_Holder_With_Two_Rings(void* self) {return engine::players::credits::Construct(self,-1);}

// Original name unknown. Largest value of the int at +0x84 over the pointer
// vector at 0x140a16fd0 (0 for an empty vector). Stores it through out.
void Max_Field84_Over_Owners(std::int32_t* out) {
    auto* vec = ::players::Primary_Field<PointerVectorHeader>();
    const std::intptr_t size = (reinterpret_cast<std::intptr_t>(vec->End08) -
                                reinterpret_cast<std::intptr_t>(vec->Begin00)) >>
                               3;
    const std::int32_t count = static_cast<std::int32_t>(size);
    if (count < 1) {
        *out = 0;
        return;
    }
    std::int32_t current = 0;
    for (std::int32_t i = 0; i < count; ++i) {
        auto* owner = static_cast<OwnerEntry*>(collision::Find_Owner_By_Index(static_cast<void*>(vec), i));
        current = std::max(current, owner->Value84);
    }
    *out = current;
}

// Original name unknown. Returns the pointer at +0x20 of entry index, or null
// when the index is negative or not below the count at +0x28.
void* Get_Entry_Ptr20(void* table_void, std::int32_t index) {
    auto* table = static_cast<EntryTable*>(table_void);
    if (index < 0 || index >= table->Count28) {
        return nullptr;
    }
    return table->Entries20[index].Object20;
}

// Original name unknown. True when the current entry (the index the global
// pointer vector reports through 0x140294a70) has its flag byte set and every
// dword of its array at +0x68 (count at +0x40) is zero. The index is not
// range-checked, as in the original.
bool Current_Entry_Array_Clear(void* table_void) {
    auto* table = static_cast<EntryTable*>(table_void);
    const std::int32_t current = leaf::Current_Pointer_Field_4C(::players::Primary_Field<void>());
    Entry78* entry = table->Entries20 + current;
    if (entry->Flag28 == 0) {
        return false;
    }
    for (std::int64_t i = 0; i < entry->Count40; ++i) {
        if (entry->Array68[i] != 0) {
            return false;
        }
    }
    return true;
}

// Original name unknown. When index is not -1, equals the current index, and
// the entry and its object at +0x1370 are non-null, plays the object's pointer
// at +0x1370 through 0x1402d5290 (sound play) with volume 0.0.
void Play_Entry_Sound_1370(void* table_void, std::int32_t index) {
    auto* table = static_cast<EntryTable*>(table_void);
    if (index == -1) {
        return;
    }
    if (index != leaf::Current_Pointer_Field_4C(::players::Primary_Field<void>())) {
        return;
    }
    auto* object = static_cast<EntryObject*>(table->Entries20[index].Object20);
    if (object == nullptr) {
        return;
    }
    void* sound = object->Pointer1370;
    if (sound == nullptr) {
        return;
    }
    leaf::Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(), sound, 0.0f, std::uint64_t{0},
                       std::int32_t{0});
}

// Same as Play_Entry_Sound_1370 but with the object pointer at +0x1360.
void Play_Entry_Sound_1360(void* table_void, std::int32_t index) {
    auto* table = static_cast<EntryTable*>(table_void);
    if (index == -1) {
        return;
    }
    if (index != leaf::Current_Pointer_Field_4C(::players::Primary_Field<void>())) {
        return;
    }
    auto* object = static_cast<EntryObject*>(table->Entries20[index].Object20);
    if (object == nullptr) {
        return;
    }
    void* sound = object->Pointer1360;
    if (sound == nullptr) {
        return;
    }
    leaf::Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(), sound, 0.0f, std::uint64_t{0},
                       std::int32_t{0});
}

// Two subobjects of a 0x298-offset owner: the flags dword at +0x58 of owner A
// is passed to 0x14039a230 with owner B.
struct SubsystemMasks {
    std::uint8_t Unknown00[0x1648];
    std::uintptr_t Mask1648;
    std::uint8_t Unknown1650[0x1df0 - 0x1650];
    std::uintptr_t Mask1df0;
};
static_assert(offsetof(SubsystemMasks, Mask1648) == 0x1648);
static_assert(offsetof(SubsystemMasks, Mask1df0) == 0x1df0);

struct MaskOwnerA {
    std::uint8_t Unknown00[0x58];
    std::int32_t Id58;
    std::uint8_t Unknown5c[0x298 - 0x5c];
    SubsystemMasks* Sub298;
};
static_assert(offsetof(MaskOwnerA, Id58) == 0x58);
static_assert(offsetof(MaskOwnerA, Sub298) == 0x298);

struct MaskOwnerB {
    std::uint8_t Unknown00[0x298];
    SubsystemMasks* Sub298;
    std::uint8_t Unknown2a0[0x3a0 - 0x2a0];
    std::uint8_t Flags3a0;
};
static_assert(offsetof(MaskOwnerB, Sub298) == 0x298);
static_assert(offsetof(MaskOwnerB, Flags3a0) == 0x3a0);

// Original name unknown. The first argument is not read (rcx is unused).
// True when both owners have their subobject, owner B's flag 0x40 is clear, the
// call 0x14039a230(B, A.Id58, 0) does not return 1, and A's mask 0x1df0 shares a
// bit with B's mask 0x1648.
bool Objects_Mask_Overlap(void* /*unused*/, void* a_void, void* b_void) {
    auto* a = static_cast<MaskOwnerA*>(a_void);
    auto* b = static_cast<MaskOwnerB*>(b_void);
    if (a == nullptr || a->Sub298 == nullptr || b == nullptr || b->Sub298 == nullptr) {
        return false;
    }
    if ((b->Flags3a0 & 0x40) != 0) {
        return false;
    }
    const std::uint8_t result =
        static_cast<std::uint8_t>(leaf::Relate_Flag_Owner_Pair_Entry(static_cast<void*>(b), a->Id58, std::int32_t{0}));
    if (result == 1) {
        return false;
    }
    const std::uintptr_t mask = b->Sub298->Mask1648;
    return (a->Sub298->Mask1df0 & mask) != 0;
}

// Original name unknown. Returns the byte at +0x28 of the object at +0x158 of
// the second argument, or 0 when either pointer is null. The first argument is
// not read (rcx is unused). The byte is zero-extended (movzx eax).
struct Child28Object {
    std::uint8_t Unknown00[0x28];
    std::uint8_t Flag28;
};
static_assert(offsetof(Child28Object, Flag28) == 0x28);

struct HolderWithChild158 {
    std::uint8_t Unknown00[0x158];
    Child28Object* Child158;
};
static_assert(offsetof(HolderWithChild158, Child158) == 0x158);

std::uint32_t Get_Child158_Flag28(void* /*unused*/, void* holder_void) {
    auto* holder = static_cast<HolderWithChild158*>(holder_void);
    if (holder == nullptr || holder->Child158 == nullptr) {
        return 0;
    }
    return holder->Child158->Flag28;
}

}  // namespace

}  // namespace leaf_ef

REIMPL_REPLACE(0x140489bb0, leaf_ef::Destroy_Entry_List);
REIMPL_REPLACE(0x14048a3a0, leaf_ef::Set_Flag34_On_Entries);
REIMPL_REPLACE(0x14048b7d0, leaf_ef::Get_Entry_If_Count_Matches);
REIMPL_REPLACE(0x14048b800, leaf_ef::Get_Count_If_Flag_Set);
REIMPL_REPLACE(0x14048f1b0, leaf_ef::Store_Three_Globals);
REIMPL_REPLACE(0x1404906f0, leaf_ef::Count_Records_By_Kind);
REIMPL_REPLACE(0x1404913a0, leaf_ef::Install_Globals_With_New_Object);
REIMPL_REPLACE(0x1404967e0, leaf_ef::Init_Holder_With_Two_Rings);
REIMPL_REPLACE(0x140490580, leaf_ef::Max_Field84_Over_Owners);
REIMPL_REPLACE(0x140493d30, leaf_ef::Get_Entry_Ptr20);
REIMPL_REPLACE(0x140494480, leaf_ef::Current_Entry_Array_Clear);
REIMPL_REPLACE(0x140495360, leaf_ef::Play_Entry_Sound_1370);
REIMPL_REPLACE(0x1404953d0, leaf_ef::Play_Entry_Sound_1360);
REIMPL_REPLACE(0x140491f80, leaf_ef::Objects_Mask_Overlap);
REIMPL_REPLACE(0x140491f60, leaf_ef::Get_Child158_Flag28);

namespace leaf_ef { void Maximum_Technology(std::int32_t* out) { Max_Field84_Over_Owners(out); } }
