// Leaf group gt: object routines (hash-map entries and grid cells). Original
// names are unknown for all of them; the names describe what each one does.

#include "game/production/modifier_entries.hpp"
#include "core/hook.hpp"
#include "game/foundation/hash_map_layout.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_m/leaf_api_m.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/statics/static_templates.hpp"

#include <bit>
#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_rn/leaf_api_rn.hpp"

namespace leaf {
namespace {

// Value stored in each map node (node +0x18): a float at +0x14 and a flag byte
// at +0x19 of the value, so +0x2c and +0x31 of the node.
struct Entry_Value {
    std::uint8_t Pad_0[0x14];
    float Scale_14;
    std::uint8_t Pad_18;
    std::uint8_t Flag_19;
    std::uint8_t Pad_1a[6];
};
static_assert(sizeof(Entry_Value) == 0x20);
static_assert(offsetof(Entry_Value, Flag_19) == 0x19);

using Entry_Map = foundation::HashMapLayout<std::uint64_t, Entry_Value>;
using Entry_Node = Entry_Map::Node;
static_assert(sizeof(Entry_Node) == 0x38);
static_assert(offsetof(Entry_Node, Value) == 0x18);

// Bucket index of a 64-bit key: the low 32 bits are xored with 0xdeadbeef and
// masked to 31 bits, then reduced through 0x1f31d (see the gb group; the same
// hash). A negative index gets 0x7fffffff added.
std::int32_t Hash_Bucket_Index(std::uint32_t key) {
    const std::uint32_t folded = (key ^ 0xdeadbeefu) & 0x7fffffffu;
    const std::uint32_t quotient = folded / 0x1f31du;
    const std::uint32_t remainder = folded % 0x1f31du;
    auto index = static_cast<std::int32_t>(remainder * 0x41a7u - quotient * 0xb14u);
    if (index < 0) {
        index = static_cast<std::int32_t>(static_cast<std::uint32_t>(index) + 0x7fffffffu);
    }
    return index;
}

// Two iterators per bucket: First is the stop marker, Start is where the
// search begins.
struct Hash_Bucket {
    Entry_Node* First_0;
    Entry_Node* Start_8;
};
static_assert(sizeof(Hash_Bucket) == 0x10);

// Looks the key up in the bucket walk shared by the original routines. Returns
// the matching node, or null when the key is absent.
Entry_Node* Find_Entry_Node(Entry_Map& map, std::uint64_t key) {
    auto* buckets = reinterpret_cast<Hash_Bucket*>(map.BucketsBegin);
    const auto index = static_cast<std::uint64_t>(Hash_Bucket_Index(static_cast<std::uint32_t>(key)));
    Hash_Bucket& bucket = buckets[index & map.Mask];
    Entry_Node* node = bucket.Start_8;
    if (node == map.Head) {
        return nullptr;
    }
    if (key < node->Key) {
        do {
            if (node == bucket.First_0) {
                return nullptr;
            }
            node = node->Prev;
        } while (key < node->Key);
    }
    if (node->Key < key) {
        return nullptr;
    }
    if (node == map.Head) {
        return nullptr;
    }
    return node;
}

// Find-or-insert: returns the value of the key's node. A missing key is
// inserted through the map's operator[] (0x14027dc60, which returns a pointer
// to {node, inserted}); the new value gets scale 0x3f7fffef (a float just
// below 1.0) and flag 1. Both original paths return the value address.
void* Find_Or_Insert_Entry_Value(Entry_Map* map, std::uint64_t key) {
    Entry_Node* node = Find_Entry_Node(*map, key);
    if (node == nullptr) {
        std::uint64_t key_copy = key;
        std::uint64_t pair[3]{};
        auto* result = static_cast<Entry_Node**>(leaf::Insert_Identity_Tree_QP(static_cast<void*>(map), pair, &key_copy));
        node = *result;
        node->Value.Scale_14 = std::bit_cast<float>(0x3f7fffefu);
        node->Value.Flag_19 = 1;
    }
    return static_cast<void*>(&node->Value);
}

// ---- 0x140559950 -----------------------------------------------------------
// Original name unknown. Find-or-insert in the entry map at +0x88 (sentinel
// +0x90, buckets +0xa0, mask +0xb8).
struct Owner_Entry_Map_88 {
    std::uint8_t Pad_0[0x88];
    Entry_Map Map_88;
};
static_assert(offsetof(Owner_Entry_Map_88, Map_88) == 0x88);

void* Find_Or_Insert_Entry_At_88(void* self, std::uint64_t key) {
    return Find_Or_Insert_Entry_Value(&static_cast<Owner_Entry_Map_88*>(self)->Map_88, key);
}

// ---- 0x140559a50 -----------------------------------------------------------
// Original name unknown. Find-or-insert in the entry map at +0x48, the same
// routine as 0x140559950 for a different owner layout.
struct Owner_Entry_Map_48 {
    std::uint8_t Pad_0[0x48];
    Entry_Map Map_48;
};
static_assert(offsetof(Owner_Entry_Map_48, Map_48) == 0x48);

void* Find_Or_Insert_Entry_At_48(void* self, std::uint64_t key) {
    return Find_Or_Insert_Entry_Value(&static_cast<Owner_Entry_Map_48*>(self)->Map_48, key);
}

// ---- 0x1405d75e0 -----------------------------------------------------------
// Original name unknown. Updates a ranked object's level (+0x300). The holder
// at +0x2a0 gives an element through 0x1402648b0; the highest level (+0xc4) of
// the element's entries is 0x14012dca0, and -1 means no entries (no change).
// The level is trunc((max + 1) * (1 - ratio) + 0.5), where ratio comes from
// 0x140396df0, clamped to [0, max]. A changed level is stored on the object
// and the element; when the flag is set, the entries of the element with bit
// 0x20 in their byte at +0x31 get bit 1 in their byte at +0x30.
struct Ranked_Object {
    std::uint8_t Pad_0[0x2a0];
    void* Holder_2a0;
    std::uint8_t Pad_2a8[0x58];
    std::int32_t Level_300;
};
static_assert(offsetof(Ranked_Object, Holder_2a0) == 0x2a0);
static_assert(offsetof(Ranked_Object, Level_300) == 0x300);

struct Ranked_Element {
    std::uint8_t Pad_0[0xc4];
    std::int32_t Level_c4;
};
static_assert(offsetof(Ranked_Element, Level_c4) == 0xc4);

struct Ranked_Flag_Entry {
    std::uint8_t Pad_0[0x30];
    std::uint8_t Flags_30;
    std::uint8_t Flags_31;
};
static_assert(offsetof(Ranked_Flag_Entry, Flags_31) == 0x31);

// cvttss2si: truncation toward zero, 0x80000000 for NaN and out-of-range values.
std::int32_t Truncate_Float_To_Int(float value) {
    if (value >= -2147483648.0f && value < 2147483648.0f) {
        return static_cast<std::int32_t>(value);
    }
    return static_cast<std::int32_t>(0x80000000u);
}

void Update_Ranked_Level(std::uintptr_t unused_rcx, void* object_arg, std::uint8_t refresh_entries) {
    (void)unused_rcx;  // rcx is overwritten before any use in the original
    auto* object = static_cast<Ranked_Object*>(object_arg);
    if (object->Holder_2a0 == nullptr) {
        return;
    }
    void* element_address = game::Get_Hierarchy_Model(object->Holder_2a0);
    if (element_address == nullptr) {
        return;
    }
    auto* element = static_cast<Ranked_Element*>(element_address);
    const auto max_level = leaf::Max_Object_Field_C4(static_cast<void*>(element));
    if (max_level == -1) {
        return;
    }
    const float ratio = static_cast<float>(leaf::Get_Speed_Fraction_RN(static_cast<void*>(object)));
    const float scaled = static_cast<float>(max_level + 1) * (1.0f - ratio) + 0.5f;
    std::int32_t level = Truncate_Float_To_Int(scaled);
    if (level < 0) {
        level = 0;
    } else if (level > max_level) {
        level = max_level;
    }
    if (level == object->Level_300) {
        return;
    }
    object->Level_300 = level;
    element->Level_c4 = level;
    if (refresh_entries == 0) {
        return;
    }
    std::int32_t count = static_cast<std::int32_t>(statics::Vector_Size<0xf0, 4>(reinterpret_cast<const std::uint8_t*>(element)));
    if (count > 0) {
        std::int32_t index = 0;
        do {
            auto* entry = static_cast<Ranked_Flag_Entry*>(leaf::Pair16_Value_At(static_cast<void*>(element), index));
            if ((entry->Flags_31 & 0x20) != 0) {
                entry->Flags_30 = static_cast<std::uint8_t>(entry->Flags_30 | 1);
            }
            ++index;
            count = static_cast<std::int32_t>(statics::Vector_Size<0xf0, 4>(reinterpret_cast<const std::uint8_t*>(element)));
        } while (index < count);
    }
}

}  // namespace
}  // namespace leaf

namespace engine::production {
void* Object_Time_Modifier_Entry(void* production_data,std::uint64_t type_key) {
    return leaf::Find_Or_Insert_Entry_At_48(production_data,type_key);
}
void* Object_Cost_Modifier_Entry(void* production_data,std::uint64_t type_key) {
    return leaf::Find_Or_Insert_Entry_At_88(production_data,type_key);
}
}

REIMPL_REPLACE(0x140559950, leaf::Find_Or_Insert_Entry_At_88);
REIMPL_REPLACE(0x140559a50, leaf::Find_Or_Insert_Entry_At_48);
REIMPL_REPLACE(0x1405d75e0, leaf::Update_Ranked_Level);
