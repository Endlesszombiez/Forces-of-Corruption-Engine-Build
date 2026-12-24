// Leaf group gl: a named-record copy that registers itself, an add-unique list
// of (object, value) pairs and a setter for two slots of a hierarchy model.
// The original names are unknown for all of them; the names describe what each
// routine does.

#include "core/hook.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/gameobject/go_b/go_b.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/render/model_hierarchy.hpp"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include "game/leaf/leaf_np/leaf_api_np.hpp"
#include "game/leaf/leaf_ph/leaf_api_ph.hpp"

namespace leaf {
namespace {

// ---- 0x1404fc7e0 -----------------------------------------------------------
// Original name unknown. Appends an (object, value) pair to the vector at +0x18
// unless the object is already listed. The object is first replaced by its
// Unknown2B0 link when Has_Link_Object_With_Byte_348 accepts it. The duplicate
// check scans the count read before that test. Growth goes through 0x1404fc8a0
// with capacity + max(capacity / 10, 10), activate 0, preserve 1.
struct Object_Pair {
    void* Object_0;
    std::int32_t Value_8;
    std::uint8_t Pad_c[4];
};
static_assert(sizeof(Object_Pair) == 0x10);

struct Object_Pair_Owner {
    std::uint8_t Pad_0[0x18];
    DynamicVectorClass<Object_Pair> Pairs_18;
};
static_assert(offsetof(Object_Pair_Owner, Pairs_18) == 0x18);

void Add_Unique_Object_Pair(void* self, void* object_v, std::int32_t value) {
    auto* owner = static_cast<Object_Pair_Owner*>(self);
    auto& pairs = owner->Pairs_18;
    auto* object = static_cast<GameObjectClass*>(object_v);

    const std::int32_t count_before = pairs.ActiveCount;
    if (gameobject::Has_Link_Object_With_Byte_348(object)) {
        object = object->Unknown2B0;
    }
    for (std::int32_t i = 0; i < count_before; ++i) {
        if (pairs[i].Object_0 == static_cast<void*>(object)) {
            return;
        }
    }

    std::int32_t count = pairs.ActiveCount;
    const std::int32_t capacity = pairs.VectorMax;
    if (capacity <= count) {
        std::int32_t grow = capacity / 10;
        if (grow < 10) {
            grow = 10;
        }
        leaf::Resize_Pointer_Id_Vector_NP(&pairs, static_cast<std::uint32_t>(grow + capacity), std::uint64_t{0},
                           std::uint64_t{1});
        count = pairs.ActiveCount;
    }
    Object_Pair& slot = pairs[count];
    pairs.ActiveCount = count + 1;
    slot.Object_0 = static_cast<void*>(object);
    slot.Value_8 = value;
}

// ---- 0x14056b470 -----------------------------------------------------------
// Original name unknown. self carries an element index at +0xa8 (-1 means none).
// The hierarchy model's element at that index gets the value at +0xc0; its
// flag byte at +0x30 gets bit 7 set unless mode is 2 (mode 2 clears it), then
// the model call 0x14012def0 runs, then bit 0 is set when mode is not 1. Then
// the element named "shield_cone" (name pointer at 0x140a43b10, found through
// Find_Resource_Name_Index_BS, which is negative when absent) gets bit 0 set
// when mode is not 1 and bit 0 cleared before that.
struct Hierarchy_Slot_Owner {
    std::uint8_t Pad_0[0xa8];
    std::int32_t Index_a8;
};
static_assert(offsetof(Hierarchy_Slot_Owner, Index_a8) == 0xa8);

struct Hierarchy_Slot {
    std::uint8_t Pad_0[0x30];
    std::uint8_t Flags_30;
    std::uint8_t Pad_31[0x8f];
    std::int32_t Value_c0;
};
static_assert(offsetof(Hierarchy_Slot, Flags_30) == 0x30);
static_assert(offsetof(Hierarchy_Slot, Value_c0) == 0xc0);

void Set_Hierarchy_Slot_Mode(void* self, std::int32_t mode, std::int32_t value) {
    if (self == nullptr) {
        return;
    }
    const std::int32_t index = static_cast<Hierarchy_Slot_Owner*>(self)->Index_a8;
    if (index == -1) {
        return;
    }
    void* model = game::Get_Hierarchy_Model(self);
    if (model == nullptr) {
        return;
    }

    if (auto* slot = static_cast<Hierarchy_Slot*>(Pair16_Value_At(model, index))) {
        slot->Value_c0 = value;
        std::uint8_t flags = slot->Flags_30;
        if (mode == 2) {
            flags = static_cast<std::uint8_t>(flags & 0x7f);
        } else {
            flags = static_cast<std::uint8_t>(flags | 0x80);
        }
        slot->Flags_30 = flags;
        leaf::alHModel_Update_Bounds_PH(model);
        slot->Flags_30 = static_cast<std::uint8_t>((mode != 1 ? 1 : 0) | (slot->Flags_30 & 0xfe));
    }

    const char* name = *reimpl::at<const char*>(0x140a43b10);
    const auto named_index = static_cast<std::int32_t>(Find_Resource_Name_Index_BS(model, name));
    if (named_index >= 0) {
        if (auto* named = static_cast<Hierarchy_Slot*>(Pair16_Value_At(model, named_index))) {
            named->Flags_30 = static_cast<std::uint8_t>((named->Flags_30 & 0xfe) | (mode != 1 ? 1 : 0));
        }
    }
}

}  // namespace
}  // namespace leaf

REIMPL_REPLACE(0x1404fc7e0, leaf::Add_Unique_Object_Pair);
REIMPL_REPLACE(0x14056b470, leaf::Set_Hierarchy_Slot_Mode);
