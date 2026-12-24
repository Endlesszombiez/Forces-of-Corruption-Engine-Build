#include "game/io/story_log.hpp"
#include <cmath>
#include "game/config/game_constants.hpp"
#include "game/factions/record_runtime.hpp"
#include "game/config/production.hpp"
#include <cmath>
#include <xmmintrin.h>
#include "game/foundation/modifier_reduction.hpp"
#include "game/story/tutorial_state.hpp"
// Leaf group jl: ready-retry routines skipped by earlier rounds whose callees are
// now recovered (READY_ROUND.txt). Original names are unknown for most of them;
// the names describe the behaviour. See REPORT.txt for each address.

#include "game/players/registry_access.hpp"
#include "game/foundation/byte_memory.hpp"
#include "core/hook.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_p/leaf_api_p.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_jl/leaf_api_jl.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"

#include <intrin.h>
#include <malloc.h>

#include <cstdarg>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string>

// Schrage-reduced hash of a 32-bit name (leaf_a/string_hash.cpp, 0x14011f9c0).
std::int64_t Name_Hash_Schrage(std::uint64_t, const std::string* name);

namespace {

// ---- shared layouts ---------------------------------------------------------

// Vector header: begin pointer at +8 and int32 count at +0x10.
struct Vector_Header_JL {
    std::uint8_t Pad_00[8];
    void* Begin_08;
    std::int32_t Count_10;
    std::uint8_t Pad_14[4];
};
static_assert(sizeof(Vector_Header_JL) == 0x18);
static_assert(offsetof(Vector_Header_JL, Begin_08) == 0x8);
static_assert(offsetof(Vector_Header_JL, Count_10) == 0x10);

// Bucket of a chained map: first and last node of the bucket.
template <typename Node>
struct Bucket_JL {
    Node* First_00;
    Node* Last_08;
};
static_assert(sizeof(Bucket_JL<void*>) == 0x10);

// Header of a map with 32-bit keys: sentinel at +8, count at +0x10, buckets at +0x18,
// bucket mask at +0x30, bucket count at +0x38.
template <typename Node>
struct Hash_Map_JL {
    std::uint8_t Flag_00;
    std::uint8_t Pad_01[3];
    float Max_Load_04;
    Node* End_08;
    std::uint64_t Size_10;
    Bucket_JL<Node>* Buckets_18;
    Bucket_JL<Node>* Buckets_End_20;
    Bucket_JL<Node>* Buckets_Cap_28;
    std::uint64_t Mask_30;
    std::uint64_t Bucket_Count_38;
    std::uint64_t Alloc_Param_40;
    std::uint64_t Size_48;
    std::uint64_t Size_50;
};
static_assert(sizeof(Hash_Map_JL<void*>) == 0x58);
static_assert(offsetof(Hash_Map_JL<void*>, End_08) == 0x8);
static_assert(offsetof(Hash_Map_JL<void*>, Size_10) == 0x10);
static_assert(offsetof(Hash_Map_JL<void*>, Buckets_18) == 0x18);
static_assert(offsetof(Hash_Map_JL<void*>, Mask_30) == 0x30);
static_assert(offsetof(Hash_Map_JL<void*>, Bucket_Count_38) == 0x38);

// The same bucket chain embedded in a larger owner: sentinel at +0, buckets at +0x10,
// mask at +0x28 (the owners place it at +0x10, +0x12100 and +0x120c0).
template <typename Node>
struct Hash_Window_JL {
    Node* End_00;
    std::uint8_t Pad_08[8];
    Bucket_JL<Node>* Buckets_10;
    std::uint8_t Pad_18[0x10];
    std::uint64_t Mask_28;
};
static_assert(sizeof(Hash_Window_JL<void*>) == 0x30);
static_assert(offsetof(Hash_Window_JL<void*>, Buckets_10) == 0x10);
static_assert(offsetof(Hash_Window_JL<void*>, Mask_28) == 0x28);

// Map nodes: links at +0 and +8 (the chain walks +8), key from +0x10.
struct Node_U32_JL {
    Node_U32_JL* Link_00;
    Node_U32_JL* Link_08;
    std::uint32_t Key_10;
    std::uint8_t Pad_14[0xc];
};
static_assert(sizeof(Node_U32_JL) == 0x20);

struct Node_F64_JL {
    Node_F64_JL* Link_00;
    Node_F64_JL* Link_08;
    std::uint64_t Key_10;
    float Value_18;
    std::uint8_t Pad_1c[4];
};
static_assert(sizeof(Node_F64_JL) == 0x20);

struct Node_I32_JL {
    Node_I32_JL* Link_00;
    Node_I32_JL* Link_08;
    std::int32_t Key_10;
    std::uint32_t Value_14;
    std::uint8_t Pad_18[8];
};
static_assert(sizeof(Node_I32_JL) == 0x20);

// Name-keyed node: the key string at +0x10, freed through the Named_Object release.
struct Node_Name_JL {
    Node_Name_JL* Link_00;
    Node_Name_JL* Link_08;
    std::uint8_t Key_10[0x20];
    std::uint8_t Pad_30[8];
};
static_assert(sizeof(Node_Name_JL) == 0x38);
static_assert(offsetof(Node_Name_JL, Key_10) == 0x10);

// Intrusive list node: next at +8, object link at +0x18 (the object starts 0x18 before it).
struct Link_Node_JL {
    std::uint8_t Pad_00[8];
    Link_Node_JL* Next_08;
    std::uint8_t Pad_10[8];
    std::uintptr_t Value_18;
};
static_assert(sizeof(Link_Node_JL) == 0x20);

// 0x48-byte group: list sentinel at +8 (first node at +0x10), count at +0x30.
struct Ring_Group_JL {
    std::uint8_t Pad_00[8];
    Link_Node_JL Sentinel_08;
    std::uint8_t Pad_28[8];
    std::int32_t Count_30;
    std::uint8_t Pad_34[0x48 - 0x34];
};
static_assert(sizeof(Ring_Group_JL) == 0x48);
static_assert(offsetof(Ring_Group_JL, Sentinel_08) == 0x8);
static_assert(offsetof(Ring_Group_JL, Count_30) == 0x30);

// MSVC std::map node: left, parent, right, color, isnil; value pointer at +0x28.
struct Tree_Node_JL {
    Tree_Node_JL* Left_00;
    Tree_Node_JL* Parent_08;
    Tree_Node_JL* Right_10;
    std::uint8_t Color_18;
    std::uint8_t IsNil_19;
    std::uint8_t Pad_1a[0xe];
    std::uint8_t* Value_28;
};
static_assert(sizeof(Tree_Node_JL) == 0x30);
static_assert(offsetof(Tree_Node_JL, IsNil_19) == 0x19);
static_assert(offsetof(Tree_Node_JL, Value_28) == 0x28);

// 0x18-byte record moved by value (three qwords).
struct Triple_JL {
    std::uint64_t Q0;
    std::uint64_t Q1;
    std::uint64_t Q2;
};
static_assert(sizeof(Triple_JL) == 0x18);

// Positioned object (floats at +0x78, +0x7c, +0x80).
struct Positioned_JL {
    std::uint8_t Pad_00[0x78];
    float X_78;
    float Y_7c;
    float Z_80;
};
static_assert(offsetof(Positioned_JL, Z_80) == 0x80);

// ---- helpers ----------------------------------------------------------------

// Bucket index: (x mod 127773) * 16807 - (x / 127773) * 2836 on the key masked with
// (key ^ 0xdeadbeef) & 0x7fffffff, a negative result gets 0x7fffffff added; then
// ANDed with the bucket mask (the 64-bit mask is applied to the sign-extended value).
std::int64_t Bucket_Slot_JL(std::uint32_t key, std::uint64_t mask) {
    const std::uint32_t x = (key ^ 0xdeadbeefu) & 0x7fffffffu;
    const auto value = static_cast<std::int32_t>((x % 0x1f31du) * 0x41a7u + (x / 0x1f31du) * 0xfffff4ecu);
    const std::int32_t index = value < 0 ? value + 0x7fffffff : value;
    return static_cast<std::int64_t>(index) & static_cast<std::int64_t>(mask);
}

// In-order successor of a map node (MSVC _Tree_iterator::operator++).
Tree_Node_JL* Tree_Successor_JL(Tree_Node_JL* node) {
    if (node->Right_10->IsNil_19 == 0) {
        Tree_Node_JL* current = node->Right_10;
        while (current->Left_00->IsNil_19 == 0) current = current->Left_00;
        return current;
    }
    Tree_Node_JL* child = node;
    Tree_Node_JL* parent = node->Parent_08;
    while (parent->IsNil_19 == 0 && child == parent->Right_10) {
        child = parent;
        parent = parent->Parent_08;
    }
    return parent;
}

// ---- owners -----------------------------------------------------------------

// Pointer vector at +0x2c0 with a flag at +0x360.
struct Pointer_Set_Owner_JL {
    std::uint8_t Pad_0000[0x2c0];
    Vector_Header_JL Vector_2c0;
    std::uint8_t Pad_02d8[0x360 - 0x2d8];
    std::uint64_t Flag_360;
};
static_assert(offsetof(Pointer_Set_Owner_JL, Vector_2c0) == 0x2c0);
static_assert(offsetof(Pointer_Set_Owner_JL, Flag_360) == 0x360);

// 0x28-byte element array at +0x2228 with the key int at +0x1c of each element.
struct Element_Owner_2228_JL {
    std::uint8_t Pad_0000[0x2228];
    Vector_Header_JL Array_2228;
};
static_assert(offsetof(Element_Owner_2228_JL, Array_2228) == 0x2228);

struct Element_28_JL {
    std::uint8_t Pad_00[0x1c];
    std::int32_t Key_1c;
    std::uint8_t Pad_20[8];
};
static_assert(sizeof(Element_28_JL) == 0x28);

// Group table at +0x1c0 (nearest-object search) and at +0x548 (rounded sum).
struct Group_Owner_1c0_JL {
    std::uint8_t Pad_0000[0x1c0];
    Ring_Group_JL* Groups_1c0;
};
static_assert(offsetof(Group_Owner_1c0_JL, Groups_1c0) == 0x1c0);

struct Group_Owner_548_JL {
    std::uint8_t Pad_0000[0x548];
    Ring_Group_JL* Groups_548;
};
static_assert(offsetof(Group_Owner_548_JL, Groups_548) == 0x548);

// Object holding a group index at +0x4c.
struct Group_Index_Owner_JL {
    std::uint8_t Pad_0000[0x4c];
    std::int32_t Index_4c;
};
static_assert(offsetof(Group_Index_Owner_JL, Index_4c) == 0x4c);

// Component pointer at +0xf0 of an object; the component has a float at +0x198.
struct Component_Owner_JL {
    std::uint8_t Pad_0000[0xf0];
    struct Component_Value_JL* Component_f0;
};
static_assert(offsetof(Component_Owner_JL, Component_f0) == 0xf0);

struct Component_Value_JL {
    std::uint8_t Pad_0000[0x198];
    float Value_198;
};
static_assert(offsetof(Component_Value_JL, Value_198) == 0x198);

// Two float-keyed windows (0x120c0 and 0x12100) in one owner.
struct Float_Map_Owner_JL {
    std::uint8_t Pad_0000[0x120c0];
    Hash_Window_JL<Node_F64_JL> Window_120c0;
    std::uint8_t Pad_120f0[0x12100 - 0x120c0 - sizeof(Hash_Window_JL<Node_F64_JL>)];
    Hash_Window_JL<Node_F64_JL> Window_12100;
};
static_assert(offsetof(Float_Map_Owner_JL, Window_120c0) == 0x120c0);
static_assert(offsetof(Float_Map_Owner_JL, Window_12100) == 0x12100);

// Int-keyed window at +0x10.
struct Int_Map_Owner_JL {
    std::uint8_t Pad_0000[0x10];
    Hash_Window_JL<Node_I32_JL> Window_10;
};
static_assert(offsetof(Int_Map_Owner_JL, Window_10) == 0x10);

// Owner of a sorted tree of records with a key at +0x20 (0x40-byte nodes).
struct Record_Node_JL {
    Record_Node_JL* Next_00;
    Record_Node_JL* Prev_08;
    std::uint8_t Pad_10[0x10];
    std::uint8_t Key_20[0x20];
};
static_assert(sizeof(Record_Node_JL) == 0x40);

struct Record_List_JL {
    Record_Node_JL* Head_00;
    std::uint64_t Count_08;
};
static_assert(sizeof(Record_List_JL) == 0x10);

// Owner of 0x1d0-style records: begin at +0x1610, end at +0x1618, element stride 0x28.
struct Entry_Owner_1610_JL {
    std::uint8_t Pad_0000[0x1610];
    std::uint8_t* Begin_1610;
    std::uint8_t* End_1618;
};
static_assert(offsetof(Entry_Owner_1610_JL, End_1618) == 0x1618);

// Owner of a pointer-keyed tree and a pointer list (the tree at +0x28, count at +0x30).
struct Pair_Tree_Owner_JL {
    std::uint8_t Pad_0000[0x28];
    Tree_Node_JL* Head_28;
    std::uint64_t Count_30;
};
static_assert(offsetof(Pair_Tree_Owner_JL, Head_28) == 0x28);
static_assert(offsetof(Pair_Tree_Owner_JL, Count_30) == 0x30);

struct Pair_Key_Object_JL {
    std::uint8_t Pad_0000[0x298];
    std::uint64_t Key_298;
};
static_assert(offsetof(Pair_Key_Object_JL, Key_298) == 0x298);

struct Pair_Element_JL {
    std::uint8_t Pad_00[0x30];
    std::uint64_t A_30;
    std::uint8_t Pad_38[8];
    std::uint64_t B_40;
};
static_assert(offsetof(Pair_Element_JL, B_40) == 0x40);

// Owner of a map pair: fields at +0 and +4 (-1), +8, +0xc (-1), the tree head at +0x10,
// size at +0x18, then +0x20 and +0x28.
struct Map_Pair_Owner_JL {
    std::int32_t Field_00;
    std::int32_t Field_04;
    std::int32_t Field_08;
    std::int32_t Field_0c;
    Tree_Node_JL* Head_10;
    std::uint64_t Size_18;
    std::uint64_t Field_20;
    std::uint16_t Field_28;
};
static_assert(offsetof(Map_Pair_Owner_JL, Head_10) == 0x10);
static_assert(offsetof(Map_Pair_Owner_JL, Field_28) == 0x28);

// Triple vector: begin, end, capacity.
struct Triple_Vector_JL {
    Triple_JL* Begin_00;
    Triple_JL* End_08;
    Triple_JL* Cap_10;
};
static_assert(sizeof(Triple_Vector_JL) == 0x18);

// Two game strings: one at +0 and one at +0x28.
struct Two_Game_Strings_JL {
    statics::GameString First_00;
    std::uint8_t Pad_20[8];
    statics::GameString Second_28;
};
static_assert(sizeof(Two_Game_Strings_JL) == 0x48);
static_assert(offsetof(Two_Game_Strings_JL, Second_28) == 0x28);

// Owner of a pointer vector of 8-byte elements (copy constructor target).
struct Qword_Vector_JL {
    std::uint64_t* Begin_00;
    std::uint64_t* End_08;
    std::uint64_t* Cap_10;
};
static_assert(sizeof(Qword_Vector_JL) == 0x18);

// Owner of a pointer list (begin +0x10, count +0x18) with flags at +0x108 of the items.
struct Item_List_JL {
    std::uint8_t Pad_00[0x10];
    void** Items_10;
    std::int32_t Count_18;
};
static_assert(offsetof(Item_List_JL, Count_18) == 0x18);

struct Item_Flag_JL {
    std::uint8_t Pad_00[0x108];
    std::uint8_t Flag_108;
};
static_assert(offsetof(Item_Flag_JL, Flag_108) == 0x108);

// Reference with an index at +4 (-1 when unset).
struct Owner_Ref_JL {
    std::uint8_t Pad_00[4];
    std::int32_t Index_04;
};
static_assert(offsetof(Owner_Ref_JL, Index_04) == 4);

// Owner of a 0x20-byte element pointer (its +0x68 holds an id).
struct Owner_Id_JL {
    std::uint8_t Pad_00[0x68];
    std::uint64_t Id_68;
};
static_assert(offsetof(Owner_Id_JL, Id_68) == 0x68);

}  // namespace

namespace leaf {

// ---- 0x1402862b0: remove the value from the pointer vector (or null its slot) ----
// The flag at +0x360 chooses between two paths. Non-zero: the first matching slot is
// set to null and the result is true. Zero: the first match is erased through
// Erase_Pointer_Vector_BP (0x1400475e0), which decides the result.
bool Erase_Pointer_Or_Clear_Slot_JL(void* self, std::uintptr_t value) {
    auto* owner = static_cast<Pointer_Set_Owner_JL*>(self);
    auto* slots = static_cast<std::uintptr_t*>(owner->Vector_2c0.Begin_08);
    const std::int32_t count = owner->Vector_2c0.Count_10;
    if (owner->Flag_360 != 0) {
        if (count > 0) {
            for (std::int32_t index = 0; index < count; ++index) {
                if (slots[index] == value) {
                    slots[index] = 0;
                    return true;
                }
            }
        }
        return false;
    }
    if (slots == nullptr) return false;
    if (count > 0) {
        for (std::int32_t index = 0; index < count; ++index) {
            if (slots[index] == value) {
                // The original also tests the index against -1 here; a loop index cannot be -1.
                return Erase_Pointer_Vector_BP(&owner->Vector_2c0, index);
            }
        }
    }
    return false;
}

// ---- 0x1402a8ee0: nearest object in a group to a point ----
// Walks the group's list, measuring the squared distance from the point (xmm) to
// each object. The first candidate is taken; later ones replace it only when their
// distance is strictly smaller (an unordered compare keeps the current one).
void* Nearest_Group_Object_JL(void* self, void* index_owner, void* point) {
    if (index_owner == nullptr || point == nullptr) return nullptr;
    auto* owner = static_cast<Group_Owner_1c0_JL*>(self);
    auto* index = static_cast<Group_Index_Owner_JL*>(index_owner);
    Ring_Group_JL* group = owner->Groups_1c0 + index->Index_4c;
    if (group == nullptr || group->Count_30 < 1) return nullptr;

    auto* target = static_cast<Positioned_JL*>(point);
    Link_Node_JL* sentinel = &group->Sentinel_08;
    Positioned_JL* best = nullptr;
    float best_distance = 0.0f;
    for (Link_Node_JL* node = sentinel->Next_08; node != sentinel; node = node->Next_08) {
        Positioned_JL* candidate =
            node->Value_18 != 0 ? reinterpret_cast<Positioned_JL*>(node->Value_18 - 0x18) : nullptr;
        if (candidate == nullptr) continue;
        const float dx = target->X_78 - candidate->X_78;
        const float dy = target->Y_7c - candidate->Y_7c;
        const float dz = target->Z_80 - candidate->Z_80;
        const float distance = dx * dx + dy * dy + dz * dz;
        if (best == nullptr) {
            best = candidate;
            best_distance = distance;
        } else if (best_distance > distance) {
            best = candidate;
            best_distance = distance;
        }
    }
    return best;
}

// ---- 0x1402aba70: rounded sum of a group's component values ----
// Sums the float at +0x198 of each object's component (+0xf0) in the group at the
// index (out-of-range indices leave the group null, and the original then faults
// reading the list head at +0x10, which this code reproduces). The result is the
// truncated sum, plus one when the fraction is above the constant at 0x140b168cc.
float Group_Float_Sum_JL(void* self, std::int32_t index) {
    auto* owner = static_cast<Group_Owner_548_JL*>(self);
    const std::uintptr_t begin = *::players::Primary_Field<std::uintptr_t>();
    const std::uintptr_t end = *::players::Primary_Field<std::uintptr_t, 0x8>();
    const auto size = static_cast<std::int32_t>(static_cast<std::int64_t>(end - begin) >> 3);
    Ring_Group_JL* group = nullptr;
    if (index >= 0 && index < size) group = owner->Groups_548 + index;

    // Members carry fractions of one company, for example 1/18. Rounding
    // after each addition made four full companies consume five slots with
    // FoC's zero threshold. Round just once at the existing float boundary.
    double sum = 0.0;
    for (Link_Node_JL* node = group->Sentinel_08.Next_08; node != &group->Sentinel_08; node = node->Next_08) {
        Component_Owner_JL* object =
            node->Value_18 != 0 ? reinterpret_cast<Component_Owner_JL*>(node->Value_18 - 0x18) : nullptr;
        if (object != nullptr && object->Component_f0 != nullptr) {
            sum += object->Component_f0->Value_198;
        }
    }

    return static_cast<float>(sum);
}

std::int32_t Rounded_Group_Float_Sum_JL(void* self, std::int32_t index) {
    const float sum = Group_Float_Sum_JL(self, index);
    const float floored = std::floor(sum);
    std::int32_t result = _mm_cvtt_ss2si(_mm_set_ss(sum));
    if (!(engine::config::Current_Production_Configuration().Allow_Reinforcement_Percentage_Normalized >= sum - floored)) result=static_cast<std::int32_t>(static_cast<std::uint32_t>(result)+1u);
    return result;
}

// ---- 0x1402c7170: destructor body of LinearInterpolator ----
// Sets the LinearInterpolator vtable, frees the 8-byte element storage (begin at +0x10,
// capacity at +0x20) through the game's sized delete, clears the three pointers, and
// leaves the Interpolator vtable.
void Linear_Interpolator_Destroy_JL(void* self) {
    struct Interp_Owner {
        void* Vftable_00;
        std::uint8_t Flag_08;
        std::uint8_t Pad_09[7];
        std::uint8_t* Begin_10;
        std::uint8_t* End_18;
        std::uint8_t* Cap_20;
    };
    static_assert(offsetof(Interp_Owner, Cap_20) == 0x20);
    auto* owner = static_cast<Interp_Owner*>(self);
    engine::factions::Install_Interpolator_Table(self);
    if (owner->Begin_10 != nullptr) {
        const std::uint64_t bytes = static_cast<std::uint64_t>(owner->Cap_20 - owner->Begin_10) & ~std::uint64_t{7};
        game_stl::Deallocate_Bytes(owner->Begin_10, bytes);
        owner->Begin_10 = nullptr;
        owner->End_18 = nullptr;
        owner->Cap_20 = nullptr;
    }
    engine::factions::Install_Interpolator_Table(self,true);
}

// ---- 0x1402c7e40 and 0x1402c7ef0: float lookup by a 64-bit key ----
// Walks the bucket's chain from its last node while the key is below the node key;
// returns the value of the first node whose key is at least the search key, or 0.
float Find_Float_In_Window_JL(Hash_Window_JL<Node_F64_JL>* window, std::uint64_t key) {
    Node_F64_JL* sentinel = window->End_00;
    Bucket_JL<Node_F64_JL>* bucket =
        window->Buckets_10 + Bucket_Slot_JL(static_cast<std::uint32_t>(key), window->Mask_28);
    Node_F64_JL* node = bucket->Last_08;
    if (node == sentinel) return 0.0f;
    std::uint64_t node_key = node->Key_10;
    if (key < node_key) {
        do {
            if (node == bucket->First_00) return 0.0f;
            node = node->Link_08;
        } while (key < node->Key_10);
        node_key = node->Key_10;
    }
    if (key <= node_key) {
        if (node == nullptr) node = sentinel;
        if (node != sentinel) return node->Value_18;
    }
    return 0.0f;
}

float Find_Float_By_Key64_JL(void* self, std::uint64_t key) {
    auto* owner = static_cast<Float_Map_Owner_JL*>(self);
    return Find_Float_In_Window_JL(&owner->Window_120c0, key);
}

float Find_Float_By_Key64_Second_JL(void* self, std::uint64_t key) {
    auto* owner = static_cast<Float_Map_Owner_JL*>(self);
    return Find_Float_In_Window_JL(&owner->Window_12100, key);
}

// Locale/region selection with one compiler-owned empty fallback String.
void* Thread_Epoch_Slot_JL(void* self, std::uint32_t slot, std::int32_t mode) {
 return const_cast<game_stl::String*>(&engine::config::Splash_Name(self,slot,mode));
}

// ---- 0x1402d3c10: find by 32-bit key in a chained map (result by out pointer) ----
// The chain is walked from the bucket's last node. The node found is the first with
// key <= search key; when its key is below the search key, the end sentinel is
// returned. Returns the out pointer.
void* Find_Node_By_Key32_JL(void* self, void* out_slot, const void* key_slot) {
    auto* map = static_cast<Hash_Map_JL<Node_U32_JL>*>(self);
    auto** out = static_cast<Node_U32_JL**>(out_slot);
    const std::uint32_t wanted = *static_cast<const std::uint32_t*>(key_slot);
    Node_U32_JL* sentinel = map->End_08;
    Bucket_JL<Node_U32_JL>* bucket =
        map->Buckets_18 + Bucket_Slot_JL(wanted, map->Mask_30);
    Node_U32_JL* node = bucket->Last_08;
    if (node != sentinel) {
        std::uint32_t node_key = node->Key_10;
        for (;;) {
            if (node_key <= wanted) {
                if (node->Key_10 < wanted) node = nullptr;
                if (node == nullptr) node = sentinel;
                *out = node;
                return out_slot;
            }
            if (node == bucket->First_00) break;
            node = node->Link_08;
            node_key = node->Key_10;
        }
    }
    *out = sentinel;
    return out_slot;
}

// ---- 0x1402ff240: erase the element with a key from the 0x28-byte array ----
// Finds the first element whose key (+0x1c) matches and erases it through
// Erase_Element_28_JF (0x1402e9ae0). The original returns that call's result on a
// match and an unspecified rax otherwise; the callers do not use the result.
bool Erase_Element_By_Key_JL(void* self, std::int32_t key) {
    auto* owner = static_cast<Element_Owner_2228_JL*>(self);
    const std::int32_t count = owner->Array_2228.Count_10;
    if (count < 1) return false;
    auto* elements = static_cast<std::uint8_t*>(owner->Array_2228.Begin_08);
    for (std::int32_t index = 0; index < count; ++index) {
        auto* element = reinterpret_cast<Element_28_JL*>(elements + std::uint64_t{static_cast<std::uint32_t>(index)} * 0x28);
        if (element->Key_1c == key) {
            return Erase_Element_28_JF_Entry(&owner->Array_2228, index);
        }
    }
    return false;
}

// ---- 0x140322b40: empty two game strings (the one at +0x28 first) ----
void Tidy_Two_Game_Strings_JL(void* self) {
    auto* strings = static_cast<Two_Game_Strings_JL*>(self);
    statics::Tidy_Game_String(&strings->Second_28);
    statics::Tidy_Game_String(&strings->First_00);
}

// ---- 0x140327b10: debug log printf (gated by 0x140b304c0, appended to the log ring) ----
// Formats into the static buffer, or into a stack block when the format is longer
// than 0x100 characters (3x its length, at most 0x10000). The formatted text is
// appended to the log ring when 0x140b39098 is set.
void Log_Format_JL(const char* format, ...) {
    if (*engine::tutorial::Field<std::uint8_t>(0x170) == 0) return;
    const auto length = static_cast<std::int32_t>(std::strlen(format));
    char* buffer = engine::event_log::Scratch();
    if (length > 0x100) {
        const std::int32_t scaled = length * 3;
        const std::int32_t capacity = scaled < 0x10000 ? scaled : 0x10000;
        buffer = static_cast<char*>(_alloca(static_cast<std::size_t>(capacity) + 0xf));
    }
    va_list arguments;
    va_start(arguments, format);
    Vsprintf_Unbounded_14032f990_Entry(buffer, format, arguments);
    if (engine::event_log::Published() != nullptr) {
        const auto written = static_cast<std::int32_t>(std::strlen(buffer));
        engine::event_log::Append(buffer, written);
    }
    va_end(arguments);
}

// ---- 0x140331b70: owner id of an indexed owner, else the first flagged item ----
// A reference with a valid index yields the owner's id (+0x68). Otherwise the first
// item whose byte at +0x108 is set is returned, or 0.
std::uint64_t Owner_Id_Or_First_Flagged_JL(void* self, void* reference) {
    auto* list = static_cast<Item_List_JL*>(self);
    auto* ref = static_cast<Owner_Ref_JL*>(reference);
    if (ref->Index_04 != -1) {
        auto* owner = static_cast<Owner_Id_JL*>(
            collision::Find_Owner_By_Index(::players::Primary_Field<void>(), ref->Index_04));
        if (owner != nullptr) return owner->Id_68;
    }
    for (std::int32_t index = 0; index < list->Count_18; ++index) {
        if (static_cast<Item_Flag_JL*>(list->Items_10[index])->Flag_108 != 0) {
            return reinterpret_cast<std::uint64_t>(list->Items_10[index]);
        }
    }
    return 0;
}

// ---- 0x140373530: index of the entry whose key test (0x1404c4e00) accepts the key ----
// Each entry is 0x28 bytes; the test is applied to the entry's +8 address. Returns the
// entry's first dword, or -1 when no entry accepts the key.
std::int32_t Find_Index_By_Record_Key_JL(void* self, std::uint64_t key) {
    auto* owner = static_cast<Entry_Owner_1610_JL*>(self);
    const auto count = static_cast<std::int64_t>(owner->End_1618 - owner->Begin_1610) / 0x28;
    if (count != 0) {
        std::uint64_t index = 0;
        do {
            if (leaf::Pair_List_Contains_Key(owner->Begin_1610 + index * 0x28 + 0x8, reinterpret_cast<void*>(key))) {
                return *reinterpret_cast<std::int32_t*>(owner->Begin_1610 + index * 0x28);
            }
            ++index;
        } while (index < static_cast<std::uint64_t>(
                             static_cast<std::int64_t>(owner->End_1618 - owner->Begin_1610) / 0x28));
    }
    return -1;
}

// ---- 0x1403a5920: remove every record whose key equals the argument ----
// Removed nodes are unlinked, their key is cleared (Clear_Object_Key_Record) and the
// node is freed (0x40 bytes). Returns true when at least one node was removed.
bool Erase_Matching_Records_JL(void* self, const void* key) {
    auto* list = static_cast<Record_List_JL*>(self);
    std::int32_t removed = 0;
    Record_Node_JL* node = list->Head_00->Next_00;
    if (node != list->Head_00) {
        do {
            Record_Node_JL* next = node->Next_00;
            if (leaf_h::Record_Key_Equal(reinterpret_cast<const leaf_h::RecordKey*>(node->Key_20),
                                         static_cast<const leaf_h::RecordKey*>(key))) {
                node->Prev_08->Next_00 = next;
                next->Prev_08 = node->Prev_08;
                --list->Count_08;
                leaf::Clear_Object_Key_Record(node->Key_20);
                game_stl::Game_Delete(node, 0x40);
                ++removed;
            }
            node = next;
        } while (node != list->Head_00);
    }
    return removed > 0;
}

// ---- 0x1403ef160: construct a 32-bit-keyed chained map with 8 buckets ----
// The map starts with a self-linked sentinel node, eight empty buckets (first and
// last = sentinel), a load factor of 1.0, and the given allocator parameter.
void* Construct_Hash_Map_U32_JL(void* self, std::uint64_t allocator_param) {
    auto* map = static_cast<Hash_Map_JL<Node_U32_JL>*>(self);
    map->Flag_00 = 0;
    map->End_08 = nullptr;
    map->Size_10 = 0;
    auto* sentinel = static_cast<Node_U32_JL*>(game_stl::Game_New(0x20));
    sentinel->Link_00 = sentinel;
    sentinel->Link_08 = sentinel;
    map->End_08 = sentinel;
    map->Buckets_18 = nullptr;
    map->Buckets_End_20 = nullptr;
    map->Buckets_Cap_28 = nullptr;
    map->Mask_30 = 7;
    map->Bucket_Count_38 = 8;
    map->Max_Load_04 = 1.0f;
    auto* buckets = static_cast<Bucket_JL<Node_U32_JL>*>(game_stl::Game_New(0x80));
    map->Buckets_18 = buckets;
    map->Buckets_End_20 = buckets + 8;
    map->Buckets_Cap_28 = buckets + 8;
    auto* slots = reinterpret_cast<Node_U32_JL**>(buckets);
    for (std::int32_t slot = 0; slot < 16; ++slot) slots[slot] = sentinel;
    map->Alloc_Param_40 = allocator_param;
    map->Size_48 = 0;
    map->Size_50 = 0;
    return self;
}

// ---- 0x1403f28e0: bucket count needed for a number of elements ----
// ceil(count / max load) as an unsigned integer (with the upper half of the uint64
// range handled as the original does), at least 8; the current bucket count is kept
// unless the target is larger, and 8x is used for small tables.
std::uint64_t Bucket_Count_For_Size_JL(void* self, std::uint64_t count) {
    auto* map = static_cast<Hash_Map_JL<Node_U32_JL>*>(self);
    const std::uint64_t current = map->Bucket_Count_38;
    float quotient = static_cast<float>(count) / map->Max_Load_04;
    quotient = std::ceil(quotient);
    std::int64_t adjust = 0;
    if (quotient >= 9223372036854775808.0f) {
        quotient = quotient - 9223372036854775808.0f;
        if (quotient < 9223372036854775808.0f) adjust = INT64_MIN;
    }
    const std::uint64_t converted =
        static_cast<std::uint64_t>(static_cast<std::int64_t>(quotient)) + static_cast<std::uint64_t>(adjust);
    std::uint64_t target = 8;
    if (converted > target) target = converted;
    if (target <= current) return current;
    if (current < 0x200 && target <= current * 8) return current * 8;
    return target;
}

// ---- 0x14040d040: copy-construct a vector of pointers ----
// Empties the destination, then allocates count qwords (game allocator, leaf_iy) and
// copies the source bytes with memmove. Returns the destination.
void* Copy_Construct_Pointer_Vector_JL(void* self, const void* source) {
    auto* dst = static_cast<Qword_Vector_JL*>(self);
    const auto* src = static_cast<const Qword_Vector_JL*>(source);
    dst->Begin_00 = nullptr;
    dst->End_08 = nullptr;
    dst->Cap_10 = nullptr;
    std::uint64_t* first = src->Begin_00;
    std::uint64_t* last = src->End_08;
    if (first != last) {
        const auto bytes = static_cast<std::int64_t>(reinterpret_cast<std::uintptr_t>(last) -
                                                     reinterpret_cast<std::uintptr_t>(first));
        const std::int64_t count = bytes >> 3;
        auto* block = static_cast<std::uint64_t*>(leaf::Allocate_Count_Qwords_IY(self, static_cast<std::uint64_t>(count)));
        dst->Begin_00 = block;
        dst->End_08 = block;
        dst->Cap_10 = block + count;
        foundation::Move_Bytes( block, first, static_cast<std::uint64_t>(bytes));
        dst->End_08 = block + count;
    }
    return self;
}

// ---- 0x140438750: move 0x18-byte records (first..last) to dest, then free the range ----
// Each record's three qwords are read, the source is cleared and the qwords are
// written to dest. The destination end is passed to Free_Pointer_Vector_Range_Entry
// (the owner argument is not read there) and returned.
void* Move_Triples_Then_Free_JL(Triple_JL* first, Triple_JL* last, Triple_JL* dest, void* /*owner*/) {
    Triple_JL* out = dest;
    for (Triple_JL* source = first; source != last; ++source) {
        const std::uint64_t q0 = source->Q0;
        const std::uint64_t q1 = source->Q1;
        const std::uint64_t q2 = source->Q2;
        source->Q0 = 0;
        source->Q1 = 0;
        source->Q2 = 0;
        out->Q0 = q0;
        out->Q1 = q1;
        out->Q2 = q2;
        ++out;
    }
    leaf::Free_Pointer_Vector_Range_Entry(out, out);
    return out;
}

// ---- 0x14043e920: reset a triple vector onto new storage ----
// Frees the old element storage (after releasing each entry's pointer vector) and sets
// begin, end (begin + size) and capacity (begin + capacity) to the new storage.
void Reset_Triple_Vector_JL(void* self, Triple_JL* storage, std::uint64_t size, std::uint64_t capacity) {
    auto* vector = static_cast<Triple_Vector_JL*>(self);
    if (vector->Begin_00 != nullptr) {
        leaf::Free_Pointer_Vector_Range_Entry(vector->Begin_00, vector->End_08);
        const std::uint64_t bytes =
            static_cast<std::uint64_t>((static_cast<std::int64_t>(reinterpret_cast<std::uintptr_t>(vector->Cap_10) -
                                                                  reinterpret_cast<std::uintptr_t>(vector->Begin_00)) /
                                        24) *
                                       24);
        game_stl::Deallocate_Bytes(vector->Begin_00, bytes);
    }
    vector->Begin_00 = storage;
    vector->End_08 = storage + size;
    vector->Cap_10 = storage + capacity;
}

// ---- 0x140471470: find a pair element in an ordered tree by two keys ----
// Walks the tree in order and returns the first element whose two keys (+0x30 and
// +0x40) match the keys of the two objects (+0x298), in either order; 0 otherwise.
void* Find_Pair_Element_In_Tree_JL(void* self, void* first_object, void* second_object) {
    auto* owner = static_cast<Pair_Tree_Owner_JL*>(self);
    if (owner->Count_30 == 0) return nullptr;
    Tree_Node_JL* head = owner->Head_28;
    const std::uint64_t key_a = static_cast<Pair_Key_Object_JL*>(first_object)->Key_298;
    const std::uint64_t key_b = static_cast<Pair_Key_Object_JL*>(second_object)->Key_298;
    Tree_Node_JL* node = head->Left_00;
    while (node != head) {
        auto* element = reinterpret_cast<Pair_Element_JL*>(node->Value_28);
        if ((element->A_30 == key_a && element->B_40 == key_b) ||
            (element->A_30 == key_b && element->B_40 == key_a)) {
            return element;
        }
        node = Tree_Successor_JL(node);
    }
    return nullptr;
}

// ---- 0x140474740: erase a node from a name-keyed chained map ----
// Hashes the node's name with Name_Hash_Schrage, unlinks the node from its bucket and
// the list, decrements the count, frees the node (Named_Object release, 0x38 bytes)
// and stores the node's first link in the out pointer.
void* Erase_Name_Keyed_Node_JL(void* self, void** out, Node_Name_JL* node) {
    auto* map = static_cast<Hash_Map_JL<Node_Name_JL>*>(self);
    const auto hash = static_cast<std::uint64_t>(
        Name_Hash_Schrage(reinterpret_cast<std::uintptr_t>(self), reinterpret_cast<const std::string*>(node->Key_10)));
    Bucket_JL<Node_Name_JL>* bucket = map->Buckets_18 + static_cast<std::int64_t>(hash & map->Mask_30);
    if (bucket->Last_08 == node) {
        if (bucket->First_00 == node) {
            bucket->First_00 = map->End_08;
            bucket->Last_08 = map->End_08;
        } else {
            bucket->Last_08 = node->Link_08;
        }
    } else if (bucket->First_00 == node) {
        bucket->First_00 = node->Link_00;
    }
    Node_Name_JL* previous = node->Link_00;
    --map->Size_10;
    node->Link_08->Link_00 = previous;
    previous->Link_08 = node->Link_08;
    leaf::Free_Named_Object_IZ_Entry(&map->End_08, node);
    *out = previous;
    return out;
}

// ---- 0x140477b70: find a 32-bit signed key, return its dword value (0 when absent) ----
// Same bucket walk as the float lookup, with a signed key compare on +0x10 and the
// value dword at +0x14.
std::uint32_t Find_I32_Value_By_Key_JL(void* self, std::uint32_t key) {
    auto* owner = static_cast<Int_Map_Owner_JL*>(self);
    Hash_Window_JL<Node_I32_JL>* window = &owner->Window_10;
    const auto wanted = static_cast<std::int32_t>(key);
    Node_I32_JL* sentinel = window->End_00;
    Bucket_JL<Node_I32_JL>* bucket = window->Buckets_10 + Bucket_Slot_JL(key, window->Mask_28);
    Node_I32_JL* node = bucket->Last_08;
    if (node == sentinel) return 0;
    std::int32_t node_key = node->Key_10;
    if (wanted < node_key) {
        do {
            if (node == bucket->First_00) return 0;
            node = node->Link_08;
        } while (wanted < node->Key_10);
        node_key = node->Key_10;
    }
    if (node_key >= wanted) {
        if (node == nullptr) node = sentinel;
        if (node != sentinel) return node->Value_14;
    }
    return 0;
}

// ---- 0x1404ad8e0: reset a map pair and free its 0x40-byte header ----
// The first tree is cleared and its header reset (twice, as the original does), the
// fields at +0x20 and +0x28 are zeroed, the tree is cleared once more, and the header
// node is freed with the game's sized delete.
void Reset_Map_Pair_JL(void* self) {
    auto* owner = static_cast<Map_Pair_Owner_JL*>(self);
    owner->Field_00 = 0;
    owner->Field_04 = -1;
    owner->Field_08 = 0;
    owner->Field_0c = -1;
    for (int pass = 0; pass < 2; ++pass) {
        Tree_Node_JL* head = owner->Head_10;
        engine::modifiers::Erase_Modifier_Tree(&owner->Head_10, &owner->Head_10,
                                                     reinterpret_cast<statics::TreeNodeLayout*>(head->Parent_08));
        head = owner->Head_10;
        head->Parent_08 = head;
        head->Left_00 = head;
        head->Right_10 = head;
        owner->Size_18 = 0;
    }
    owner->Field_20 = 0;
    owner->Field_28 = 0;
    Tree_Node_JL* head = owner->Head_10;
    engine::modifiers::Erase_Modifier_Tree(&owner->Head_10, &owner->Head_10,
                                                 reinterpret_cast<statics::TreeNodeLayout*>(head->Parent_08));
    game_stl::Game_Delete(owner->Head_10, 0x40);
}

}  // namespace leaf

REIMPL_REPLACE(0x1402862b0, leaf::Erase_Pointer_Or_Clear_Slot_JL);
REIMPL_REPLACE(0x1402a8ee0, leaf::Nearest_Group_Object_JL);
REIMPL_REPLACE(0x1402aba70, leaf::Rounded_Group_Float_Sum_JL);
REIMPL_REPLACE(0x1402c7170, leaf::Linear_Interpolator_Destroy_JL);
REIMPL_REPLACE(0x1402c7e40, leaf::Find_Float_By_Key64_JL);
REIMPL_REPLACE(0x1402c7ef0, leaf::Find_Float_By_Key64_Second_JL);
REIMPL_REPLACE(0x1402c8210, leaf::Thread_Epoch_Slot_JL);
REIMPL_REPLACE(0x1402d3c10, leaf::Find_Node_By_Key32_JL);
REIMPL_REPLACE(0x1402ff240, leaf::Erase_Element_By_Key_JL);
REIMPL_REPLACE(0x140322b40, leaf::Tidy_Two_Game_Strings_JL);
REIMPL_REPLACE(0x140327b10, leaf::Log_Format_JL);
REIMPL_REPLACE(0x140331b70, leaf::Owner_Id_Or_First_Flagged_JL);
REIMPL_REPLACE(0x140373530, leaf::Find_Index_By_Record_Key_JL);
REIMPL_REPLACE(0x1403a5920, leaf::Erase_Matching_Records_JL);
REIMPL_REPLACE(0x1403ef160, leaf::Construct_Hash_Map_U32_JL);
REIMPL_REPLACE(0x1403f28e0, leaf::Bucket_Count_For_Size_JL);
REIMPL_REPLACE(0x14040d040, leaf::Copy_Construct_Pointer_Vector_JL);
REIMPL_REPLACE(0x140438750, leaf::Move_Triples_Then_Free_JL);
REIMPL_REPLACE(0x14043e920, leaf::Reset_Triple_Vector_JL);
REIMPL_REPLACE(0x140471470, leaf::Find_Pair_Element_In_Tree_JL);
REIMPL_REPLACE(0x140474740, leaf::Erase_Name_Keyed_Node_JL);
REIMPL_REPLACE(0x140477b70, leaf::Find_I32_Value_By_Key_JL);
REIMPL_REPLACE(0x1404ad8e0, leaf::Reset_Map_Pair_JL);

namespace leaf {void* Erase_Named_Timestamp_Node_JL(void* map,void** out,void* node){return Erase_Name_Keyed_Node_JL(map,out,static_cast<Node_Name_JL*>(node));}}
