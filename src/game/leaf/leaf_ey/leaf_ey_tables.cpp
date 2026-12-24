#include "game/foundation/type_value_copy.hpp"
// Leaf group ey: table and named-entry routines. Original names are unknown for
// both of them; the names describe what each routine does.

#include "core/hook.hpp"

#include <cstddef>
#include <cstdint>

#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"

namespace leaf_ey {
namespace {

using statics::GameString;

// Owner of the object table at +0x1e0 (count at +0x1e8).
struct TableEntry {  // 24-byte element of the table.
    std::uint8_t Unknown00[8];
    void** Items_08;  // array of object pointers
    std::int32_t Count_10;
    std::uint8_t Unknown14[4];
};
static_assert(sizeof(TableEntry) == 0x18);

struct TableOwner {
    std::uint8_t Unknown00[0x1e0];
    TableEntry* Entries_1E0;
    std::int32_t Count_1E8;
};
static_assert(offsetof(TableOwner, Entries_1E0) == 0x1e0);
static_assert(offsetof(TableOwner, Count_1E8) == 0x1e8);

// Record at +0x298 of the object; its int32 at +0x1de4 is the object's slot.
struct TableGroup {
    std::uint8_t Unknown00[0x1de4];
    std::int32_t Index_1DE4;
};
static_assert(offsetof(TableGroup, Index_1DE4) == 0x1de4);

// The object removed from the table.
struct TableMember {
    std::uint8_t Unknown00[0x58];
    std::int32_t Index_58;  // table index
    std::uint8_t Unknown5C[0x298 - 0x5c];
    TableGroup* Group_298;
    std::uint8_t Unknown_2A0[0x361 - 0x2a0];
    std::uint8_t Flag_361;
    std::uint8_t Unknown362[0x369 - 0x362];
    std::uint8_t Flag_369;
};
static_assert(offsetof(TableMember, Index_58) == 0x58);
static_assert(offsetof(TableMember, Group_298) == 0x298);
static_assert(offsetof(TableMember, Flag_361) == 0x361);
static_assert(offsetof(TableMember, Flag_369) == 0x369);

// ---- 0x140362bb0 -----------------------------------------------------------
// Original name unknown. Clears the object's pointer in the table slot named by
// the object's group, and returns true when it did. Returns false (touching
// nothing) for a null object, for an object whose bytes at +0x361 and +0x369 are
// both 0xff, for an index out of range, or when the slot does not hold this object.
bool Remove_Object_From_Table(void* owner_void, void* object_void) {
    auto* owner = static_cast<TableOwner*>(owner_void);
    auto* object = static_cast<TableMember*>(object_void);
    if (object == nullptr) return false;
    if (object->Flag_361 == 0xff && object->Flag_369 == 0xff) return false;
    const std::int32_t index = object->Index_58;
    if (index < 0 || index >= owner->Count_1E8) return false;
    TableEntry* entry = owner->Entries_1E0 + index;
    TableGroup* group = object->Group_298;
    if (group == nullptr) return false;
    const std::int32_t slot = group->Index_1DE4;
    if (slot < 0 || slot >= entry->Count_10) return false;
    if (entry->Items_08[slot] != object_void) return false;
    entry->Items_08[slot] = nullptr;
    return true;
}

// Named entry: a std::string at +0 and a qword at +0x20 (0x28 bytes).
struct NamedEntry {
    statics::GameString Text_00;
    std::uint64_t Value_20;
};
static_assert(sizeof(NamedEntry) == 0x28);

// ---- 0x14036fef0 -----------------------------------------------------------
// Original name unknown. Copy-assigns a named entry: the text goes through
// string::assign (0x140022730) unless the source and destination are the same
// object, then the qword at +0x20 is copied. Returns the destination.
void* Assign_Named_Entry(void* dest_void, const void* src_void) {
    auto* dest = static_cast<NamedEntry*>(dest_void);
    const auto* src = static_cast<const NamedEntry*>(src_void);
    if (dest != src) {
        static_cast<void*>(leaf::Assign_String_TA(dest_void, src->Text_00.c_str(), src->Text_00.Size));
    }
    dest->Value_20 = src->Value_20;
    return dest_void;
}

}  // namespace
}  // namespace leaf_ey

REIMPL_REPLACE(0x140362bb0, leaf_ey::Remove_Object_From_Table);
REIMPL_REPLACE(0x14036fef0, leaf_ey::Assign_Named_Entry);

namespace leaf { void* Assign_Named_Entry_EY(void* destination,const void* source) { return leaf_ey::Assign_Named_Entry(destination,source); } }
