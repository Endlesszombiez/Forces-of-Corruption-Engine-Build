#include "game/leaf/leaf_gw/entry_vector.hpp"
#include "game/events/queue.hpp"
// Leaf group gw: three small routines on object fields. Original names are
// unknown for all of them; the names describe what each routine does.

#include "game/foundation/byte_memory.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_gg/leaf_api_gg.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"

namespace leaf {
namespace {

// ---- 0x1403f75a0 -----------------------------------------------------------
// Original name unknown. Removes entry `index` from a vector of 0x20-byte
// elements: the later elements move down one slot and the count drops by one.
// Returns false, and changes nothing, when index is negative or not below the
// count. Removing the last element only decrements the count.
// The capacity word keeps a flag in bit 31. When the flag is set the original
// moves the block with the game's memcpy (0x14076bd80); when it is clear it
// copies element by element. Both leave the same bytes, so the flag only
// selects which copy routine runs.
struct Entry32 {
    std::uint8_t Bytes_0[0x20];
};
static_assert(sizeof(Entry32) == 0x20);

struct Entry32_Vector {
    std::uint8_t Pad_0[8];
    Entry32* Data_8;
    std::int32_t Count_10;
    std::uint32_t Capacity_14;  // bit 31: flag; low 31 bits: capacity
};
static_assert(offsetof(Entry32_Vector, Data_8) == 0x8);
static_assert(offsetof(Entry32_Vector, Count_10) == 0x10);
static_assert(offsetof(Entry32_Vector, Capacity_14) == 0x14);

bool Erase_Entry_At_Index(Entry32_Vector* self, std::int32_t index) {
    const std::int32_t count = self->Count_10;
    if (index < 0 || index >= count) {
        return false;
    }
    const std::int32_t moved = count - index - 1;
    if (moved != 0) {
        const std::size_t bytes = static_cast<std::size_t>(moved) * sizeof(Entry32);
        if ((self->Capacity_14 & 0x80000000u) != 0) {
            foundation::Move_Bytes( &self->Data_8[index], &self->Data_8[index + 1], bytes);
        } else {
            std::memmove(&self->Data_8[index], &self->Data_8[index + 1], bytes);
        }
    }
    self->Count_10 = count - 1;
    return true;
}

// ---- 0x1403cf500 -----------------------------------------------------------
// Original name unknown. For the first entry returned by 0x14034c770(parent, 0)
// that has a valid flag byte (not 0xff), adds three link objects to the
// global list at 0x140b2ed18: two 0x68-byte objects (0x1405afb60 sets their
// reference ids) and one 0x50-byte object (0x1405b06b0 sets its id). Objects
// whose allocation returns null are still passed on, as the original does.
struct Gw_Id_Object {
    std::uint8_t Pad_0[0x50];
    std::int32_t Id_50;
};
static_assert(offsetof(Gw_Id_Object, Id_50) == 0x50);

struct Gw_Link_Source {
    std::uint8_t Pad_0[0x50];
    std::int32_t Id_50;
    std::uint8_t Pad_54[0x337 - 0x54];
    std::uint8_t Flag_337;  // 0xff means "not linkable"
};
static_assert(offsetof(Gw_Link_Source, Id_50) == 0x50);
static_assert(offsetof(Gw_Link_Source, Flag_337) == 0x337);

struct Gw_Link_Owner {
    std::uint8_t Pad_0[0x2150];
    Gw_Id_Object* Child_2150;
};
static_assert(offsetof(Gw_Link_Owner, Child_2150) == 0x2150);

// Allocates `size` bytes with the game's operator new and runs the recovered
// constructor on it. A null allocation is not constructed; the result is null.
void* Allocate_And_Construct(std::size_t size, std::uintptr_t constructor) {
    void* memory = reimpl::call<void*>(0x140769c58, size);
    if (memory == nullptr) {
        return nullptr;
    }
    return reimpl::call<void*>(constructor, memory);
}

void Register_Link_Object_Trio(Gw_Link_Owner* owner, leaf_c::ParentSlotNode* parent) {
    auto* source = reinterpret_cast<Gw_Link_Source*>(leaf_c::Root_Slot(parent, 0));
    if (source == nullptr || source->Flag_337 == 0xff) {
        return;
    }

    void* first = Allocate_And_Construct(0x68, 0x1405af020);
    const std::uint32_t owner_id = static_cast<std::uint32_t>(owner->Child_2150->Id_50);
    Set_Object_Reference_Ids(first, owner_id, owner_id,
                             static_cast<std::uint32_t>(source->Id_50), 4, 0, 0x3fffff, 0x3fffff);
    static_cast<bool>(leaf::Add_Outgoing_Event_SL(events::Outgoing_Field<std::uint8_t>(), first));

    void* second = Allocate_And_Construct(0x68, 0x1405af020);
    const std::uint32_t owner_id_again = static_cast<std::uint32_t>(owner->Child_2150->Id_50);
    Set_Object_Reference_Ids(second, owner_id_again, 0x3fffff,
                             static_cast<std::uint32_t>(source->Id_50), 0, 0, 0x3fffff, 0x3fffff);
    static_cast<bool>(leaf::Add_Outgoing_Event_SL(events::Outgoing_Field<std::uint8_t>(), second));

    // 0x1405b05a0 is recovered (leaf_gg Construct_SetMarkerID_Event).
    void* third = reimpl::call<void*>(0x140769c58, std::size_t{0x50});
    if (third != nullptr) {
        third = leaf::Construct_SetMarkerID_Event(third);
    }
    leaf::Set_Dword_Pair_RV(third, source->Id_50, 0xffffffffu);
    static_cast<bool>(leaf::Add_Outgoing_Event_SL(events::Outgoing_Field<std::uint8_t>(), third));
}

// ---- 0x140468630 -----------------------------------------------------------
// Original name unknown. Looks up a float in a per-slot std::map<int, float>
// (MSVC layout: left, parent, right, color, is-nil, then the pair<const int,
// float>). The slot is picked by owner->Slot_Index_43c from a table of 0xd0-byte
// records that starts at +0x20; each record's first qword is the map head,
// whose parent link is the root. The float is returned only when the
// threshold at +0x448 is above 0.5 and the object's id resolves to an entry
// that passes the check in 0x140282290 (or the object is null). Otherwise the
// result is 1.0f.
//
// Search quirks kept from the original: a first lower_bound on `key` (with
// key -1 treated as 0), accepted when the found key is at most `key`; then,
// when `key` is non-zero, a second lower_bound on 0 accepted only when that
// key is exactly 0 (the test is key < 1).
struct Float_Map_Node {
    Float_Map_Node* Left_0;
    Float_Map_Node* Parent_8;  // on the head, this is the root
    Float_Map_Node* Right_10;
    std::uint8_t Color_18;
    std::uint8_t Is_Nil_19;
    std::int32_t Key_1c;
    float Value_20;
};
static_assert(offsetof(Float_Map_Node, Right_10) == 0x10);
static_assert(offsetof(Float_Map_Node, Is_Nil_19) == 0x19);
static_assert(offsetof(Float_Map_Node, Key_1c) == 0x1c);
static_assert(offsetof(Float_Map_Node, Value_20) == 0x20);
static_assert(sizeof(Float_Map_Node) == 0x28);  // padded to pointer alignment

struct Float_Map_Slot {
    Float_Map_Node* Head_0;
    std::uint8_t Pad_8[0xc8];
};
static_assert(sizeof(Float_Map_Slot) == 0xd0);

struct Float_Map_Owner {
    std::uint8_t Pad_0[0x20];
    std::uint8_t Slots_20[0x43c - 0x20];  // Float_Map_Slot records; length not known here
    std::int32_t Slot_Index_43c;
    std::uint8_t Pad_440[8];
    float Threshold_448;
};
static_assert(offsetof(Float_Map_Owner, Slot_Index_43c) == 0x43c);
static_assert(offsetof(Float_Map_Owner, Threshold_448) == 0x448);

struct Float_Map_Object {
    std::uint8_t Pad_0[0x58];
    std::int32_t Id_58;
};
static_assert(offsetof(Float_Map_Object, Id_58) == 0x58);

float Tree_Float_Lookup_Or_Default(Float_Map_Owner* owner, std::int32_t key, Float_Map_Object* object) {
    constexpr float kDefault = 1.0f;  // .rdata 0x1407ffaf8
    constexpr float kHalf = 0.5f;     // .rdata 0x1408007c0

    if (object != nullptr) {
        void* linked = collision::Find_Owner_By_Index(collision::Owner_Manager(), object->Id_58);
        if (linked != nullptr && !static_cast<bool>(leaf::Evaluate_Bool_Modifiers_NT(linked))) {
            return kDefault;
        }
    }
    // Written as "0.5 >= threshold" so that a NaN threshold keeps searching,
    // as the original's comiss/jae does.
    if (kHalf >= owner->Threshold_448) {
        return kDefault;
    }

    const std::int32_t target = (key == -1) ? 0 : key;
    auto* slot = reinterpret_cast<Float_Map_Slot*>(owner->Slots_20) + owner->Slot_Index_43c;
    Float_Map_Node* head = slot->Head_0;

    // First search: lower_bound on target.
    Float_Map_Node* best = head;
    Float_Map_Node* cur = head->Parent_8;
    while (cur->Is_Nil_19 == 0) {
        if (cur->Key_1c < target) {
            cur = cur->Right_10;
        } else {
            best = cur;
            cur = cur->Left_0;
        }
    }
    if (best->Is_Nil_19 == 0 && target >= best->Key_1c && best != head) {
        return best->Value_20;
    }

    // Second search, only for a non-zero target: lower_bound on 0.
    if (target != 0) {
        best = head;
        cur = head->Parent_8;
        while (cur->Is_Nil_19 == 0) {
            if (cur->Key_1c < 0) {
                cur = cur->Right_10;
            } else {
                best = cur;
                cur = cur->Left_0;
            }
        }
        if (best->Is_Nil_19 == 0 && best->Key_1c < 1 && best != head) {
            return best->Value_20;
        }
    }
    return kDefault;
}

}  // namespace
bool Erase_Entry_At_Index_GW(void* descriptor,std::int32_t index) {
    return Erase_Entry_At_Index(static_cast<Entry32_Vector*>(descriptor),index);
}
}  // namespace leaf

REIMPL_REPLACE(0x1403f75a0, leaf::Erase_Entry_At_Index);
REIMPL_REPLACE(0x1403cf500, leaf::Register_Link_Object_Trio);
REIMPL_REPLACE(0x140468630, leaf::Tree_Float_Lookup_Or_Default);
