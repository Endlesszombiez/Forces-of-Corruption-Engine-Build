// Leaf group fe: pointer-array searches, a flag clearer, a distance compare and
// two forwarders. Original names are unknown for all of them; the names describe
// what each routine does.

#include "core/hook.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"

#include <cstddef>
#include <cstdint>

namespace leaf_fe {
namespace {

// Owner reached through Indexed_Item_FE::Owner_68; only the byte at +0x20a8 is read.
struct Item_Owner_FE {
    std::uint8_t Unknown00[0x20a8];
    std::uint8_t Flag_20a8;
};
static_assert(offsetof(Item_Owner_FE, Flag_20a8) == 0x20a8);

// Element of a pointer array (count at +0x28, data at +0x20 of the holder).
struct Indexed_Item_FE {
    std::uint8_t Unknown00[0x4c];
    std::int32_t Index_4c;
    std::uint8_t Unknown50[0x54 - 0x50];
    std::int32_t Kind_54;
    std::uint8_t Unknown58[0x68 - 0x58];
    Item_Owner_FE* Owner_68;
    std::uint8_t Unknown70[0x180 - 0x70];
    std::uint8_t Flag_180;
};
static_assert(offsetof(Indexed_Item_FE, Index_4c) == 0x4c);
static_assert(offsetof(Indexed_Item_FE, Kind_54) == 0x54);
static_assert(offsetof(Indexed_Item_FE, Owner_68) == 0x68);
static_assert(offsetof(Indexed_Item_FE, Flag_180) == 0x180);

struct Indexed_Array_FE {
    std::uint8_t Unknown00[0x20];
    Indexed_Item_FE** Data_20;
    std::int32_t Count_28;
};
static_assert(offsetof(Indexed_Array_FE, Data_20) == 0x20);
static_assert(offsetof(Indexed_Array_FE, Count_28) == 0x28);

// Element whose 32-bit id sits at +0x394.
struct Id_Item_FE {
    std::uint8_t Unknown00[0x394];
    std::int32_t Id_394;
};
static_assert(offsetof(Id_Item_FE, Id_394) == 0x394);

// Plain std::vector-style begin/end pair of element pointers.
struct Pointer_Range_FE {
    void** Begin_00;
    void** End_08;
};
static_assert(sizeof(Pointer_Range_FE) == 0x10);

// ---- 0x140294310 -----------------------------------------------------------
// Original name unknown. For every element of the array, the element's owner
// (+0x68) has its byte at +0x20a8 set, and the owner is neither of the two
// pointer arguments, the element's flag at +0x180 is cleared. Null elements and
// null owners are skipped.
void Clear_Flag_180_Of_Other_Owners(Indexed_Array_FE* self, void* keep_a, void* keep_b) {
    for (std::int32_t i = 0; i < self->Count_28; ++i) {
        Indexed_Item_FE* item = self->Data_20[i];
        if (item == nullptr) {
            continue;
        }
        Item_Owner_FE* owner = item->Owner_68;
        if (owner == nullptr || owner->Flag_20a8 == 0) {
            continue;
        }
        if (static_cast<void*>(owner) == keep_a || static_cast<void*>(owner) == keep_b) {
            continue;
        }
        item->Flag_180 = 0;
    }
}

// ---- 0x140294c10 -----------------------------------------------------------
// Original name unknown. Returns the first element of the begin/end range whose
// id at +0x394 equals the argument; null when the argument is -1, when nothing
// matches, or when the range is empty. The element count is taken from the byte
// distance divided by 8 and truncated to 32 bits, as the original does.
void* Find_Pointer_By_Id_394(Pointer_Range_FE* self, std::int32_t id) {
    if (id == -1) {
        return nullptr;
    }
    const std::int64_t bytes = reinterpret_cast<std::intptr_t>(self->End_08) - reinterpret_cast<std::intptr_t>(self->Begin_00);
    const auto count = static_cast<std::int32_t>(bytes >> 3);
    for (std::int32_t i = 0; i < count; ++i) {
        auto* item = static_cast<Id_Item_FE*>(self->Begin_00[i]);
        if (item->Id_394 == id) {
            return self->Begin_00[i];
        }
    }
    return nullptr;
}

// ---- 0x140294c60 -----------------------------------------------------------
// Original name unknown. For an index inside the array whose element is not
// null: counts the elements, before the first one whose +0x4c equals the index,
// that have the same owner (+0x68) as the indexed element. Returns that count,
// or 0xffffffff when the index is out of range, the element is null, or no
// element carries the index.
std::uint32_t Owner_Ordinal_Of_Index(Indexed_Array_FE* self, std::int32_t index) {
    const std::int32_t count = self->Count_28;
    if (index < 0 || index >= count) {
        return 0xffffffffu;
    }
    Indexed_Item_FE* target = self->Data_20[index];
    if (target == nullptr) {
        return 0xffffffffu;
    }
    std::uint32_t ordinal = 0;
    for (std::int32_t j = 0; j < count; ++j) {
        Indexed_Item_FE* item = self->Data_20[j];
        if (item != nullptr) {
            if (item->Index_4c == index) {
                return ordinal;
            }
            if (item->Owner_68 == target->Owner_68) {
                ++ordinal;
            }
        }
    }
    return 0xffffffffu;
}

// ---- 0x140294cc0 -----------------------------------------------------------
// Original name unknown. Target is the element at the index when the index is
// in range, otherwise null (the original then reads the null target's +0x54
// and faults; kept as is). Counts the non-null elements before the target
// whose +0x54 matches the target's. Returns that count, or 0xffffffff when the
// index is -1 or no element equals the target.
std::uint32_t Same_Kind_Ordinal_Of_Element(Indexed_Array_FE* self, std::int32_t index) {
    if (index == -1) {
        return 0xffffffffu;
    }
    const std::int32_t count = self->Count_28;
    Indexed_Item_FE* target = nullptr;
    if (index >= 0 && index < count) {
        target = self->Data_20[index];
    }
    std::uint32_t ordinal = 0;
    for (std::int32_t j = 0; j < count; ++j) {
        Indexed_Item_FE* item = self->Data_20[j];
        if (item != nullptr) {
            if (item == target) {
                return ordinal;
            }
            if (item->Kind_54 == target->Kind_54) {
                ++ordinal;
            }
        }
    }
    return 0xffffffffu;
}

// ---- 0x140298280 -----------------------------------------------------------
// Original name unknown. Compares squared distances from an origin point (three
// floats behind *origin_ref) to two positioned objects. A null second object
// gives true, a null third gives false. Otherwise returns true when the third
// object is strictly farther from the origin than the second. Each sum is
// evaluated as (dx*dx + dy*dy) + dz*dz, as in the original.
struct Vector3_FE {
    float X_00;
    float Y_04;
    float Z_08;
};
static_assert(sizeof(Vector3_FE) == 0x0c);

struct Positioned_Object_FE {
    std::uint8_t Unknown00[0x78];
    float X_78;
    float Y_7c;
    float Z_80;
};
static_assert(offsetof(Positioned_Object_FE, X_78) == 0x78);
static_assert(offsetof(Positioned_Object_FE, Z_80) == 0x80);

bool Is_Third_Farther_From_Origin(Vector3_FE* const* origin_ref, Positioned_Object_FE* const* second_ref,
                                  Positioned_Object_FE* const* third_ref) {
    Positioned_Object_FE* third = *third_ref;
    Positioned_Object_FE* second = *second_ref;
    if (second == nullptr) {
        return true;
    }
    if (third == nullptr) {
        return false;
    }
    const Vector3_FE* origin = *origin_ref;
    const float second_dx = second->X_78 - origin->X_00;
    const float second_dy = second->Y_7c - origin->Y_04;
    const float second_dz = second->Z_80 - origin->Z_08;
    const float third_dx = third->X_78 - origin->X_00;
    const float third_dy = third->Y_7c - origin->Y_04;
    const float third_dz = third->Z_80 - origin->Z_08;
    const float second_sq = second_dx * second_dx + second_dy * second_dy + second_dz * second_dz;
    const float third_sq = third_dx * third_dx + third_dy * third_dy + third_dz * third_dz;
    // seta: false when either value is NaN, as the original's comiss/seta does.
    return third_sq > second_sq;
}

// ---- 0x14029bc30 -----------------------------------------------------------
// Original name unknown. When the object is non-null and its byte at +0x37c is
// not 0xff, the object's +0x18 membership node is attached to the holder's
// +0x408 list through 0x14020a9b0 (leaf::Attach_Intrusive_Membership_BP with
// unique = 1), and that result is returned. The original tail-jumps there; for
// the other paths it leaves rax as the entry value, which is reported here as
// false (no caller can depend on it).
struct Attach_Holder_FE {
    std::uint8_t Unknown00[0x408];
    std::uint8_t Membership_408;
};
static_assert(offsetof(Attach_Holder_FE, Membership_408) == 0x408);

struct Attachable_Object_FE {
    std::uint8_t Unknown00[0x18];
    std::uint8_t Membership_18;
    std::uint8_t Unknown19[0x37c - 0x19];
    std::uint8_t Byte_37c;
};
static_assert(offsetof(Attachable_Object_FE, Membership_18) == 0x18);
static_assert(offsetof(Attachable_Object_FE, Byte_37c) == 0x37c);

bool Attach_If_Id_Valid(Attach_Holder_FE* self, Attachable_Object_FE* object) {
    if (object == nullptr || object->Byte_37c == 0xff) {
        return false;
    }
    return leaf::Attach_Intrusive_Membership_BP(&self->Membership_408, &object->Membership_18, 1);
}

// ---- 0x1402a87a0 -----------------------------------------------------------
// Original name unknown. Calls the collector 0x1402a87d0 (leaf::Collect_Objects_
// Of_Type_BQ) with the object, the argument passed through in rdx, and the
// address of the +0x5a8 sub-object as its list. Returns the address of the
// +0x3f0 sub-object.
struct Collect_Host_FE {
    std::uint8_t Unknown000[0x3f0];
    std::uint8_t Sub_3f0;
    std::uint8_t Unknown3f1[0x5a8 - 0x3f1];
    std::uint8_t Sub_5a8;
};
static_assert(offsetof(Collect_Host_FE, Sub_3f0) == 0x3f0);
static_assert(offsetof(Collect_Host_FE, Sub_5a8) == 0x5a8);

void* Return_Sub_3f0_After_Collect(Collect_Host_FE* self, void* type) {
    leaf::Collect_Objects_Of_Type_BQ(self, type, &self->Sub_5a8);
    return &self->Sub_3f0;
}

// ---- 0x1402ad0a0 -----------------------------------------------------------
// Original name unknown. Searches the pointer array at +0x2c8 (count at +0x2d0)
// for the needle and returns its index as a 32-bit value; 0xffffffff when the
// array pointer is null or the needle is absent.
struct Pointer_List_Owner_FE {
    std::uint8_t Unknown00[0x2c8];
    void** Pointers_2c8;
    std::int32_t Count_2d0;
};
static_assert(offsetof(Pointer_List_Owner_FE, Pointers_2c8) == 0x2c8);
static_assert(offsetof(Pointer_List_Owner_FE, Count_2d0) == 0x2d0);

std::uint32_t Find_Pointer_Index_In_2C8(Pointer_List_Owner_FE* self, void* needle) {
    if (self->Pointers_2c8 == nullptr) {
        return 0xffffffffu;
    }
    for (std::int32_t i = 0; i < self->Count_2d0; ++i) {
        if (self->Pointers_2c8[i] == needle) {
            return static_cast<std::uint32_t>(i);
        }
    }
    return 0xffffffffu;
}

// ---- 0x14028c7c0 -----------------------------------------------------------
// Original name unknown. If the one-byte request flag at +0x1e0 is set, clears
// it and tail-jumps to the pause-count decrement 0x14028c720
// (leaf::Decrement_Pause_Count_BT with reset = 1). Its int result is returned
// on that path; the not-set path leaves rax as the entry value, reported here as 0.
struct Pause_Request_Owner_FE {
    std::uint8_t Unknown00[0x1e0];
    std::uint8_t Request_1e0;
};
static_assert(offsetof(Pause_Request_Owner_FE, Request_1e0) == 0x1e0);

std::int32_t Take_Pause_Request_1E0(Pause_Request_Owner_FE* self) {
    if (self->Request_1e0 == 0) {
        return 0;
    }
    self->Request_1e0 = 0;
    return leaf::Decrement_Pause_Count_BT(self, 1);
}

}  // namespace
std::uint32_t Find_Pointer_Index_In_2C8_Entry(void* self,void* needle) {
    return Find_Pointer_Index_In_2C8(static_cast<Pointer_List_Owner_FE*>(self),needle);
}
}  // namespace leaf_fe

REIMPL_REPLACE(0x14028c7c0, leaf_fe::Take_Pause_Request_1E0);
REIMPL_REPLACE(0x140294310, leaf_fe::Clear_Flag_180_Of_Other_Owners);
REIMPL_REPLACE(0x140294c10, leaf_fe::Find_Pointer_By_Id_394);
REIMPL_REPLACE(0x140294c60, leaf_fe::Owner_Ordinal_Of_Index);
REIMPL_REPLACE(0x140294cc0, leaf_fe::Same_Kind_Ordinal_Of_Element);
REIMPL_REPLACE(0x140298280, leaf_fe::Is_Third_Farther_From_Origin);
REIMPL_REPLACE(0x14029bc30, leaf_fe::Attach_If_Id_Valid);
REIMPL_REPLACE(0x1402a87a0, leaf_fe::Return_Sub_3f0_After_Collect);
REIMPL_REPLACE(0x1402ad0a0, leaf_fe::Find_Pointer_Index_In_2C8);
namespace leaf { bool Is_Third_Farther_From_Origin_Entry(void* origin_ref, void* second_ref, void* third_ref) { return leaf_fe::Is_Third_Farther_From_Origin(reinterpret_cast<leaf_fe::Vector3_FE* const*>(origin_ref), reinterpret_cast<leaf_fe::Positioned_Object_FE* const*>(second_ref), reinterpret_cast<leaf_fe::Positioned_Object_FE* const*>(third_ref)); } }  // 0x140298280

namespace leaf {bool Attach_If_Id_Valid_Owned(void* holder,void* object){return leaf_fe::Attach_If_Id_Valid(static_cast<leaf_fe::Attach_Holder_FE*>(holder),static_cast<leaf_fe::Attachable_Object_FE*>(object));}}
