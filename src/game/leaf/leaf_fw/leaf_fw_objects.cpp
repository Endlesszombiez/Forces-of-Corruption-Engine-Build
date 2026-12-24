#include "game/crc32.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/events/scheduled_queue.hpp"
// Leaf group fw: small routines on object fields, pointer sets, a child-object
// forwarder and a list walker. Original names are unknown for all of them; the
// names describe what each routine does.

#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_fw/leaf_api_fw.hpp"

#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_kk/leaf_api_kk.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/leaf/leaf_aaa/leaf_api_aaa.hpp"

namespace leaf {
namespace {

// ---- 0x14027cf90 -----------------------------------------------------------
// Original name unknown. When the global check 0x14028af60(0x140b153e0) passes
// and the flag at 0x140b155c4 is clear, the value is snapped to the step at +0xc.
// Values inside [+0x2c, +0x30) or at or above +0x30 are only rounded when the
// limit at +0x30 is zero or not above the value; otherwise the limit is returned.
// Returns the value unchanged when the check fails.
struct Grid_Object {
    std::uint32_t Dword_0;
    std::uint8_t Pad_4[4];
    std::int32_t Int_8;
    std::int32_t Int_c;
    std::int32_t Int_10;
    std::uint8_t Pad_14[4];
    std::int32_t Int_18;
    std::int32_t Int_1c;
    std::int32_t Int_20;
    float Float_24;
    std::uint8_t Pad_28[4];
    std::int32_t Int_2c;
    std::int32_t Int_30;
    std::uint8_t Pad_34[0xb090 - 0x34];
    std::int32_t Int_b090;
    std::int32_t Int_b094;
    std::int32_t Int_b098;
    std::uint8_t Pad_b09c[0xb0b4 - 0xb09c];
    std::uint8_t Byte_b0b4;
};
static_assert(offsetof(Grid_Object, Dword_0) == 0x0);
static_assert(offsetof(Grid_Object, Int_8) == 0x8);
static_assert(offsetof(Grid_Object, Int_c) == 0xc);
static_assert(offsetof(Grid_Object, Int_10) == 0x10);
static_assert(offsetof(Grid_Object, Int_18) == 0x18);
static_assert(offsetof(Grid_Object, Int_1c) == 0x1c);
static_assert(offsetof(Grid_Object, Int_20) == 0x20);
static_assert(offsetof(Grid_Object, Float_24) == 0x24);
static_assert(offsetof(Grid_Object, Int_2c) == 0x2c);
static_assert(offsetof(Grid_Object, Int_30) == 0x30);
static_assert(offsetof(Grid_Object, Int_b090) == 0xb090);
static_assert(offsetof(Grid_Object, Int_b098) == 0xb098);
static_assert(offsetof(Grid_Object, Byte_b0b4) == 0xb0b4);

// ---- 0x14027d020 / 0x14027d730 ---------------------------------------------
// Original names unknown. Both reset the object through 0x14027d570, then pick
// the grid dimensions from the global mode at 0x140b153f8: modes 1 and 4 set
// (1, 2, 2); mode 2 sets (2 or 5, 2, twice that) by the byte at +0xb0b4; modes 0
// and 3 keep the reset values. The common block (0x1e steps, 2 counts) runs for
// modes 0 to 4; modes 5 and up skip it. Every path then sets the float at +0x24
// to 1.0 / (float)+0x20. 0x14027d730 also stores its second argument at +0.
void Set_Grid_Dims_Body(Grid_Object* self, bool store_first, std::uint32_t first_value) {
    const std::uint32_t mode = *engine::modes::Manager_Field<std::uint32_t,0x18>();
    bool common = true;
    if (mode != 0) {
        if (mode == 1 || mode == 4) {
            self->Int_c = 1;
            self->Int_10 = 2;
            self->Int_8 = 2;
        } else if (mode == 2) {
            std::int32_t width = 2;
            if (self->Byte_b0b4 == 0) {
                width = 5;
            }
            self->Int_c = width;
            self->Int_10 = 2;
            self->Int_8 = width * 2;
        } else if (mode != 3) {
            common = false;
        }
    }
    if (common) {
        self->Int_18 = 0x1e;
        self->Int_1c = 0x1e;
        self->Int_20 = 0x1e;
        self->Int_b090 = 2;
        self->Int_b094 = 2;
        self->Int_b098 = 2;
    }
    if (store_first) {
        self->Dword_0 = first_value;
    }
    // 1.0f is the constant at 0x1407ffaf8 (.rdata).
    self->Float_24 = 1.0f / static_cast<float>(self->Int_20);
}

// ---- 0x14027f710 / 0x14027f900: pointer-set append --------------------------
// Original names unknown. A DynamicVectorClass-style pointer array: data at +8,
// count at +0x10, 31-bit capacity at +0x14 (sharing a word with the allocation
// flag). Appends the pointer unless it is already present. Growth goes through
// 0x140047aa0 (capacity, copy flag 1) with capacity + max(capacity / 10, 10).
struct Pointer_Vector {
    std::uint8_t Pad_0[8];
    void** Data_8;
    std::int32_t Count_10;
    std::uint32_t Capacity_14;
};
static_assert(offsetof(Pointer_Vector, Data_8) == 0x8);
static_assert(offsetof(Pointer_Vector, Count_10) == 0x10);
static_assert(offsetof(Pointer_Vector, Capacity_14) == 0x14);

std::int32_t Capacity_Of(const Pointer_Vector* vec) {
    // (raw * 2) >> 1: the capacity is the low 31 bits, sign-extended.
    return static_cast<std::int32_t>(vec->Capacity_14 << 1) >> 1;
}

void Append_Unique_Pointer(Pointer_Vector* vec, void* value, bool check_data_null) {
    if (!check_data_null || vec->Data_8 != nullptr) {
        const std::int32_t count = vec->Count_10;
        for (std::int32_t i = 0; i < count; ++i) {
            if (vec->Data_8[i] == value) {
                return;
            }
        }
    }
    const std::int32_t capacity = Capacity_Of(vec);
    if (capacity <= vec->Count_10) {
        std::int32_t extra = capacity / 10;
        if (extra < 10) {
            extra = 10;
        }
        // 0x140047aa0 is leaf::Resize_Pointer_Vector_BV (activate 0, preserve 1).
        leaf::Resize_Pointer_Vector_BV(vec, static_cast<std::uint32_t>(extra + capacity), 0, 1);
    }
    // The grow call can change the count (0x140047aa0 resets it when there is
    // no existing data), so the index is read again after it.
    const std::int32_t index = vec->Count_10;
    vec->Data_8[index] = value;
    vec->Count_10 = index + 1;
}

struct Owner_Pointer_Set_1d8 {
    std::uint8_t Pad_0[0x1d8];
    Pointer_Vector Vec_1d8;
};
static_assert(offsetof(Owner_Pointer_Set_1d8, Vec_1d8) == 0x1d8);

struct Owner_Pointer_Set_290 {
    std::uint8_t Pad_0[0x290];
    Pointer_Vector Vec_290;
};
static_assert(offsetof(Owner_Pointer_Set_290, Vec_290) == 0x290);

// ---- 0x140291ee0 -----------------------------------------------------------
// Original name unknown. For each non-null child in the vector at +0 / +8
// (begin / end) whose sub-object at +0x360 is non-null and whose byte at +0x62
// is clear, calls 0x1404b0dc0(sub-object, value). The count and begin pointer
// are read again on every step, as the original does.
struct Child_Item {
    std::uint8_t Pad_0[0x62];
    std::uint8_t Byte_62;
    std::uint8_t Pad_63[0x360 - 0x63];
    void* Sub_360;
};
static_assert(offsetof(Child_Item, Byte_62) == 0x62);
static_assert(offsetof(Child_Item, Sub_360) == 0x360);

struct Child_Vector {
    Child_Item** Begin_0;
    Child_Item** End_8;
};
static_assert(offsetof(Child_Vector, End_8) == 0x8);

std::int32_t Child_Count(const Child_Vector* vec) {
    return static_cast<std::int32_t>(
        (reinterpret_cast<std::intptr_t>(vec->End_8) - reinterpret_cast<std::intptr_t>(vec->Begin_0)) >>
        3);
}

// ---- 0x140294840 -----------------------------------------------------------
// Original name unknown. Folds the dword at +0x70 of every item of the pointer
// array at +0x20 (count at +0x28) whose flag byte at +0x180 is set into the
// running CRC-32 `crc` (reflected table at 0x140a14d20, low byte first) and
// returns it. Null items are skipped.
struct Crc_Item {
    std::uint8_t Pad_0[0x70];
    std::uint32_t Value_70;
    std::uint8_t Pad_74[0x180 - 0x74];
    std::uint8_t Enabled_180;
};
static_assert(offsetof(Crc_Item, Value_70) == 0x70);
static_assert(offsetof(Crc_Item, Enabled_180) == 0x180);

struct Crc_Item_List {
    std::uint8_t Pad_0[0x20];
    Crc_Item** Items_20;
    std::int32_t Count_28;
};
static_assert(offsetof(Crc_Item_List, Items_20) == 0x20);
static_assert(offsetof(Crc_Item_List, Count_28) == 0x28);

// ---- 0x1402b5a30 -----------------------------------------------------------
// Original name unknown. For each node of the list headed at +0x48 (sentinel
// +0x40), and for each index i of the global array at 0x140a16fd0 (count from
// 0x140a16fd8 - 0x140a16fd0, computed once), calls 0x1403a51e0(element, item(i))
// where element is the node's pointer at +0x18 minus 0x18 (or 0 for a null
// pointer) and item(i) comes from 0x140294bc0(global, i).
struct Link_Node {
    std::uint8_t Pad_0[8];
    Link_Node* Next_8;
    std::uint8_t Pad_10[8];
    std::uintptr_t Element_18;
};
static_assert(offsetof(Link_Node, Next_8) == 0x8);
static_assert(offsetof(Link_Node, Element_18) == 0x18);

struct Node_List_Owner {
    std::uint8_t Pad_0[0x40];
    Link_Node Sentinel_40;
};
static_assert(offsetof(Node_List_Owner, Sentinel_40) == 0x40);

// ---- 0x1402d1fe0 -----------------------------------------------------------
// Original name unknown. For each index i below the pointer count of the
// vector at +0x50 (begin) / +0x58 (end), when the entry at i equals the given
// entry, and i is below the count of 32-byte items of that entry (its begin
// at +0x20, end at +0x28), stores the index into the int array at +0x88 at i.
struct Index_Owner {
    std::uint8_t Pad_0[0x50];
    void** Begin_50;
    void** End_58;
    std::uint8_t Pad_60[0x88 - 0x60];
    std::int32_t* Index_88;
};
static_assert(offsetof(Index_Owner, Begin_50) == 0x50);
static_assert(offsetof(Index_Owner, End_58) == 0x58);
static_assert(offsetof(Index_Owner, Index_88) == 0x88);

struct Index_Entry {
    std::uint8_t Pad_0[0x20];
    std::uintptr_t Begin_20;
    std::uintptr_t End_28;
};
static_assert(offsetof(Index_Entry, Begin_20) == 0x20);
static_assert(offsetof(Index_Entry, End_28) == 0x28);

}  // namespace

// ---- 0x14027cf90 -----------------------------------------------------------
std::int32_t Snap_Value_To_Step(void* self, std::int32_t value) {
    const bool enabled=leaf_c::Kind_Is_1_2_Or_4(reinterpret_cast<leaf_c::Kind18Object*>(engine::modes::Manager_Field<void,0x0>())) && !*engine::modes::Manager_Field<std::uint8_t,0x1e4>();
    return engine::simulation::Snap_Frame(self,value,enabled);
}

// ---- 0x14027d020 -----------------------------------------------------------
void Set_Grid_Dims_From_Mode(void* self) {
    leaf::Reset_Shift_Table_Owner_KK(self);
    Set_Grid_Dims_Body(static_cast<Grid_Object*>(self), false, 0);
}

// ---- 0x14027d730 -----------------------------------------------------------
// edx is still set at the call to 0x14027d570, but that routine never reads it.
void Set_Grid_Dims_From_Mode_Value(void* self, std::uint32_t value) {
    leaf::Reset_Shift_Table_Owner_KK(self);
    Set_Grid_Dims_Body(static_cast<Grid_Object*>(self), true, value);
}

// ---- 0x14027f710 -----------------------------------------------------------
void Add_Unique_Pointer_1d8(void* self, void* value) {
    Append_Unique_Pointer(&static_cast<Owner_Pointer_Set_1d8*>(self)->Vec_1d8, value, true);
}

// ---- 0x14027f900 -----------------------------------------------------------
void Add_Unique_Pointer_290(void* self, void* value) {
    Append_Unique_Pointer(&static_cast<Owner_Pointer_Set_290*>(self)->Vec_290, value, false);
}

// ---- 0x140291ee0 -----------------------------------------------------------
void Forward_Value_To_Child_Objects(void* self, std::int32_t value) {
    auto* vec = static_cast<Child_Vector*>(self);
    const std::int32_t count = Child_Count(vec);
    if (0 >= count) {
        return;
    }
    std::int32_t index = 0;
    do {
        Child_Item* child = vec->Begin_0[index];
        if (child != nullptr && child->Sub_360 != nullptr && child->Byte_62 == 0) {
            leaf::Change_Player_Adjustment_AAA(child->Sub_360, value);
        }
        ++index;
    } while (index < Child_Count(vec));
}

// ---- 0x140294840 -----------------------------------------------------------
std::uint32_t Crc_Enabled_Item_Values(void* self, std::uint32_t crc) {
    const auto* list = static_cast<const Crc_Item_List*>(self);
    const std::int32_t count = list->Count_28;
    if (count <= 0) {
        return crc;
    }
    const std::uint32_t* table = game::crc32_table();
    for (std::int32_t i = 0; i < count; ++i) {
        const Crc_Item* item = list->Items_20[i];
        if (item == nullptr || item->Enabled_180 == 0) {
            continue;
        }
        const std::uint32_t value = item->Value_70;
        for (int shift = 0; shift < 32; shift += 8) {
            crc = (crc >> 8) ^ table[(crc ^ (value >> shift)) & 0xff];
        }
    }
    return crc;
}

// ---- 0x1402b5a30 -----------------------------------------------------------
void Notify_Global_Items_For_Nodes(void* self) {
    auto* owner = static_cast<Node_List_Owner*>(self);
    const std::intptr_t span = *::players::Primary_Field<std::intptr_t, 0x8>() -
                               *::players::Primary_Field<std::intptr_t>();
    Link_Node* node = owner->Sentinel_40.Next_8;
    if (node == &owner->Sentinel_40) {
        return;
    }
    const auto global_count = static_cast<std::int32_t>(span >> 3);
    do {
        std::int32_t index = 0;
        if (0 < global_count) {
            do {
                const std::uintptr_t element_raw = node->Element_18;
                // 0x140294bc0 is collision::Find_Owner_By_Index (null when out of range).
                const auto item = reinterpret_cast<std::uintptr_t>(
                    collision::Find_Owner_By_Index(::players::Primary_Field<void>(), index));
                const std::uintptr_t element = element_raw == 0 ? 0 : element_raw - 0x18;
                leaf::Notify_Owner_Visibility_VR(reinterpret_cast<void*>(element), reinterpret_cast<void*>(item));
                index = index + 1;
            } while (index < global_count);
        }
        node = node->Next_8;
    } while (node != &owner->Sentinel_40);
}

// ---- 0x1402d1fe0 -----------------------------------------------------------
void Set_Index_Of_Matching_Entries(void* self, void* entry, std::int32_t index) {
    if (entry == nullptr || index < 0) {
        return;
    }
    auto* owner = static_cast<Index_Owner*>(self);
    auto* item = static_cast<Index_Entry*>(entry);
    const auto count = static_cast<std::int32_t>(
        (reinterpret_cast<std::intptr_t>(owner->End_58) -
         reinterpret_cast<std::intptr_t>(owner->Begin_50)) >>
        3);
    const auto item_count = static_cast<std::int32_t>(
        (static_cast<std::intptr_t>(item->End_28) - static_cast<std::intptr_t>(item->Begin_20)) >>
        5);
    for (std::int32_t i = 0; i < count; ++i) {
        void* element = owner->Begin_50[i];
        if (element != entry) {
            continue;
        }
        auto* slot = reinterpret_cast<std::int32_t*>(
            reinterpret_cast<std::uintptr_t>(owner->Index_88) + static_cast<std::uintptr_t>(i) * 4);
        if (slot != nullptr && index < item_count) {
            *slot = index;
        }
    }
}

}  // namespace leaf

REIMPL_REPLACE(0x14027cf90, leaf::Snap_Value_To_Step);
REIMPL_REPLACE(0x14027d020, leaf::Set_Grid_Dims_From_Mode);
REIMPL_REPLACE(0x14027d730, leaf::Set_Grid_Dims_From_Mode_Value);
REIMPL_REPLACE(0x14027f710, leaf::Add_Unique_Pointer_1d8);
REIMPL_REPLACE(0x14027f900, leaf::Add_Unique_Pointer_290);
REIMPL_REPLACE(0x140291ee0, leaf::Forward_Value_To_Child_Objects);
REIMPL_REPLACE(0x140294840, leaf::Crc_Enabled_Item_Values);
REIMPL_REPLACE(0x1402b5a30, leaf::Notify_Global_Items_For_Nodes);
REIMPL_REPLACE(0x1402d1fe0, leaf::Set_Index_Of_Matching_Entries);
