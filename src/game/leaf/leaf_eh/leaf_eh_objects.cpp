#include "game/foundation/owned_c_string.hpp"
#include "game/foundation/named_reference_registry.hpp"
#include "game/modes/manager.hpp"
#include "game/leaf/leaf_eh/leaf_api_eh.hpp"
// Leaf group eh: small object routines. Original names are unknown for all of
// them; the names describe what each routine does.

#include "core/hook.hpp"

#include <cstddef>
#include <cstdint>
#include <cstring>

#include "game/core/debug.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_cr/leaf_api_cr.hpp"
#include "game/leaf/leaf_eg/leaf_api_eg.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_kz/leaf_api_kz.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"

namespace leaf_eh {
namespace {

// Global registry manager at 0x140b15418. Its dword at +0x10 is read by the
// commit routine; the sub-object at +0xa0 is passed to 0x14032ab70.
struct RegistryManager {
    std::uint8_t Unknown00[0x10];
    std::int32_t Id10;
    std::uint8_t Unknown14[0x8c];
    std::uint8_t SubObjectA0;
};
static_assert(offsetof(RegistryManager, Id10) == 0x10);
static_assert(offsetof(RegistryManager, SubObjectA0) == 0xa0);

// Pending-value latch: two flag bytes, a qword cleared on commit, a registry
// id, the committed value and the pending value (-1 when idle).
struct PendingLatch {
    std::uint8_t Unknown00[0x2e2];
    std::uint8_t Flag2E2;
    std::uint8_t Flag2E3;
    std::uint8_t Unknown2e4[0x4];
    std::uint64_t Qword2E8;
    std::int32_t Registry2F0;
    std::int32_t Committed2F4;
    std::int32_t Pending2F8;
};
static_assert(offsetof(PendingLatch, Flag2E3) == 0x2e3);
static_assert(offsetof(PendingLatch, Qword2E8) == 0x2e8);
static_assert(offsetof(PendingLatch, Registry2F0) == 0x2f0);
static_assert(offsetof(PendingLatch, Committed2F4) == 0x2f4);
static_assert(offsetof(PendingLatch, Pending2F8) == 0x2f8);

// Child state reached through ChildEntry+0x298: a float at +0xdec, dwords at
// +0xdf4 and +0xdf8, and flag bytes at +0x63 and +0x64.
struct ChildState {
    std::uint8_t Unknown00[0x63];
    std::uint8_t Flag63;
    std::uint8_t Flag64;
    std::uint8_t Unknown65[0xdec - 0x65];
    float Float_dec;
    std::uint8_t Unknown_df0[0x4];
    std::int32_t Dword_df4;
    std::int32_t Dword_df8;
};
static_assert(offsetof(ChildState, Flag64) == 0x64);
static_assert(offsetof(ChildState, Float_dec) == 0xdec);
static_assert(offsetof(ChildState, Dword_df4) == 0xdf4);
static_assert(offsetof(ChildState, Dword_df8) == 0xdf8);

// Element of a child list: the state pointer at +0x298.
struct ChildEntry {
    std::uint8_t Unknown00[0x298];
    ChildState* State298;
};
static_assert(offsetof(ChildEntry, State298) == 0x298);

// Owner of two child lists: pointer array at +0x158 (count +0x160) and pointer
// array at +0x170 (count +0x178).
struct ChildGroup {
    std::uint8_t Unknown00[0x158];
    ChildEntry** First158;
    std::int32_t Count160;
    std::uint8_t Unknown164[0xc];
    ChildEntry** Second170;
    std::int32_t Count178;
};
static_assert(offsetof(ChildGroup, First158) == 0x158);
static_assert(offsetof(ChildGroup, Count160) == 0x160);
static_assert(offsetof(ChildGroup, Second170) == 0x170);
static_assert(offsetof(ChildGroup, Count178) == 0x178);

// MSVC std::string layout (SSO buffer, size, capacity).
struct GameText {
    union {
        char Buffer[16];
        char* Pointer;
        std::uint64_t Word0;
    };
    std::uint64_t Size;
    std::uint64_t Capacity;
    const char* Data() const { return Capacity >= 16 ? Pointer : Buffer; }
};
static_assert(sizeof(GameText) == 0x20);

// Tracking element of 0x18 bytes: id at +0 (compared with the unit's id).
struct TrackedElement {
    std::int32_t Id00;
    std::uint8_t Unknown04[0x14];
};
static_assert(sizeof(TrackedElement) == 0x18);

// Tracking list: a dynamic vector at +8 (vtable, data at +0x10, count at +0x18).
struct TrackingList {
    std::uint8_t Unknown00[0x8];
    DynamicVectorClass<TrackedElement> Entries08;
};
static_assert(offsetof(TrackingList, Entries08) == 0x8);

// Tracked unit: name string at +0xf8, id dword at +0x11c.
struct TrackedUnit {
    std::uint8_t Unknown00[0xf8];
    GameText Name_f8;
    std::uint8_t Unknown118[0x4];
    std::int32_t Id11c;
};
static_assert(offsetof(TrackedUnit, Name_f8) == 0xf8);
static_assert(offsetof(TrackedUnit, Id11c) == 0x11c);

// Named entry of 0x28 bytes: a string at +0, and an 8-byte value at +0x20.
struct EntryWithText {
    GameText Name00;
    std::uint64_t Value20;
};
static_assert(sizeof(EntryWithText) == 0x28);

// Owned C string at +8 (allocated with the game's operator new).
struct OwnedCString {
    std::uint8_t Unknown00[0x8];
    char* Text08;
};
static_assert(offsetof(OwnedCString, Text08) == 0x8);

// Named record of 0x30 bytes: a qword key at +0, the string at +8, a dword
// at +0x28 and a byte at +0x2c.
struct NamedRecord {
    std::uint64_t Key00;
    GameText Name08;
    std::int32_t Value28;
    std::uint8_t Flag2C;
};
static_assert(offsetof(NamedRecord, Name08) == 0x8);
static_assert(offsetof(NamedRecord, Value28) == 0x28);
static_assert(offsetof(NamedRecord, Flag2C) == 0x2c);
static_assert(sizeof(NamedRecord) == 0x30);

// Map-like owner: the list head at +8 and records whose byte at +0x2c is read.
struct RecordNode {
    std::uint8_t Unknown00[0x2c];
    std::uint8_t Flag2C;
};
static_assert(offsetof(RecordNode, Flag2C) == 0x2c);

struct RecordMap {
    std::uint8_t Unknown00[0x8];
    RecordNode* Head08;
};
static_assert(offsetof(RecordMap, Head08) == 0x8);

// The global DynamicVectorClass<void*> at 0x140a2bb48.
using GlobalPointerVector = DynamicVectorClass<void*>;
static_assert(sizeof(GlobalPointerVector) == 0x18);

}  // namespace

// 0x1404b7a50. Original name unknown. When exactly one of the two flags is set
// (both equal to 1 or both not equal, nothing happens), the committed value
// takes the pending value, the qword at +0x2e8 and both flags are cleared, the
// pending value becomes -1 and +0x2f0 receives the registry manager's dword at
// +0x10 (0 when there is no manager).
void Commit_Pending_Value(PendingLatch* self) {
    const bool first = self->Flag2E2 == 1;
    const bool second = self->Flag2E3 == 1;
    if (first == second) {
        return;
    }
    self->Committed2F4 = self->Pending2F8;
    self->Qword2E8 = 0;
    self->Flag2E2 = 0;
    self->Flag2E3 = 0;
    self->Pending2F8 = -1;
    std::int32_t registry_id = 0;
    RegistryManager* manager = *engine::modes::Manager_Field<RegistryManager*,0x38>();
    if (manager != nullptr) {
        registry_id = manager->Id10;
    }
    self->Registry2F0 = registry_id;
}

// 0x1404b7e90. Original name unknown. Returns the committed value (+0x2f4)
// while both flags are clear, otherwise the pending value (+0x2f8).
std::int32_t Get_Committed_Or_Pending_Value(const PendingLatch* self) {
    if (self->Flag2E2 == 0 && self->Flag2E3 == 0) {
        return self->Committed2F4;
    }
    return self->Pending2F8;
}

// 0x1404b80c0. Original name unknown. Walks the first child list and returns
// the first nonzero dword at child state +0xdf8. When out is non-null it
// receives the float at +0xdec converted to int; when nothing is found the
// result is 0 and out (if non-null) is set to 0. The float conversion is the
// cvttss2si truncation the original performs.
std::int32_t Find_First_Nonzero_Child_Dword_DF8(const ChildGroup* group, std::int32_t* out) {
    for (std::int32_t i = 0; i < group->Count160; ++i) {
        const ChildState* state = group->First158[i]->State298;
        if (state->Dword_df8 != 0) {
            if (out != nullptr) {
                *out = static_cast<std::int32_t>(state->Float_dec);
            }
            return state->Dword_df8;
        }
    }
    if (out != nullptr) {
        *out = 0;
    }
    return 0;
}

// 0x1404b8120. Original name unknown. Walks the first child list and returns
// the first nonzero dword at child state +0xdf4, or 0.
std::int32_t Find_First_Nonzero_Child_Dword_DF4(const ChildGroup* group) {
    for (std::int32_t i = 0; i < group->Count160; ++i) {
        const std::int32_t value = group->First158[i]->State298->Dword_df4;
        if (value != 0) {
            return value;
        }
    }
    return 0;
}

// Original name unknown. True when any non-null entry of either child list has
// the given flag byte in its child state equal to 1. The first list is
// checked before the second.
template <std::uint8_t ChildState::*Flag>
bool Any_Child_Flag_Set(const ChildGroup* group) {
    for (std::int32_t i = 0; i < group->Count160; ++i) {
        ChildEntry* entry = group->First158[i];
        if (entry != nullptr && entry->State298->*Flag == 1) {
            return true;
        }
    }
    for (std::int32_t i = 0; i < group->Count178; ++i) {
        ChildEntry* entry = group->Second170[i];
        if (entry != nullptr && entry->State298->*Flag == 1) {
            return true;
        }
    }
    return false;
}

// 0x1404b8410. Original name unknown: any child state with the byte at +0x63 set.
bool Any_Child_Flag63_Set(const ChildGroup* group) {
    return Any_Child_Flag_Set<&ChildState::Flag63>(group);
}

// 0x1404b8490. Original name unknown: any child state with the byte at +0x64 set.
bool Any_Child_Flag64_Set(const ChildGroup* group) {
    return Any_Child_Flag_Set<&ChildState::Flag64>(group);
}

// 0x1404bb3a0. Original name unknown. For a non-null unit, finds the tracking
// position through 0x1404b7ab0. When that index is valid and the element's id
// equals the unit's dword at +0x11c, the element is removed through 0x1404b7530
// and the message is printed (Debug_Printf is empty in retail). Returns true
// when removed.
bool Remove_Persistent_Tracking_Entry(TrackingList* self, TrackedUnit* unit, const float* position) {
    if (unit == nullptr) {
        return false;
    }
    const std::int32_t index = leaf::Last_Matching_Vector2_Record_CR(self, position);
    if (index < 0 || index >= self->Entries08.ActiveCount) {
        return false;
    }
    if (self->Entries08.Vector[index].Id00 != unit->Id11c) {
        return false;
    }
    leaf::Remove_At_Index_Shift(&self->Entries08, index);
    Debug_Printf("%s: Successfully removed from persistent tracking\n", unit->Name_f8.Data());
    return true;
}

// 0x1404c4130. Original name unknown. Copy-constructs the string at +0 from the
// source (0x14001e680), copies the qword at +0x20, appends the new object to
// the global pointer vector at 0x140a2bb48 (growing it by max(max/10, 10) when
// full, through leaf::Resize_Pointer_Vector_BV with activate 0 and preserve 1)
// and returns the destination.
EntryWithText* Register_Copied_Entry(EntryWithText* destination, const EntryWithText* source) {
    return static_cast<EntryWithText*>(foundation::Copy_Speech_Reference(destination,source));
}

// 0x1404c5510. Original name unknown. Replaces the owned C string at +8 with a
// copy of text. The old string is released with the game's operator delete
// (the original passes the text pointer through in rdx); a null text leaves the
// field null. The copy is allocated with the game's operator new (size strlen+1,
// text also passed through in rdx).
void Assign_Owned_C_String(OwnedCString* self, const char* text) {
    foundation::Assign_Owned_C_String(self, text);
}

// 0x1404c5a50. Original name unknown. Copy-assigns a named record. The
// destination string is reset in place (size 0, capacity 15, first qword 0,
// the old buffer is not freed, as in the original) before the key is copied.
// When the two string objects are distinct, the source text is assigned
// through 0x140022730. The dword at +0x28 and byte at +0x2c are copied last.
// When source and destination are the same object the reset clears the
// source text too (quirk preserved).
void Copy_Named_Record(void*, NamedRecord* destination, const NamedRecord* source) {
    GameText& name = destination->Name08;
    name.Capacity = 15;
    name.Word0 = 0;
    name.Size = 0;
    destination->Key00 = source->Key00;
    if (&destination->Name08 != &source->Name08) {
        leaf::Assign_String_TA(&destination->Name08, source->Name08.Data(), source->Name08.Size);
    }
    destination->Value28 = source->Value28;
    destination->Flag2C = source->Flag2C;
}

// 0x1404c5d50. Original name unknown. Looks up a record through 0x1404c5bd0
// (its two key arguments are passed through unchanged). Returns false when the
// lookup yields the list head; otherwise stores the record's byte at +0x2c into
// out (when non-null) and returns true.
bool Find_Record_Flag2C(RecordMap* self, std::uintptr_t key_a, std::uintptr_t key_b, std::uint8_t* out) {
    RecordNode* found = nullptr;
    leaf::Find_Named_Record_KZ(self, &found, reinterpret_cast<void*>(key_a), reinterpret_cast<const void*>(key_b));
    if (found == self->Head08) {
        return false;
    }
    if (out != nullptr) {
        *out = found->Flag2C;
    }
    return true;
}

}  // namespace leaf_eh

REIMPL_REPLACE(0x1404b7a50, leaf_eh::Commit_Pending_Value);
REIMPL_REPLACE(0x1404b7e90, leaf_eh::Get_Committed_Or_Pending_Value);
REIMPL_REPLACE(0x1404b80c0, leaf_eh::Find_First_Nonzero_Child_Dword_DF8);
REIMPL_REPLACE(0x1404b8120, leaf_eh::Find_First_Nonzero_Child_Dword_DF4);
REIMPL_REPLACE(0x1404b8410, leaf_eh::Any_Child_Flag63_Set);
REIMPL_REPLACE(0x1404b8490, leaf_eh::Any_Child_Flag64_Set);
REIMPL_REPLACE(0x1404bb3a0, leaf_eh::Remove_Persistent_Tracking_Entry);
REIMPL_REPLACE(0x1404c4130, leaf_eh::Register_Copied_Entry);
REIMPL_REPLACE(0x1404c5510, leaf_eh::Assign_Owned_C_String);
REIMPL_REPLACE(0x1404c5a50, leaf_eh::Copy_Named_Record);
REIMPL_REPLACE(0x1404c5d50, leaf_eh::Find_Record_Flag2C);
namespace leaf { std::int32_t Get_Committed_Or_Pending_Value_Entry(const void* self) { return leaf_eh::Get_Committed_Or_Pending_Value(static_cast<const leaf_eh::PendingLatch*>(self)); } }
namespace leaf { bool Find_Record_Flag2C_Entry(void* self, std::uintptr_t key_a, std::uintptr_t key_b, std::uint8_t* out) { return leaf_eh::Find_Record_Flag2C(static_cast<leaf_eh::RecordMap*>(self), key_a, key_b, out); } }  // 0x1404c5d50
