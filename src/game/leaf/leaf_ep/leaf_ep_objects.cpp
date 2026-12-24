#include "game/render/surface_fx_database.hpp"
#include "game/modes/manager.hpp"
// Leaf group ep: small object routines. Original names are unknown for all of
// them; the names describe what each routine does.

#include "game/leaf/leaf_api.hpp"
#include "game/story/event_runtime.hpp"
#include "core/hook.hpp"

#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_kz/leaf_api_kz.hpp"
#include "game/leaf/leaf_lh/leaf_api_lh.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_oi/leaf_api_oi.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_zy/leaf_api_zy.hpp"

namespace leaf_ep {
namespace {

// Constructors of the story-event command units (RTTI StoryEventCommandUnitClass
// at vtable 0x14086da50 and StoryEventHeroMoveClass at 0x14086d7b0). The base
// constructor 0x1404501d0 runs first, then the derived vtable is installed and
// the fields from +0x360 are zeroed. Both return the object.
struct StoryEventCommandUnit {
    std::uint8_t Base00[0x360];
    void* Pointer360;
    void* Pointer368;
    void* Pointer370;
    void* Pointer378;
    void* Pointer380;
    void* Pointer388;
    std::uint32_t Value390;  // zeroed only by the StoryEventCommandUnitClass constructor
};
static_assert(offsetof(StoryEventCommandUnit, Pointer360) == 0x360);
static_assert(offsetof(StoryEventCommandUnit, Pointer388) == 0x388);
static_assert(offsetof(StoryEventCommandUnit, Value390) == 0x390);

void* Init_Story_Event_Command_Unit(void* self_void) {
    return engine::story::Construct_Paired_Name_Event(self_void,false);
}

void* Init_Story_Event_Hero_Move(void* self_void) {
    return engine::story::Construct_Hero_Move_Event(self_void);
}

// Owner of an element array. The array begins at +0x80 (the offsets used by
// the four getters are inside the first element), elements are 0xd0 bytes,
// the index is an int at +0x43c and a float at +0x448 selects which element.
struct IndexedElementOwner {
    std::uint8_t Unknown00[0x43c];
    std::int32_t Index43c;
    std::uint8_t Unknown440[0x8];
    float Fraction448;
};
static_assert(offsetof(IndexedElementOwner, Index43c) == 0x43c);
static_assert(offsetof(IndexedElementOwner, Fraction448) == 0x448);

// Address of the field at offset within the selected element. The float 0.5
// (.rdata 0x1408007c0) is compared with comiss: when the value is above it, or
// unordered (NaN), the indexed element is used; otherwise the first one.
void* Selected_Element_Field(void* self_void, std::uintptr_t offset) {
    auto* self = static_cast<IndexedElementOwner*>(self_void);
    auto* bytes = static_cast<std::uint8_t*>(self_void);
    if (self->Fraction448 <= 0.5f) {
        return bytes + offset;
    }
    std::intptr_t element = static_cast<std::intptr_t>(self->Index43c) * 0xd0;
    return bytes + offset + element;
}

// The four getters differ only in the field offset (0x80, 0xa0, 0x60, 0xc0)
// within the 0xd0-byte element.
void* Selected_Element_Field_80(void* self) { return Selected_Element_Field(self, 0x80); }
void* Selected_Element_Field_A0(void* self) { return Selected_Element_Field(self, 0xa0); }
void* Selected_Element_Field_60(void* self) { return Selected_Element_Field(self, 0x60); }
void* Selected_Element_Field_C0(void* self) { return Selected_Element_Field(self, 0xc0); }

// Array of element pointers at +0x30 (no bounds check, as in the original).
struct ElementArrayOwner {
    std::uint8_t Unknown00[0x30];
    void** Elements30;
};
static_assert(offsetof(ElementArrayOwner, Elements30) == 0x30);

// Calls the method of the element at index with the two remaining arguments
// (0x1405ede70 takes the element, the qword and the dword). A null element
// returns zero in al; the upper bytes keep the array pointer, as in the original.
std::uint64_t Call_Element_Method(void* self_void, std::int32_t index, std::uint64_t arg_r8,
                                  std::uint32_t arg_r9) {return engine::graphics::Emit_Surface_FX(*static_cast<engine::graphics::Surface_FX_Manager*>(self_void),index,reinterpret_cast<const void*>(arg_r8),static_cast<std::uint32_t>(arg_r9));}

// Map at +0x28 (its head pointer is the first qword there) and the root pointer
// at +0x30: the lookup is answered only when the root pointer is set.
struct KeyedOwner {
    std::uint8_t Unknown00[0x28];
    void* Head28;
    void* Root30;
};
static_assert(offsetof(KeyedOwner, Head28) == 0x28);
static_assert(offsetof(KeyedOwner, Root30) == 0x30);

// Returns the qword stored for key (0x1402dc560 returns the address of that
// value), or zero when the owner has no root.
std::uint64_t Find_Value_Or_Zero(void* self_void, std::uint32_t key) {
    auto* self = static_cast<KeyedOwner*>(self_void);
    if (self->Root30 == nullptr) {
        return 0;
    }
    std::uint32_t key_copy = key;
    auto* value = static_cast<std::uint64_t*>(leaf::Tree_Qword_Value_TB(static_cast<void*>(&self->Head28),
                                               reinterpret_cast<const std::uint32_t*>(&key_copy)));
    return *value;
}

// Object that holds two pointer fields at +0x70/+0x78, a flag at +0xa0 and a
// pointer at +0xa8. The other object (argument 2) gets its +0x58 pointer set to
// that pointer when it is still null; the lock/notify 0x1405f6620 runs when
// the global at 0x140b15418 is set.
struct PointerPairHolder {
    std::uint8_t Unknown00[0x70];
    void* Pointer70;
    void* Pointer78;
    std::uint8_t Unknown80[0x20];
    std::uint8_t Flag_A0;
    std::uint8_t UnknownA1[0x7];
    void* PointerA8;
};
static_assert(offsetof(PointerPairHolder, Pointer70) == 0x70);
static_assert(offsetof(PointerPairHolder, Flag_A0) == 0xa0);
static_assert(offsetof(PointerPairHolder, PointerA8) == 0xa8);

struct PointerPairTarget {
    std::uint8_t Unknown00[0x58];
    void* Pointer58;
};
static_assert(offsetof(PointerPairTarget, Pointer58) == 0x58);

void Store_Pointer_Pair_And_Notify(void* self_void, void* other_void) {
    auto* self = static_cast<PointerPairHolder*>(self_void);
    auto* other = static_cast<PointerPairTarget*>(other_void);
    self->Flag_A0 = 0;
    self->Pointer70 = other_void;
    self->Pointer78 = other_void;
    if (other->Pointer58 == nullptr) {
        other->Pointer58 = self->PointerA8;
    }
    if (*engine::modes::Manager_Field<std::uint64_t,0x38>() != 0) {
        leaf::AIDiagnosticsClass_Refresh_Children_OI(self->PointerA8);
    }
    self->Flag_A0 = 1;
    self->Pointer78 = nullptr;
    self->Pointer70 = nullptr;
}

// ---- 0x1404706b0 (added in review) ----------------------------------------
// Original name unknown. Allocates a 0x30-byte record (game allocator) and
// initializes it from element `index` of the qword array at +0x30
// (0x1405ee0e0, a tail jump returning the record). Returns null when the
// allocation fails.
struct ValueArray30 {
    std::uint8_t Unknown00[0x30];
    std::uintptr_t* Values_30;
};
static_assert(offsetof(ValueArray30, Values_30) == 0x30);

void* Create_Record_From_Element(void* self, std::int32_t index) {return engine::graphics::Create_Surface_FX_Runtime(*static_cast<engine::graphics::Surface_FX_Manager*>(self),index);}

}  // namespace

}  // namespace leaf_ep

REIMPL_REPLACE(0x1404504e0, leaf_ep::Init_Story_Event_Command_Unit);
REIMPL_REPLACE(0x140450540, leaf_ep::Init_Story_Event_Hero_Move);
REIMPL_REPLACE(0x140468890, leaf_ep::Selected_Element_Field_80);
REIMPL_REPLACE(0x1404688d0, leaf_ep::Selected_Element_Field_A0);
REIMPL_REPLACE(0x140468910, leaf_ep::Selected_Element_Field_60);
REIMPL_REPLACE(0x140468940, leaf_ep::Selected_Element_Field_C0);
REIMPL_REPLACE(0x140470720, leaf_ep::Call_Element_Method);
REIMPL_REPLACE(0x140471440, leaf_ep::Find_Value_Or_Zero);
REIMPL_REPLACE(0x140476760, leaf_ep::Store_Pointer_Pair_And_Notify);
REIMPL_REPLACE(0x1404706b0, leaf_ep::Create_Record_From_Element);
