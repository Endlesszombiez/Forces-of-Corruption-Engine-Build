// Leaf group gf: tracked-object list updates, a child-id lookup with a flag
// check, and a registry notify that forwards through a field. Original names
// are unknown for these routines; the names describe what they do.

#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "leaf_api_gf.hpp"

#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"

namespace leaf_gf {

// Pointer vector as the owners lay it out: VTable, Entries, Count, Capacity.
struct PointerListGF {
    void* VTable;
    void** Entries;
    std::int32_t Count;
    std::uint32_t Capacity;
};
static_assert(sizeof(PointerListGF) == 0x18);
static_assert(offsetof(PointerListGF, Entries) == 0x8);
static_assert(offsetof(PointerListGF, Count) == 0x10);
static_assert(offsetof(PointerListGF, Capacity) == 0x14);

// Owner whose tracked-object list is at kBase. The four originals are the same
// routine (sibling 0x14044aae0 with list base 0x2a0) and differ only in kBase.
template <std::size_t kBase>
struct TrackingOwnerGF {
    std::uint8_t Pad0[kBase];
    PointerListGF Objects;
};

// Adds entry to the list when enabled is 1 and it is not already there; removes
// the first matching entry (via Erase_Pointer_Vector_BP) when enabled is 0. Any
// other enabled value does nothing when the entry is absent. Grows the list by
// max(capacity / 10, 10) through Resize_Pointer_Vector_BV, keeping the
// activate flag at 0 and passing enabled as preserve, as the original does.
template <std::size_t kBase>
void Set_Unique_Tracked_Object_At(void* object, void* entry, std::uint8_t enabled) {
    auto* list = &static_cast<TrackingOwnerGF<kBase>*>(object)->Objects;
    const std::int32_t count = list->Count;
    for (std::int32_t i = 0; i < count; ++i) {
        if (list->Entries[i] == entry) {
            if (enabled == 0) {
                leaf::Erase_Pointer_Vector_BP(list, i);
            }
            return;
        }
    }
    if (enabled != 1) {
        return;
    }
    // Capacity is a 31-bit field: the original shifts it left and back arithmetically.
    std::int32_t capacity = static_cast<std::int32_t>(list->Capacity << 1) >> 1;
    if (list->Count >= capacity) {
        std::int32_t growth = capacity / 10;
        if (growth < 10) {
            growth = 10;
        }
        leaf::Resize_Pointer_Vector_BV(list, static_cast<std::uint32_t>(capacity + growth), 0, enabled);
    }
    // Count is read again here: the resize may have changed the entries pointer.
    list->Entries[list->Count] = entry;
    list->Count += 1;
}

// Flag-table check on the child found by id. The byte at +0x335 selects the
// id source: 0xff uses +0x58, otherwise the sub-object at +0xb8 gives +0x74
// (use_74 nonzero) or +0x6c. The found owner is looked up in the global owner
// manager; the result is true when the flag entry for that owner is zero.
struct ChildIdSubGF {
    std::uint8_t Pad0[0x6c];
    std::int32_t Value_6c;
    std::uint8_t Pad70[0x4];
    std::int32_t Value_74;
};
static_assert(offsetof(ChildIdSubGF, Value_6c) == 0x6c);
static_assert(offsetof(ChildIdSubGF, Value_74) == 0x74);

struct ChildIdOwnerGF {
    std::uint8_t Pad0[0x58];
    std::int32_t Value_58;
    std::uint8_t Pad5c[0xb8 - 0x5c];
    ChildIdSubGF* Sub_b8;
    std::uint8_t Pad_c0[0x335 - 0xc0];
    std::uint8_t Flag_335;
};
static_assert(offsetof(ChildIdOwnerGF, Value_58) == 0x58);
static_assert(offsetof(ChildIdOwnerGF, Sub_b8) == 0xb8);
static_assert(offsetof(ChildIdOwnerGF, Flag_335) == 0x335);

// The flag table is read from the second argument (obj). Its body is the same
// as the local helper that 0x1402823e0 holds (owner +0x370 is an int32 table
// indexed by the object's int32 index at +0x4c); it is not exported, so it is
// repeated here.
struct FlagTableOwnerGF {
    std::uint8_t Pad0[0x370];
    std::int32_t* Flags_370;
};
static_assert(offsetof(FlagTableOwnerGF, Flags_370) == 0x370);

struct IndexedObjectGF {
    std::uint8_t Pad0[0x4c];
    std::int32_t Index_4c;
};
static_assert(offsetof(IndexedObjectGF, Index_4c) == 0x4c);

static bool Flag_Table_Is_Clear_Local(void* owner, void* object) {
    auto* table = static_cast<FlagTableOwnerGF*>(owner)->Flags_370;
    return table[static_cast<IndexedObjectGF*>(object)->Index_4c] == 0;
}

bool Child_Id_Lookup_Then_Flag_Clear(void* self, void* obj, std::uint8_t use_74) {
    auto* owner = static_cast<ChildIdOwnerGF*>(self);
    std::int32_t id;
    if (owner->Flag_335 == 0xff) {
        id = owner->Value_58;
    } else {
        ChildIdSubGF* sub = owner->Sub_b8;
        id = (use_74 != 0) ? sub->Value_74 : sub->Value_6c;
    }
    void* found = collision::Find_Owner_By_Index(collision::Owner_Manager(), id);
    if (obj == nullptr || found == nullptr) {
        return false;
    }
    return Flag_Table_Is_Clear_Local(obj, found);
}

// Same loop as leaf_ei::Notify_Registry_Entries (0x1404d9df0): for each entry of
// the global owner registry, calls the callee with (entry, arg) when the entry
// is non-null. Here the callee is 0x14027ff80, which only forwards: it reads the
// pointer at entry +0x360, and when that pointer is non-null calls 0x1404af9b0
// with (that pointer, arg). That forward is repeated directly.
struct NotifyEntryGF {
    std::uint8_t Pad0[0x360];
    void* Field_360;
};
static_assert(offsetof(NotifyEntryGF, Field_360) == 0x360);

void Notify_Registry_Entries_Field_360(void* /*unused rcx*/, void* arg) {
    const auto begin = *::players::Primary_Field<std::uintptr_t>();
    const auto end = *::players::Primary_Field<std::uintptr_t, 0x8>();
    const auto count = static_cast<std::int32_t>(static_cast<std::int64_t>(end - begin) >> 3);
    for (std::int32_t i = 0; i < count; ++i) {
        void* entry = collision::Find_Owner_By_Index(collision::Owner_Manager(), i);
        if (entry != nullptr) {
            void* field = static_cast<NotifyEntryGF*>(entry)->Field_360;
            if (field != nullptr) {
                leaf::Remove_Inactive_Child_SW(field, arg, 0, 0);  // r8/r9: leftovers of the original loop
            }
        }
    }
}

}  // namespace leaf_gf

namespace leaf {
bool Child_Id_Lookup_Then_Flag_Clear(void* self, void* obj, std::uint8_t use_74) {
    return leaf_gf::Child_Id_Lookup_Then_Flag_Clear(self, obj, use_74);
}
}  // namespace leaf

REIMPL_REPLACE(0x14044aba0, (leaf_gf::Set_Unique_Tracked_Object_At<0x300>));
REIMPL_REPLACE(0x14044ac60, (leaf_gf::Set_Unique_Tracked_Object_At<0x2d0>));
REIMPL_REPLACE(0x14044ad20, (leaf_gf::Set_Unique_Tracked_Object_At<0x2b8>));
REIMPL_REPLACE(0x14044ade0, (leaf_gf::Set_Unique_Tracked_Object_At<0x2e8>));
REIMPL_REPLACE(0x14039a2c0, leaf::Child_Id_Lookup_Then_Flag_Clear);
REIMPL_REPLACE(0x1404d9cd0, leaf_gf::Notify_Registry_Entries_Field_360);
