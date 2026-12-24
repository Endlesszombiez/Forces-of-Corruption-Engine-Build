#include "game/modes/land_search.hpp"
#include "game/modes/terrain_grid.hpp"
#include "game/config/game_constants.hpp"
#include "game/simulation/random_state.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/modes/manager.hpp"
#include "game/chunk/micro_chunk_field.hpp"
// Leaf group ju: never-assigned routines whose direct callees are all recovered.
// Original names are unknown for all of them; the names here describe the behaviour.
// REPORT.txt lists the addresses that were skipped and why.

#include "core/hook.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_cq/leaf_api_cq.hpp"
#include "game/leaf/leaf_cx/leaf_api_cx.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/leaf/leaf_jm/leaf_api_jm.hpp"
#include "game/leaf/leaf_ju/leaf_api_ju.hpp"
#include "game/statics/msvc_stl.hpp"

#include <cstddef>
#include <cstdint>
#include <cstring>

// Ranked selectors of leaf_hb.cpp (global functions, not in its anonymous namespace).
void* Select_Minimum_Ranked_Object_HB(void* self, std::int32_t* rank, std::int32_t* priority);  // 0x1404ed640
void* Select_Maximum_Ranked_Object_HB(void* self, std::int32_t* rank, std::int32_t* priority);  // 0x1404ed740

namespace {

// ---- Heap steps of std::_Sort_unchecked over pointers ordered by distance --------
// The heap routines of the sort instantiations (0x140298b70 / 0x1402996e0 for the 3D
// objects, 0x1403c5020 / 0x1403c5950 for the 2D objects) keep the pointer with the
// largest distance at the root. Distance is squared, from the centre in the original
// operation order: (dx*dx + dy*dy) + dz*dz for 3D, and (dx*dx + dy*dy) + (0 - z)^2 for
// the 2D sort, where the centre's z enters every comparison as a constant.

struct Heap_Object_3D {
    std::uint8_t Unknown_00[0x78];
    float X_78;
    float Y_7c;
    float Z_80;
};
static_assert(offsetof(Heap_Object_3D, Z_80) == 0x80);

struct Heap_Object_2D {
    std::uint8_t Unknown_00[0x08];
    float X_08;
    float Y_0c;
};
static_assert(offsetof(Heap_Object_2D, Y_0c) == 0x0c);

float Squared_Distance_3D(const void* element, const float* centre) {
    const auto* object = static_cast<const Heap_Object_3D*>(element);
    const float dx = object->X_78 - centre[0];
    const float dy = object->Y_7c - centre[1];
    const float dz = object->Z_80 - centre[2];
    return dx * dx + dy * dy + dz * dz;
}

float Squared_Distance_2D(const void* element, const float* centre) {
    const auto* object = static_cast<const Heap_Object_2D*>(element);
    const float dx = object->X_08 - centre[0];
    const float dy = object->Y_0c - centre[1];
    const float negated_z = 0.0f - centre[2];
    return dx * dx + dy * dy + negated_z * negated_z;
}

// Child a hole moves up from (2 * hole + 1 or 2 * hole + 2). A null right child picks
// the left one; a null left child (with a non-null right one) picks the right one;
// otherwise the left child is taken when the right one is nearer (the original's
// `seta` / `xor 1` / `inc` chain).
template <typename Distance>
std::ptrdiff_t Heap_Child_Index(void** first, std::ptrdiff_t hole, const Distance& distance) {
    void* const left = first[hole * 2 + 1];
    void* const right = first[hole * 2 + 2];
    std::uint8_t take_left = 0;
    if (right == nullptr) {
        take_left = 1;
    } else if (left != nullptr) {
        take_left = distance(right) < distance(left) ? 1 : 0;
    }
    return hole * 2 + (take_left ^ 1) + 1;
}

// Make-heap pass over [first, last): for each parent from the middle down to the root,
// the value sifts down to a leaf along the chosen children, then back up to its place
// (the original's inlined adjust-heap).
template <typename Distance>
void Make_Heap_By_Distance(void** first, void** last, const Distance& distance) {
    const std::ptrdiff_t count = last - first;
    const std::ptrdiff_t bottom = (count - 1) >> 1;
    std::ptrdiff_t parent = count >> 1;
    if (parent <= 0) return;
    do {
        void* const value = first[parent - 1];
        --parent;
        std::ptrdiff_t hole = parent;
        while (hole < bottom) {
            const std::ptrdiff_t child = Heap_Child_Index(first, hole, distance);
            first[hole] = first[child];
            hole = child;
        }
        if (hole == bottom && (count & 1) == 0) {
            first[hole] = first[count - 1];
            hole = count - 1;
        }
        while (parent < hole) {
            const std::ptrdiff_t up = (hole - 1) >> 1;
            void* const above = first[up];
            // The climb stops at a non-null parent that the value does not beat (a null
            // value always stops it); a null parent slot is moved down, as the original does.
            if (above != nullptr && (value == nullptr || !(distance(value) > distance(above)))) {
                break;
            }
            first[hole] = above;
            hole = up;
        }
        first[hole] = value;
    } while (parent > 0);
}

// Push-heap step: the hole at `start` sifts down to a leaf of the first `length`
// pointers, then the value read through value_slot is pushed back up toward `start`.
template <typename Distance>
void Push_Heap_By_Distance(void** first, std::ptrdiff_t start, std::ptrdiff_t length, void** value_slot,
                           const Distance& distance) {
    const std::ptrdiff_t bottom = (length - 1) >> 1;
    std::ptrdiff_t hole = start;
    while (hole < bottom) {
        const std::ptrdiff_t child = Heap_Child_Index(first, hole, distance);
        first[hole] = first[child];
        hole = child;
    }
    if (hole == bottom && (length & 1) == 0) {
        first[hole] = first[length - 1];
        hole = length - 1;
    }
    if (start < hole) {
        do {
            void* const value = *value_slot;
            const std::ptrdiff_t up = (hole - 1) >> 1;
            void* const above = first[up];
            if (above != nullptr && (value == nullptr || !(distance(value) > distance(above)))) {
                first[hole] = value;
                return;
            }
            first[hole] = above;
            hole = up;
        } while (start < hole);
        first[hole] = *value_slot;
    } else {
        first[hole] = *value_slot;
    }
}

}  // namespace

// 0x140298b70: make-heap pass of the 3D distance sort (centre: three floats).
void Make_Heap_By_Centre_Distance_3D(void** first, void** last, const float* centre) {
    Make_Heap_By_Distance(first, last, [centre](const void* element) {
        return Squared_Distance_3D(element, centre);
    });
}

// 0x1402996e0: push-heap step of the 3D distance sort (value_slot holds the saved element).
void Push_Heap_By_Centre_Distance_3D(void** first, std::ptrdiff_t start, std::ptrdiff_t length,
                                     void** value_slot, const float* centre) {
    Push_Heap_By_Distance(first, start, length, value_slot, [centre](const void* element) {
        return Squared_Distance_3D(element, centre);
    });
}

// 0x1403c5020: make-heap pass of the 2D distance sort.
void Make_Heap_By_Centre_Distance_2D(void** first, void** last, const float* centre) {
    Make_Heap_By_Distance(first, last, [centre](const void* element) {
        return Squared_Distance_2D(element, centre);
    });
}

// 0x1403c5950: push-heap step of the 2D distance sort.
void Push_Heap_By_Centre_Distance_2D(void** first, std::ptrdiff_t start, std::ptrdiff_t length,
                                     void** value_slot, const float* centre) {
    Push_Heap_By_Distance(first, start, length, value_slot, [centre](const void* element) {
        return Squared_Distance_2D(element, centre);
    });
}

REIMPL_REPLACE(0x140298b70, Make_Heap_By_Centre_Distance_3D);
REIMPL_REPLACE(0x1402996e0, Push_Heap_By_Centre_Distance_3D);
REIMPL_REPLACE(0x1403c5020, Make_Heap_By_Centre_Distance_2D);
REIMPL_REPLACE(0x1403c5950, Push_Heap_By_Centre_Distance_2D);

// ---- Id-keyed value copy (0x1404252a0) -------------------------------------------
// Two identity maps keyed by an object's id at +0x50, bucketed with the Schrage hash
// of Find_Object_By_Id (collision/object_lookup.cpp). A bucket is a range [First, Last]
// of nodes in ascending key order, searched from Last toward First. The node whose key
// equals the id gives its 12-byte value to the sub-record at +0xa8 of the object: map A
// fills +0x114, map B fills +0x120.
struct Id_Node {
    Id_Node* Higher_Key;  // +0x00 (next node, larger key)
    Id_Node* Lower_Key;   // +0x08 (previous node, smaller key)
    std::int32_t Key;     // +0x10
    float Value[3];       // +0x14
};
static_assert(offsetof(Id_Node, Key) == 0x10);
static_assert(offsetof(Id_Node, Value) == 0x14);

struct Id_Bucket {
    Id_Node* First;  // +0x00
    Id_Node* Last;   // +0x08
};
static_assert(sizeof(Id_Bucket) == 0x10);

struct Mapped_Object;

// Owner of the two maps (the first qword is the object vector's begin, end at +0x08).
struct Id_Map_Owner {
    Mapped_Object** Objects_First;   // +0x00
    Mapped_Object** Objects_End;     // +0x08
    std::uint8_t Unknown_10[0xf8];
    Id_Node* Sentinel_A;             // +0x108
    std::uint8_t Unknown_110[0x08];
    Id_Bucket* Buckets_A;            // +0x118
    std::uint8_t Unknown_120[0x10];
    std::uint64_t Mask_A;            // +0x130
    std::uint8_t Unknown_138[0x10];
    Id_Node* Sentinel_B;             // +0x148
    std::uint8_t Unknown_150[0x08];
    Id_Bucket* Buckets_B;            // +0x158
    std::uint8_t Unknown_160[0x10];
    std::uint64_t Mask_B;            // +0x170
};
static_assert(offsetof(Id_Map_Owner, Sentinel_A) == 0x108);
static_assert(offsetof(Id_Map_Owner, Buckets_A) == 0x118);
static_assert(offsetof(Id_Map_Owner, Mask_A) == 0x130);
static_assert(offsetof(Id_Map_Owner, Sentinel_B) == 0x148);
static_assert(offsetof(Id_Map_Owner, Buckets_B) == 0x158);
static_assert(offsetof(Id_Map_Owner, Mask_B) == 0x170);

// Mapped object: id at +0x50, sub-record pointer at +0xa8.
struct Mapped_Sub {
    std::uint8_t Unknown_00[0x114];
    float Value_A[3];  // +0x114
    float Value_B[3];  // +0x120
};
static_assert(offsetof(Mapped_Sub, Value_B) == 0x120);

struct Mapped_Object {
    std::uint8_t Unknown_00[0x50];
    std::uint32_t Id_50;
    std::uint8_t Unknown_54[0x54];
    Mapped_Sub* Sub_a8;
};
static_assert(offsetof(Mapped_Object, Id_50) == 0x50);
static_assert(offsetof(Mapped_Object, Sub_a8) == 0xa8);

// Schrage hash of an id, as in Find_Object_By_Id: the sign-cleared (id ^ 0xdeadbeef)
// split by 0x1f31d, folded with 0x41a7 and -0xb14 in 32-bit arithmetic.
static std::int64_t Id_Hash_Slot(std::uint32_t id) {
    const std::uint32_t masked = (id ^ 0xdeadbeefu) & 0x7fffffffu;
    const std::uint32_t folded = (masked % 0x1f31du) * 0x41a7u + (masked / 0x1f31du) * 0xfffff4ecu;
    const auto hashed = static_cast<std::int32_t>(folded);
    return hashed >= 0 ? static_cast<std::int64_t>(hashed) : static_cast<std::int64_t>(hashed) + 0x7fffffff;
}

// The node whose key equals id, or null. A key above id is walked down toward First
// (stopping at First without a match); the final key must be equal to match.
static Id_Node* Find_Exact_Id_Node(const Id_Bucket* buckets, std::uint64_t mask, const Id_Node* sentinel,
                            std::uint32_t id) {
    const Id_Bucket* bucket = &buckets[static_cast<std::uint64_t>(Id_Hash_Slot(id)) & mask];
    Id_Node* node = bucket->Last;
    if (node == sentinel) return nullptr;
    const auto target = static_cast<std::int32_t>(id);
    if (target < node->Key) {
        do {
            if (node == bucket->First) return nullptr;
            node = node->Lower_Key;
        } while (target < node->Key);
    }
    return node->Key == target ? node : nullptr;
}

// Copies the matched values into every object's sub-record (both maps are searched for
// each object that has a sub-record; the object list is walked with its 32-bit count).
void Copy_Id_Values_To_Sub_Records(Id_Map_Owner* owner) {
    const auto count = static_cast<std::uint32_t>(owner->Objects_End - owner->Objects_First);
    for (std::uint32_t index = 0; index < count; ++index) {
        Mapped_Object* const object = owner->Objects_First[index];
        if (object == nullptr || object->Sub_a8 == nullptr) continue;
        Mapped_Sub* const sub = object->Sub_a8;
        if (const Id_Node* node = Find_Exact_Id_Node(owner->Buckets_A, owner->Mask_A, owner->Sentinel_A,
                                                     object->Id_50)) {
            std::memcpy(sub->Value_A, node->Value, sizeof sub->Value_A);
        }
        if (const Id_Node* node = Find_Exact_Id_Node(owner->Buckets_B, owner->Mask_B, owner->Sentinel_B,
                                                     object->Id_50)) {
            std::memcpy(sub->Value_B, node->Value, sizeof sub->Value_B);
        }
    }
}

// ---- Minimum over flagged elements (0x140431950) ---------------------------------
// Elements carry a list of children at +0xc0 and a sub-record at +0x298 with an enable
// byte at +0x24 and a float at +0x648. The sub-record of an element with flag -1 (+0x336)
// is considered directly; otherwise each child's sub-record is considered, unless the
// element is in the exclusion list. -1.0 marks "no value yet".
struct Minimum_Sub {
    std::uint8_t Unknown_00[0x24];
    std::int8_t Enabled_24;  // 1 when the sub-record takes part
    std::uint8_t Unknown_25[0x648 - 0x25];
    float Value_648;
};
static_assert(offsetof(Minimum_Sub, Value_648) == 0x648);

struct Minimum_Element_List;

struct Minimum_Element {
    std::uint8_t Unknown_00[0xc0];
    Minimum_Element_List* Children_c0;
    std::uint8_t Unknown_c8[0x298 - 0xc8];
    Minimum_Sub* Sub_298;
    std::uint8_t Unknown_2a0[0x336 - 0x2a0];
    std::int8_t Flag_336;  // -1 for a direct contribution
};
static_assert(offsetof(Minimum_Element, Sub_298) == 0x298);
static_assert(offsetof(Minimum_Element, Flag_336) == 0x336);

struct Minimum_Element_List {
    std::uint8_t Unknown_00[0x10];
    Minimum_Element** Items_10;
    std::int32_t Count_18;
};
static_assert(offsetof(Minimum_Element_List, Count_18) == 0x18);

// Node of the exclusion list: the element pointer at +0x10.
struct Excluded_Node {
    Excluded_Node* Next;
    std::uint8_t Unknown_08[0x8];
    const Minimum_Element* Element_10;
};
static_assert(offsetof(Excluded_Node, Element_10) == 0x10);

static void Consider_Minimum(const Minimum_Sub* sub, float* best) {
    if (sub->Enabled_24 != 1) return;
    const float value = sub->Value_648;
    // Replaces the best value when it is still unset, or when the new value is below it
    // (the original's `value <= best && best != value`; NaN never replaces).
    if (*best == -1.0f || (value <= *best && *best != value)) *best = value;
}

static bool Is_Excluded(const game_stl::List* excluded, const Minimum_Element* element) {
    const game_stl::ListNode* const head = excluded->Head;
    for (const auto* node = reinterpret_cast<const Excluded_Node*>(head->Next);
         reinterpret_cast<const game_stl::ListNode*>(node) != head; node = node->Next) {
        if (node->Element_10 == element) return true;
    }
    return false;
}

// Owner whose element list sits at +0xc0. (The first argument is unused by the original.)
struct Minimum_Owner {
    std::uint8_t Unknown_00[0xc0];
    Minimum_Element_List* Elements_c0;
};
static_assert(offsetof(Minimum_Owner, Elements_c0) == 0xc0);

float Minimum_Flagged_Sub_Value(std::uintptr_t, const Minimum_Owner* owner, const game_stl::List* excluded) {
    const Minimum_Element_List* const elements = owner->Elements_c0;
    if (elements->Count_18 < 1) return 0.0f;
    float best = -1.0f;
    for (std::int32_t index = 0; index < elements->Count_18; ++index) {
        const Minimum_Element* const element = elements->Items_10[index];
        if (element->Flag_336 == -1) {
            Consider_Minimum(element->Sub_298, &best);
            continue;
        }
        if (excluded->Size != 0 && Is_Excluded(excluded, element)) continue;
        const Minimum_Element_List* const children = element->Children_c0;
        for (std::int32_t child = 0; child < children->Count_18; ++child) {
            Consider_Minimum(children->Items_10[child]->Sub_298, &best);
        }
    }
    return best != -1.0f ? best : 0.0f;
}

REIMPL_REPLACE(0x1404252a0, Copy_Id_Values_To_Sub_Records);
REIMPL_REPLACE(0x140431950, Minimum_Flagged_Sub_Value);

// ---- Screen clip rectangle (0x14067a0d0) -----------------------------------------
// Global rectangle {x, y, w, h} (int32) at 0x140b3a190. Flag 0 grows it by twice the
// margin at 0x140b16cb8 (x and y move back by one margin). Otherwise the rectangle is
// the projected bounds of two float ranges, widened by the margin (plus 2 when the
// owner's sub-record mode at +0x169c is 9), clamped against the window at 0x140b36b90/94.
struct Clip_Mode_Sub {
    std::uint8_t Unknown_00[0x169c];
    std::int32_t Mode_169c;
};
static_assert(offsetof(Clip_Mode_Sub, Mode_169c) == 0x169c);

struct Clip_Mode_Owner {
    std::uint8_t Unknown_00[0x298];
    Clip_Mode_Sub* Sub_298;
};
static_assert(offsetof(Clip_Mode_Owner, Sub_298) == 0x298);

void Update_Screen_Clip_Rect(std::uintptr_t, std::uint8_t refine) {
    std::int32_t* const rect = engine::pathfinding::Search().Bounds;  // x, y, w, h
    const std::int32_t margin = *engine::config::Game_Constants_Field<std::int32_t,0x14b8>();
    if (refine == 0) {
        rect[0] -= margin;
        rect[1] -= margin;
        const std::int32_t height = rect[3];
        rect[2] += margin * 2;
        rect[3] = height + margin * 2;
        return;
    }

    const Clip_Mode_Owner* const owner = static_cast<Clip_Mode_Owner*>(engine::pathfinding::Query().Object);
    const std::int32_t mode = owner->Sub_298->Mode_169c;
    const std::int32_t margin_total = margin + engine::pathfinding::Query().Margin + (mode == 9 ? 2 : 0);

    // Float ranges divided by the two scales (truncated toward zero, as cvttss2si).
    const float scale_x = engine::modes::Terrain_Grid().Cell_Width;
    const float scale_y = engine::modes::Terrain_Grid().Cell_Height;
    const float base_x = engine::modes::Terrain_Grid().Offset_X;
    const float base_y = engine::modes::Terrain_Grid().Offset_Y;
    const auto x_a = static_cast<std::int32_t>((base_x + engine::pathfinding::Query().Start[0]) / scale_x);
    const auto x_b = static_cast<std::int32_t>((base_x + engine::pathfinding::Query().End[0]) / scale_x);
    const auto y_a = static_cast<std::int32_t>((base_y + engine::pathfinding::Query().Start[1]) / scale_y);
    const auto y_b = static_cast<std::int32_t>((base_y + engine::pathfinding::Query().End[1]) / scale_y);

    // Min and max of each pair, widened by the margin.
    std::int32_t left = (x_b < x_a ? x_b : x_a) - margin_total;
    std::int32_t right = (x_a < x_b ? x_b : x_a) + margin_total;
    std::int32_t top = (y_b < y_a ? y_b : y_a) - margin_total;
    std::int32_t bottom = (y_a < y_b ? y_b : y_a) + margin_total;

    // The aspect ratio decides which side grows (NaN takes the first branch, as the
    // original's `jbe` on comiss does).
    std::int32_t adjust = margin_total;
    bool grow_bottom = true;
    const float ratio = static_cast<float>(right - left) / static_cast<float>(bottom - top);
    if (!(ratio > 1.5f)) {
        if (!(static_cast<double>(ratio) < 1.0 / 1.5)) {
            grow_bottom = false;
        } else {
            adjust = static_cast<std::int32_t>(1.0f / ratio - 0.5f);
            left -= adjust;
        }
    } else {
        adjust = static_cast<std::int32_t>(ratio - 0.5f);
        top -= adjust;
    }
    if (grow_bottom) bottom += adjust;

    if (right - left > 0 && bottom - top > 0 && engine::modes::Terrain_Grid().Width > 0 &&
        engine::modes::Terrain_Grid().Height > 0) {
        const std::int32_t window_w = engine::modes::Terrain_Grid().Width;
        const std::int32_t window_h = engine::modes::Terrain_Grid().Height;
        const std::int32_t x0 = left > 0 ? left : 0;
        const std::int32_t x1 = right < window_w ? right : window_w;
        const std::int32_t y0 = top > 0 ? top : 0;
        const std::int32_t y1 = bottom < window_h ? bottom : window_h;
        if (x0 < x1 && y0 < y1) {
            rect[0] = x0;
            rect[1] = y0;
            rect[2] = x1 - x0;
            rect[3] = y1 - y0;
            return;
        }
    }
    rect[0] = 0;
    rect[1] = 0;
    rect[2] = 0;
    rect[3] = 0;
}

// ---- Feed the codes of one key into a table (0x1406a5120) ------------------------
// The owner holds an int32 list at +0x28..+0x30 and a key at +0x40. The table of the
// global at 0x140b15418 is looked up by the key; every list entry is recorded into it.
struct Code_Feed_Owner {
    std::uint8_t Unknown_00[0x28];
    const std::int32_t* First_28;
    const std::int32_t* Last_30;
    std::uint8_t Unknown_38[0x8];
    std::int32_t Key_40;
};
static_assert(offsetof(Code_Feed_Owner, Key_40) == 0x40);

void Feed_Index_Codes(Code_Feed_Owner* owner) {
    void* const table = leaf::Indexed_Element_Or_Null_Entry(*engine::modes::Manager_Field<void*,0x38>(), owner->Key_40);
    if (table == nullptr) return;
    for (std::int32_t index = 0; index < static_cast<std::int32_t>(owner->Last_30 - owner->First_28); ++index) {
        leaf::Record_Index_Code_JM(table, owner->First_28[index]);
    }
}

REIMPL_REPLACE(0x14067a0d0, Update_Screen_Clip_Rect);
REIMPL_REPLACE(0x1406a5120, Feed_Index_Codes);

// ---- Erase a range of keyed nodes (0x140289320) -----------------------------------
// Hash map of 0x38-byte nodes: next/previous links at +0x00/+0x08, a dword key at +0x10
// (hashed with Id_Hash_Slot), and a 0x28-byte tree object at +0x10 that is tidied before
// the node is freed. Erases [first, last) and returns last; buckets are fixed up as the
// original does (a bucket whose range is erased entirely becomes empty, and a bucket
// that starts at first takes the remaining node as its first).
struct Keyed_Node {
    Keyed_Node* Next;  // +0x00
    Keyed_Node* Prev;  // +0x08
    std::uint32_t Key_10;
    std::uint8_t Unknown_14[0x24];
};
static_assert(sizeof(Keyed_Node) == 0x38);
static_assert(offsetof(Keyed_Node, Key_10) == 0x10);

struct Keyed_Bucket {
    Keyed_Node* First;
    Keyed_Node* Last;
};

struct Keyed_Map {
    std::uint8_t Unknown_00[0x08];
    Keyed_Node* Head_08;     // +0x08 sentinel
    std::int64_t Count_10;   // +0x10
    Keyed_Bucket* Buckets_18;  // +0x18
    std::uint8_t Unknown_20[0x10];
    std::uint64_t Mask_30;   // +0x30
};
static_assert(offsetof(Keyed_Map, Head_08) == 0x08);
static_assert(offsetof(Keyed_Map, Count_10) == 0x10);
static_assert(offsetof(Keyed_Map, Buckets_18) == 0x18);
static_assert(offsetof(Keyed_Map, Mask_30) == 0x30);

static Keyed_Bucket* Keyed_Bucket_Of(Keyed_Map* map, const Keyed_Node* node) {
    return &map->Buckets_18[static_cast<std::uint64_t>(Id_Hash_Slot(node->Key_10)) & map->Mask_30];
}

// Destroys one node: its tree object, then the node itself (0x38 bytes), then the count.
static void Destroy_Keyed_Node(Keyed_Map* map, Keyed_Node* node) {
    leaf::Tidy_Tree_Map_JK(&node->Key_10);
    game_stl::Game_Delete(node, 0x38);
    map->Count_10 -= 1;
}

Keyed_Node* Erase_Keyed_Node_Range(Keyed_Map* map, Keyed_Node* first, Keyed_Node* last) {
    if (first == last) return last;
    Keyed_Node* const head = map->Head_08;
    Keyed_Node* const before = first->Prev;
    Keyed_Bucket* bucket = Keyed_Bucket_Of(map, first);
    Keyed_Node* const bucket_first = bucket->First;
    Keyed_Node* bucket_last = bucket->Last;
    Keyed_Node* node = first;
    Keyed_Node* next = nullptr;
    for (;;) {
        next = node->Next;
        Destroy_Keyed_Node(map, node);
        if (node == bucket_last) {
            Keyed_Node* new_last = before;
            if (bucket_first == first) {
                bucket->First = head;
                new_last = head;
            }
            bucket->Last = new_last;
            while (next != last) {
                // The rest of the range lies in later buckets: each one is cleared, or its
                // first node becomes the end of the range when the range stops inside it.
                bucket = Keyed_Bucket_Of(map, next);
                bucket_last = bucket->Last;
                Keyed_Node* inner = next;
                for (;;) {
                    next = inner->Next;
                    Destroy_Keyed_Node(map, inner);
                    if (inner == bucket_last) break;
                    inner = next;
                    if (next == last) {
                        bucket->First = next;
                        goto unlink_range;
                    }
                }
                bucket->First = head;
                bucket->Last = head;
            }
            goto unlink_range;
        }
        node = next;
        if (next == last) break;
    }
    if (bucket_first == first) bucket->First = next;
unlink_range:
    before->Next = next;
    next->Prev = before;
    return last;
}

REIMPL_REPLACE(0x140289320, Erase_Keyed_Node_Range);

// ---- Object id list test (0x140504ed0) --------------------------------------------
// The owner's id map (sentinel +0x80, buckets +0x90, mask +0xa8) is searched for the
// object's id at +0x50, as in Copy_Id_Values_To_Sub_Records. The node found holds an
// int list at +0x18..+0x20; each id is resolved through leaf::Find_Int_Keyed_Value_JM and
// the object found is tested with leaf::Qword_List_Contains_Entry against the target.
struct Ids_Node {
    std::uint8_t Unknown_00[0x8];
    Ids_Node* Lower_08;                  // +0x08 (previous node, smaller key)
    std::int32_t Key_10;
    std::uint8_t Unknown_14[0x4];
    const std::int32_t* Ids_First_18;
    const std::int32_t* Ids_End_20;
};
static_assert(offsetof(Ids_Node, Key_10) == 0x10);
static_assert(offsetof(Ids_Node, Ids_First_18) == 0x18);
static_assert(offsetof(Ids_Node, Ids_End_20) == 0x20);

struct Ids_Bucket {
    Ids_Node* First;
    Ids_Node* Last;
};

struct Ids_Map_Owner {
    std::uint8_t Unknown_00[0x80];
    Ids_Node* Sentinel_80;
    std::uint8_t Unknown_88[0x8];
    Ids_Bucket* Buckets_90;
    std::uint8_t Unknown_98[0x10];
    std::uint64_t Mask_a8;
};
static_assert(offsetof(Ids_Map_Owner, Sentinel_80) == 0x80);
static_assert(offsetof(Ids_Map_Owner, Buckets_90) == 0x90);
static_assert(offsetof(Ids_Map_Owner, Mask_a8) == 0xa8);

bool Object_Id_List_Contains_Target(Ids_Map_Owner* owner, const Mapped_Object* object, const void* target) {
    if (object == nullptr || target == nullptr) return false;
    const std::uint32_t id = object->Id_50;
    Ids_Node* const sentinel = owner->Sentinel_80;
    const Ids_Bucket* const bucket =
        &owner->Buckets_90[static_cast<std::uint64_t>(Id_Hash_Slot(id)) & owner->Mask_a8];
    Ids_Node* node = bucket->Last;
    if (node == sentinel) return false;
    const auto target_key = static_cast<std::int32_t>(id);
    if (target_key < node->Key_10) {
        do {
            if (node == bucket->First) return false;
            node = node->Lower_08;
        } while (target_key < node->Key_10);
    }
    if (node->Key_10 != target_key) return false;

    const auto count = static_cast<std::uint64_t>(node->Ids_End_20 - node->Ids_First_18);
    for (std::uint64_t index = 0; index < count; ++index) {
        void* const found = leaf::Find_Int_Keyed_Value_JM(owner, static_cast<std::uint32_t>(node->Ids_First_18[index]));
        if (found != nullptr &&
            leaf::Qword_List_Contains_Entry(found, static_cast<std::uint64_t>(reinterpret_cast<std::uintptr_t>(target)))) {
            return true;
        }
    }
    return false;
}

REIMPL_REPLACE(0x140504ed0, Object_Id_List_Contains_Target);

// ---- Best ranked object of a list (0x1404327c0 minimum, 0x140432a30 maximum) ----------
// The owner's list at +0xc0 holds elements with a sub-record at +0x298 (mask at +0x1648,
// priority at +0x1660). Each element whose mask is set is tested with the mask-hit search
// on the global at 0x140b15800; with mode 1 its two object lists (+0xc8 and +0xf8) are
// searched through the ranked selectors too. The best candidate by rank (then priority)
// is returned; its rank and priority are stored only when something was found.
// Minimum and maximum share the body: Ranked_Better picks the comparison direction.
struct Ranked_Sub {
    std::uint8_t Unknown_00[0x1648];
    std::uint64_t Mask_1648;
    std::uint8_t Unknown_1650[0x1660 - 0x1650];
    std::int32_t Priority_1660;
};
static_assert(offsetof(Ranked_Sub, Mask_1648) == 0x1648);
static_assert(offsetof(Ranked_Sub, Priority_1660) == 0x1660);

struct Ranked_Element {
    std::uint8_t Unknown_00[0xc8];
    void* Object_c8;
    std::uint8_t Unknown_d0[0xf8 - 0xd0];
    void* Object_f8;
    std::uint8_t Unknown_100[0x298 - 0x100];
    Ranked_Sub* Sub_298;
};
static_assert(offsetof(Ranked_Element, Object_c8) == 0xc8);
static_assert(offsetof(Ranked_Element, Object_f8) == 0xf8);
static_assert(offsetof(Ranked_Element, Sub_298) == 0x298);

struct Ranked_List {
    std::uint8_t Unknown_00[0x10];
    Ranked_Element** Items_10;
    std::int32_t Count_18;
};
static_assert(offsetof(Ranked_List, Count_18) == 0x18);

struct Ranked_Owner {
    std::uint8_t Unknown_00[0xc0];
    Ranked_List* List_c0;
};
static_assert(offsetof(Ranked_Owner, List_c0) == 0xc0);

// Best candidate so far: rank and priority (-1 is unset) and the object.
struct Ranked_Best {
    std::int32_t Rank;
    std::int32_t Priority;
    void* Object;
};

// Minimum: candidate < current; maximum: current < candidate.
template <bool Maximum>
bool Ranked_Better(std::int32_t candidate, std::int32_t current) {
    return Maximum ? current < candidate : candidate < current;
}

// The mask-hit search over the global object at 0x140b15800 (first or last hit).
template <bool Maximum>
std::int32_t Ranked_Mask_Hit(std::uint64_t mask) {
    void* const self = engine::config::Game_Constants_Field<void,0x0>();
    return Maximum ? leaf::Find_Last_Mask_Hit(self, mask) : leaf::Find_First_Mask_Hit(self, mask);
}

void* Ranked_Select_HB(bool maximum, void* self, std::int32_t* rank, std::int32_t* priority) {
    return maximum ? Select_Maximum_Ranked_Object_HB(self, rank, priority)
                   : Select_Minimum_Ranked_Object_HB(self, rank, priority);
}

void* Ranked_Select_CQ(bool maximum, void* self, std::int32_t* rank, std::int32_t* priority) {
    return maximum ? leaf::Select_Maximum_Ranked_Object_CQ(self, rank, priority)
                   : leaf::Select_Minimum_Ranked_Object_CQ(self, rank, priority);
}

// A mask hit of the element itself: rank is the hit index (negative means no hit).
template <bool Maximum>
void Consider_Mask_Hit(std::int32_t rank, std::int32_t priority, void* element, Ranked_Best* best) {
    if (rank < 0) return;
    bool take = false;
    if (best->Rank == -1 || Ranked_Better<Maximum>(rank, best->Rank)) {
        take = true;
    } else {
        rank = best->Rank;
        take = best->Priority == -1 || Ranked_Better<Maximum>(priority, best->Priority);
    }
    if (take) {
        best->Rank = rank;
        best->Object = element;
        best->Priority = priority;
    }
}

// A candidate returned by one of the object selectors (null means none).
template <bool Maximum>
void Consider_Selected(std::int32_t rank, std::int32_t priority, void* found, Ranked_Best* best) {
    if (found == nullptr) return;
    std::int32_t new_rank = best->Rank;
    bool take = false;
    if (best->Rank == -1 || Ranked_Better<Maximum>(rank, best->Rank)) {
        new_rank = rank;
        take = true;
    } else {
        take = best->Priority == -1 || Ranked_Better<Maximum>(priority, best->Priority);
    }
    if (take) {
        best->Rank = new_rank;
        best->Object = found;
        best->Priority = priority;
    }
}

template <bool Maximum>
void* Select_Best_Ranked_Object(Ranked_Owner* owner, std::int32_t* rank_out, std::int32_t* priority_out,
                                bool with_objects) {
    *rank_out = -1;
    *priority_out = -1;
    const std::int32_t count = owner->List_c0->Count_18;
    if (count == 0) return nullptr;
    Ranked_Best best{-1, -1, nullptr};
    for (std::int32_t index = 0; index < count; ++index) {
        const Ranked_List* const list = owner->List_c0;
        Ranked_Element* const element = static_cast<std::uint32_t>(index) < static_cast<std::uint32_t>(list->Count_18)
                                            ? list->Items_10[index]
                                            : nullptr;
        Ranked_Sub* const sub = element->Sub_298;
        if (sub->Mask_1648 != 0) {
            const std::int32_t priority = sub->Priority_1660;
            const std::int32_t hit = Ranked_Mask_Hit<Maximum>(sub->Mask_1648);
            Consider_Mask_Hit<Maximum>(hit, priority, element, &best);
        }
        if (with_objects) {
            if (element->Object_c8 != nullptr) {
                std::int32_t rank = -1;
                std::int32_t priority = -1;
                void* const found = Ranked_Select_HB(Maximum, element->Object_c8, &rank, &priority);
                Consider_Selected<Maximum>(rank, priority, found, &best);
            }
            if (element->Object_f8 != nullptr) {
                std::int32_t rank = -1;
                std::int32_t priority = -1;
                void* const found = Ranked_Select_CQ(Maximum, element->Object_f8, &rank, &priority);
                Consider_Selected<Maximum>(rank, priority, found, &best);
            }
        }
    }
    if (best.Object != nullptr) {
        *rank_out = best.Rank;
        *priority_out = best.Priority;
    }
    return best.Object;
}

// The first argument is unused by the original.
void* Select_Best_Ranked_Object_Minimum(std::uintptr_t, Ranked_Owner* owner, std::int32_t* rank_out,
                                        std::int32_t* priority_out, std::uint8_t mode) {
    return Select_Best_Ranked_Object<false>(owner, rank_out, priority_out, mode == 1);
}

void* Select_Best_Ranked_Object_Maximum(std::uintptr_t, Ranked_Owner* owner, std::int32_t* rank_out,
                                        std::int32_t* priority_out, std::uint8_t mode) {
    return Select_Best_Ranked_Object<true>(owner, rank_out, priority_out, mode == 1);
}

REIMPL_REPLACE(0x1404327c0, Select_Best_Ranked_Object_Minimum);
REIMPL_REPLACE(0x140432a30, Select_Best_Ranked_Object_Maximum);

// ---- Chunk writer of a named record (0x1404e6810) ---------------------------------
// Writes the record's identity (micro chunk 5, 8 bytes), then notes the identity as saved,
// then the name (narrow, micro chunk 2), the dword at +0x48 (chunk 0), the element count
// (chunk 3), the dword at +0x4c (chunk 1), and one wide-string micro chunk (4) per
// element of the 0x20-byte element array. Every call is made; the result is the AND.
struct Saved_Element {
    union {
        wchar_t Buffer[8];
        wchar_t* Pointer;
    };
    std::uint64_t Size;
    std::uint64_t Capacity;
};
static_assert(sizeof(Saved_Element) == 0x20);
static_assert(offsetof(Saved_Element, Capacity) == 0x18);

struct Saved_Record {
    std::uint8_t Unknown_00[0x10];
    game_stl::String Name_10;          // +0x10 (narrow; SSO up to 15 characters)
    Saved_Element* Elements_First_30;  // +0x30
    Saved_Element* Elements_End_38;    // +0x38
    std::uint8_t Unknown_40[0x8];
    std::int32_t Value_48;
    std::int32_t Value_4c;
};
static_assert(offsetof(Saved_Record, Name_10) == 0x10);
static_assert(offsetof(Saved_Record, Elements_First_30) == 0x30);
static_assert(offsetof(Saved_Record, Elements_End_38) == 0x38);
static_assert(offsetof(Saved_Record, Value_48) == 0x48);
static_assert(offsetof(Saved_Record, Value_4c) == 0x4c);

bool Write_Saved_Record_Chunk(Saved_Record* record, ChunkWriterClass* writer) {
    const auto count = static_cast<std::int32_t>(record->Elements_End_38 - record->Elements_First_30);
    const auto identity = static_cast<std::uint64_t>(reinterpret_cast<std::uintptr_t>(record));
    bool ok = true;
    ok = writer->Begin_Micro_Chunk(5) && ok;
    ok = writer->Write(&identity, 8, nullptr) && ok;
    ok = writer->End_Micro_Chunk() && ok;
    foundation::note_saved_identity(identity);
    ok = writer->Begin_Micro_Chunk(2) && ok;
    ok = writer->Write_String(record->Name_10.c_str(), nullptr) && ok;
    ok = writer->End_Micro_Chunk() && ok;
    ok = writer->Begin_Micro_Chunk(0) && ok;
    ok = writer->Write(&record->Value_48, 4, nullptr) && ok;
    ok = writer->End_Micro_Chunk() && ok;
    ok = writer->Begin_Micro_Chunk(3) && ok;
    ok = writer->Write(&count, 4, nullptr) && ok;
    ok = writer->End_Micro_Chunk() && ok;
    ok = writer->Begin_Micro_Chunk(1) && ok;
    ok = writer->Write(&record->Value_4c, 4, nullptr) && ok;
    ok = writer->End_Micro_Chunk() && ok;
    for (std::int32_t index = 0; index < count; ++index) {
        const Saved_Element* const element = &record->Elements_First_30[index];
        const wchar_t* const text = element->Capacity > 7 ? element->Pointer : element->Buffer;
        ok = writer->Begin_Micro_Chunk(4) && ok;
        ok = writer->Write_WString(text, nullptr) && ok;
        ok = writer->End_Micro_Chunk() && ok;
    }
    return ok;
}

REIMPL_REPLACE(0x1404e6810, Write_Saved_Record_Chunk);

// ---- Chunk writer of a fixed record (0x14064a2a0) ---------------------------------
// Opens chunk 0, writes eight micro chunks (ids 1..8) holding fields of the record, and
// closes the chunk. Every call is made; the result is the AND of all of them.
struct Chunked_Record {
    std::uint8_t Unknown_00[0x8];
    std::uint32_t Field_08;
    std::uint32_t Field_0c;
    std::uint32_t Field_10;
    std::uint32_t Field_14;
    std::uint64_t Field_18;
    std::uint64_t Field_20;
    std::uint8_t Field_28;
    std::uint8_t Unknown_29[0x3];
    std::uint32_t Field_2c;
};
static_assert(offsetof(Chunked_Record, Field_18) == 0x18);
static_assert(offsetof(Chunked_Record, Field_28) == 0x28);
static_assert(offsetof(Chunked_Record, Field_2c) == 0x2c);

bool Write_Chunked_Record(Chunked_Record* record, ChunkWriterClass* writer) {
    bool ok = writer->Begin_Chunk(0);
    ok = chunk_io::Write_Micro_Field(writer, 1, &record->Field_08, 4) && ok;
    ok = chunk_io::Write_Micro_Field(writer, 2, &record->Field_0c, 4) && ok;
    ok = chunk_io::Write_Micro_Field(writer, 3, &record->Field_10, 4) && ok;
    ok = chunk_io::Write_Micro_Field(writer, 4, &record->Field_14, 4) && ok;
    ok = chunk_io::Write_Micro_Field(writer, 5, &record->Field_18, 8) && ok;
    ok = chunk_io::Write_Micro_Field(writer, 6, &record->Field_20, 8) && ok;
    ok = chunk_io::Write_Micro_Field(writer, 7, &record->Field_28, 1) && ok;
    ok = chunk_io::Write_Micro_Field(writer, 8, &record->Field_2c, 4) && ok;
    ok = writer->End_Chunk() && ok;
    return ok;
}

REIMPL_REPLACE(0x14064a2a0, Write_Chunked_Record);

// ---- Named value lookup (0x1405db880) --------------------------------------------
// Walks the owner's list of nodes (sentinel at +0x58) and returns the dword at +0x30 of
// the first node whose key string (+0x10) equals the text; -1 when none does. The
// original copies each key before comparing it; the copy has no visible effect and is
// not made here. Equality is size first, then the bytes.
struct Named_Value_Node {
    game_stl::ListNode Link;   // +0x00
    game_stl::String Key_10;   // +0x10
    std::uint32_t Value_30;    // +0x30
};
static_assert(offsetof(Named_Value_Node, Key_10) == 0x10);
static_assert(offsetof(Named_Value_Node, Value_30) == 0x30);

struct Named_Value_Owner {
    std::uint8_t Unknown_00[0x58];
    game_stl::ListNode* Head_58;  // list sentinel
};
static_assert(offsetof(Named_Value_Owner, Head_58) == 0x58);

std::uint32_t Find_Named_Value(Named_Value_Owner* owner, const game_stl::String* text) {
    game_stl::ListNode* const head = owner->Head_58;
    for (game_stl::ListNode* link = head->Next; link != head; link = link->Next) {
        const auto* node = reinterpret_cast<const Named_Value_Node*>(link);
        if (node->Key_10.Size == text->Size &&
            std::memcmp(node->Key_10.c_str(), text->c_str(), static_cast<std::size_t>(text->Size)) == 0) {
            return node->Value_30;
        }
    }
    return 0xffffffffu;
}

REIMPL_REPLACE(0x1405db880, Find_Named_Value);

// ---- Timeline position update (0x140633730) --------------------------------------
// Before the record's end frame (+0x24) the object is placed on the segment from the
// start point (+0x28) to the target (+0x34), interpolated by the fraction of the frame
// (global frame counter at 0x140b15418, +0x10). From the end frame on, the target is
// redrawn: three random offsets in [-s, s] (s = the record's +0x0c; the start and end
// frames use the scale clamped to at least 0.2) plus the velocity at +0x10..+0x18, and
// the start point takes the object's current position.
struct Timeline_Record {
    std::uint8_t Unknown_00[0xc];
    float Scale_0c;
    float Velocity_10;
    float Velocity_14;
    float Velocity_18;
    std::uint8_t Unknown_1c[0x4];
    std::int32_t Start_frame_20;
    std::int32_t End_frame_24;
    float Start_28;
    float Start_2c;
    float Start_30;
    float Target_34;
    float Target_38;
    float Target_3c;
};
static_assert(offsetof(Timeline_Record, Scale_0c) == 0x0c);
static_assert(offsetof(Timeline_Record, Start_frame_20) == 0x20);
static_assert(offsetof(Timeline_Record, End_frame_24) == 0x24);
static_assert(offsetof(Timeline_Record, Start_28) == 0x28);
static_assert(offsetof(Timeline_Record, Target_34) == 0x34);
static_assert(offsetof(Timeline_Record, Target_3c) == 0x3c);

// Owner of the frame counter at +0x10 (the global at 0x140b15418).
struct Timeline_Frame_Owner {
    std::uint8_t Unknown_00[0x10];
    std::int32_t Frame_10;
};
static_assert(offsetof(Timeline_Frame_Owner, Frame_10) == 0x10);

void Update_Timeline_Position(std::uintptr_t, Heap_Object_3D* object, Timeline_Record* record) {
    const auto* frame_owner = *engine::modes::Manager_Field<Timeline_Frame_Owner*,0x38>();
    const std::int32_t frame = frame_owner == nullptr ? 0 : frame_owner->Frame_10;
    if (frame < record->End_frame_24) {
        const float fraction = static_cast<float>(frame - record->Start_frame_20) /
                               static_cast<float>(record->End_frame_24 - record->Start_frame_20);
        const float y = record->Start_2c + (record->Target_38 - record->Start_2c) * fraction;
        const float x = (record->Target_34 - record->Start_28) * fraction + record->Start_28;
        const float z = record->Start_30 + (record->Target_3c - record->Start_30) * fraction;
        const float position[3] = {x, y, z};
        leaf::Set_Position_Refresh(reinterpret_cast<GameObjectClass*>(object), position, 0);
        return;
    }
    if (record->Target_34 != 0.0f || record->Target_38 != 0.0f || record->Target_3c != 0.0f) {
        leaf::Set_Position_Refresh(reinterpret_cast<GameObjectClass*>(object), &record->Target_34, 0);
    }
    std::uint32_t* const state = engine::simulation::Random_State_Field<std::uint32_t>();
    const float half_x = *engine::config::Game_Constants_Field<float,0x2e0>() * record->Scale_0c;
    const float half_y = *engine::config::Game_Constants_Field<float,0x2e4>() * record->Scale_0c;
    const float half_z = *engine::config::Game_Constants_Field<float,0x2e8>() * record->Scale_0c;
    record->Target_34 = foundation::random_range(state, -half_x, half_x);
    record->Target_38 = foundation::random_range(state, -half_y, half_y);
    record->Target_3c = foundation::random_range(state, -half_z, half_z);
    record->Target_34 = record->Target_34 + record->Velocity_10;
    record->Target_38 = record->Velocity_14 + record->Target_38;
    record->Target_3c = record->Velocity_18 + record->Target_3c;
    // The divisor is at least 0.2 (MAXSS: the constant is returned unless the scale is greater).
    const float divisor = record->Scale_0c > 0.2f ? record->Scale_0c : 0.2f;
    record->Start_frame_20 = frame;
    record->End_frame_24 = leaf::Round_Float_To_Int(*engine::config::Game_Constants_Field<float,0x2dc>() / divisor +
                                                    static_cast<float>(frame));
    record->Start_28 = object->X_78;
    record->Start_2c = object->Y_7c;
    record->Start_30 = object->Z_80;
}

REIMPL_REPLACE(0x140633730, Update_Timeline_Position);

// ---- Make-heap of dwords by goal weight (0x1406c6fa0) -----------------------------
// The dword range [begin, end) is read backward from end: element i is end[-(i + 1)].
// The heap is ordered by the goal weight of each dword (leaf::Query_Goal_Record_Weight_CX
// on the object). Children are compared right first, then left, and a sift-up step stops
// when the value's weight is not greater than its parent's (the original's comiss / setbe
// and jbe chain, which also treats NaN as "not greater").
void Make_Heap_By_Goal_Weight(std::uint32_t* end, std::uint32_t* begin, const void* object) {
    const auto count = static_cast<std::ptrdiff_t>(end - begin);
    auto slot = [end](std::ptrdiff_t index) -> std::uint32_t& { return end[-(index + 1)]; };
    auto weight = [object](std::uint32_t key) { return leaf::Query_Goal_Record_Weight_CX(object, key); };
    const std::ptrdiff_t bottom = (count - 1) >> 1;
    std::ptrdiff_t parent = count >> 1;
    if (parent <= 0) return;
    do {
        const std::uint32_t value = slot(parent - 1);
        --parent;
        std::ptrdiff_t hole = parent;
        while (hole < bottom) {
            const std::uint32_t left = slot(hole * 2 + 1);
            const std::uint32_t right = slot(hole * 2 + 2);
            const float right_weight = weight(right);
            const float left_weight = weight(left);
            // The right child wins unless the left one is strictly heavier.
            const std::ptrdiff_t child = hole * 2 + 1 + (!(left_weight > right_weight) ? 1 : 0);
            slot(hole) = slot(child);
            hole = child;
        }
        if (hole == bottom && (count & 1) == 0) {
            slot(hole) = slot(count - 1);
            hole = count - 1;
        }
        while (parent < hole) {
            const std::ptrdiff_t up = (hole - 1) >> 1;
            const std::uint32_t above = slot(up);
            const float above_weight = weight(above);
            const float value_weight = weight(value);
            if (!(value_weight > above_weight)) break;
            slot(hole) = above;
            hole = up;
        }
        slot(hole) = value;
    } while (parent > 0);
}

REIMPL_REPLACE(0x1406c6fa0, Make_Heap_By_Goal_Weight);

// ---- Gather objects near a source (0x140717110) -----------------------------------
// Walks the global container's node list (sentinel at container +0x40, next at +0x08 of
// each node, object link at +0x18 with the object at link - 0x18). An object is appended
// to the output vector when all of these hold: it is related to the source's key (+0x58)
// through leaf::Relate_Related_Owner_Pair_Entry, the owner's test accepts it
// (leaf_h::Test_Object_Against_Owner), its flag at +0x3a7 is clear, its qword at +0x2a0 is
// set, it lies within the radius of the source, and its id at +0x50 is not in the source's
// exclusion list (+0x100 -> int range at +0x348..+0x350). A zero radius returns true at
// once; a negative one returns false. Every test is made in the original's order.
struct Gather_Object {
    std::uint8_t Unknown_00[0x50];
    std::int32_t Id_50;
    std::uint8_t Unknown_54[0x78 - 0x54];
    float X_78;
    float Y_7c;
    float Z_80;
    std::uint8_t Unknown_84[0x2a0 - 0x84];
    void* Ptr_2a0;
    std::uint8_t Unknown_2a8[0x3a7 - 0x2a8];
    std::uint8_t Flag_3a7;
};
static_assert(offsetof(Gather_Object, X_78) == 0x78);
static_assert(offsetof(Gather_Object, Ptr_2a0) == 0x2a0);
static_assert(offsetof(Gather_Object, Flag_3a7) == 0x3a7);

struct Gather_Exclusion {
    std::uint8_t Unknown_00[0x348];
    const std::int32_t* Begin_348;
    const std::int32_t* End_350;
};
static_assert(offsetof(Gather_Exclusion, End_350) == 0x350);

struct Gather_Source {
    std::uint8_t Unknown_00[0x58];
    std::uint32_t Key_58;
    std::uint8_t Unknown_5c[0x78 - 0x5c];
    float X_78;
    float Y_7c;
    float Z_80;
    std::uint8_t Unknown_84[0x100 - 0x84];
    Gather_Exclusion* Exclusion_100;
};
static_assert(offsetof(Gather_Source, Key_58) == 0x58);
static_assert(offsetof(Gather_Source, Exclusion_100) == 0x100);

struct Gather_Node {
    std::uint8_t Unknown_00[0x8];
    Gather_Node* Next_08;
    std::uint8_t Unknown_10[0x8];
    std::uint8_t* Link_18;  // object + 0x18, or null
};
static_assert(offsetof(Gather_Node, Next_08) == 0x08);
static_assert(offsetof(Gather_Node, Link_18) == 0x18);

struct Gather_Container {
    std::uint8_t Unknown_00[0x40];
    Gather_Node Head_40;
};
static_assert(offsetof(Gather_Container, Head_40) == 0x40);

struct Gather_Global {
    std::uint8_t Unknown_00[0x18];
    Gather_Container* Container_18;
};
static_assert(offsetof(Gather_Global, Container_18) == 0x18);

bool Gather_Near_Objects(void* owner, const Gather_Source* source, float radius,
                         DynamicVectorClass<Gather_Object*>* output) {
    if (source == nullptr || 0.0f > radius) return false;
    if (radius == 0.0f) return true;
    Gather_Exclusion* const exclusion = source->Exclusion_100;
    if (exclusion == nullptr) return false;
    Gather_Container* const container = (*engine::modes::Manager_Field<Gather_Global*,0x38>())->Container_18;
    Gather_Node* const head = &container->Head_40;
    const float radius_squared = radius * radius;
    for (Gather_Node* node = head->Next_08; node != head; node = node->Next_08) {
        Gather_Object* const object =
            node->Link_18 == nullptr ? nullptr : reinterpret_cast<Gather_Object*>(node->Link_18 - 0x18);
        if (object == nullptr) continue;
        if (!leaf::Relate_Related_Owner_Pair_Entry(object, static_cast<std::uintptr_t>(source->Key_58), 0)) continue;
        if (!leaf_h::Test_Object_Against_Owner(static_cast<leaf_h::PairFieldsOwner*>(owner), object)) continue;
        if (object->Flag_3a7 != 0 || object->Ptr_2a0 == nullptr) continue;
        const float dx = source->X_78 - object->X_78;
        const float dy = source->Y_7c - object->Y_7c;
        const float dz = source->Z_80 - object->Z_80;
        const float distance_squared = dx * dx + dy * dy + dz * dz;
        if (distance_squared > radius_squared) continue;
        bool excluded = false;
        for (const std::int32_t* id = exclusion->Begin_348; id != exclusion->End_350; ++id) {
            if (*id == object->Id_50) {
                excluded = true;
                break;
            }
        }
        if (excluded) continue;
        if (output->ActiveCount >= output->VectorMax) {
            std::int32_t step = output->VectorMax / 10;
            if (step < 10) step = 10;
            leaf::Resize_Pointer_Vector_BV(output, static_cast<std::uint32_t>(step + output->VectorMax), 0, 1);
        }
        output->Vector[output->ActiveCount] = object;
        output->ActiveCount += 1;
    }
    return true;
}

REIMPL_REPLACE(0x140717110, Gather_Near_Objects);

// ---- Remove or add a pointer of a vector (0x140446ab0) ----------------------------
// The owner's pointer vector is the DynamicVectorClass at +0xc0. flag 0 removes the first
// entry equal to value: the entries after it shift down (one memmove when the storage is
// allocated, element by element otherwise), and the count drops. A nonzero flag with a
// non-null value appends it unless the vector already holds it.
struct Pointer_Vector_Owner {
    std::uint8_t Unknown_00[0xc0];
    DynamicVectorClass<void*> Items_c0;
};
static_assert(offsetof(Pointer_Vector_Owner, Items_c0) == 0xc0);

void Remove_Or_Add_Pointer(Pointer_Vector_Owner* owner, void* value, std::uint8_t add) {
    auto& items = owner->Items_c0;
    const std::uint64_t value_copy = static_cast<std::uint64_t>(reinterpret_cast<std::uintptr_t>(value));
    if (add == 0) {
        const std::int32_t count = items.ActiveCount;
        if (count <= 0) return;
        std::int32_t found = -1;
        for (std::int32_t index = 0; index < count; ++index) {
            if (items.Vector[index] == value) {
                found = index;
                break;
            }
        }
        if (found < 0) return;
        const std::uint32_t after = static_cast<std::uint32_t>(count - found - 1);
        if (after != 0) {
            const auto after_count = static_cast<std::int32_t>(after);
            if (items.IsAllocated != 0) {
                std::memmove(&items.Vector[found], &items.Vector[found + 1],
                             static_cast<std::size_t>(static_cast<std::int64_t>(after_count)) << 3);
                items.ActiveCount -= 1;
                return;
            }
            // (The original's dead `i + 1 < i` branch is not reproduced; this loop is the one it runs.)
            if (after_count > 0) {
                for (std::int32_t k = 0; k < after_count; ++k) {
                    items.Vector[found + k] = items.Vector[found + 1 + k];
                }
            }
        }
        items.ActiveCount -= 1;
        return;
    }
    if (value == nullptr) return;
    if (items.Vector != nullptr) {
        for (std::int32_t index = 0; index < items.ActiveCount; ++index) {
            if (items.Vector[index] == value) return;
        }
    }
    leaf::Dynamic_Vector_Add_Pointer(&items, &value_copy);
}

REIMPL_REPLACE(0x140446ab0, Remove_Or_Add_Pointer);

// ---- Read a list of records from chunks (0x1404ba1d0) -----------------------------
// Each chunk 8 of the stream holds micro chunks: 0x28 (a record id, then the record is
// looked up in the table at 0x140b2f020), 0x29 and 0x50 (low and high dword of the first
// value), 0x2a and 0x69 (low and high dword of the second value). A chunk 8 yields a node
// appended to the list at +0x240 (count at +0x248) when every read succeeded and the
// lookup found a record. The result is the AND of the 0x28 checks (true when no chunk 8).
struct Chunk_Record_Node {
    game_stl::ListNode Link;   // +0x00
    std::uint64_t Value_10;    // +0x10 (dwords from micro 0x29 and 0x50)
    std::uint64_t Record_18;   // +0x18 (the record pointer)
    std::uint64_t Value_20;    // +0x20 (dwords from micro 0x2a and 0x69)
};
static_assert(sizeof(Chunk_Record_Node) == 0x28);
static_assert(offsetof(Chunk_Record_Node, Record_18) == 0x18);

struct Chunk_Record_List_Owner {
    std::uint8_t Unknown_00[0x240];
    game_stl::List Records_240;
};
static_assert(offsetof(Chunk_Record_List_Owner, Records_240) == 0x240);

bool Read_Chunk_Record_List(Chunk_Record_List_Owner* owner, ChunkReaderClass* reader) {
    if (reader == nullptr) return false;
    bool ok = true;
    bool more = reader->Open_Chunk();
    while (more) {
        if (reader->Cur_Chunk_Id() == 8) {
            std::uint64_t value_10 = 0;
            std::uint64_t record_18 = 0;
            std::uint64_t value_20 = static_cast<std::uint64_t>(-1);
            bool micro_more = reader->Open_Micro_Chunk();
            while (micro_more) {
                const std::uint32_t micro_id = reader->Cur_Micro_Chunk_Id();
                if (micro_id == 0x28) {
                    std::uint32_t record_id = 0;
                    const bool read = reader->Read(&record_id, 4, nullptr);
                    ok = ok && read;
                    if (record_id == 0) ok = false;
                    record_18 = reinterpret_cast<std::uintptr_t>(
                        leaf::Find_Record_By_Id_BX(foundation::Type_Directory_Field<void,0x0>(), record_id));
                    if (record_18 == 0) ok = false;
                } else if (micro_id == 0x29) {
                    reader->Read(&value_10, 4, nullptr);
                } else if (micro_id == 0x2a) {
                    reader->Read(&value_20, 4, nullptr);
                } else if (micro_id == 0x50) {
                    reader->Read(reinterpret_cast<std::uint8_t*>(&value_10) + 4, 4, nullptr);
                } else if (micro_id == 0x69) {
                    reader->Read(reinterpret_cast<std::uint8_t*>(&value_20) + 4, 4, nullptr);
                }
                reader->Close_Micro_Chunk();
                micro_more = reader->Open_Micro_Chunk();
            }
            if (ok) {
                game_stl::ListNode* const head = owner->Records_240.Head;
                if (owner->Records_240.Size == 0x666666666666666) {
                    reimpl::call<void>(0x1407408dc, reimpl::at<const char>(0x1408182b0));
                }
                auto* node = static_cast<Chunk_Record_Node*>(game_stl::Game_New(0x28));
                node->Value_10 = value_10;
                node->Record_18 = record_18;
                node->Value_20 = value_20;
                owner->Records_240.Size += 1;
                game_stl::ListNode* const previous = head->Prev;
                node->Link.Next = head;
                node->Link.Prev = previous;
                head->Prev = &node->Link;
                previous->Next = &node->Link;
            }
        }
        reader->Close_Chunk();
        more = reader->Open_Chunk();
    }
    return ok;
}

REIMPL_REPLACE(0x1404ba1d0, Read_Chunk_Record_List);
namespace leaf { void* Erase_Keyed_Node_Range_KK_Entry(void* map, void* first, void* last) { return Erase_Keyed_Node_Range(static_cast<Keyed_Map*>(map), static_cast<Keyed_Node*>(first), static_cast<Keyed_Node*>(last)); } }  // 0x140289320
namespace leaf { bool Write_Saved_Record_Chunk_MD_Entry(std::uint64_t self, void* writer) { return ::Write_Saved_Record_Chunk(reinterpret_cast<Saved_Record*>(self), static_cast<ChunkWriterClass*>(writer)); } }  // 0x1404e6810

namespace leaf {void Restore_Fog_Cell_Codes(void* self,void*){Feed_Index_Codes(static_cast<Code_Feed_Owner*>(self));}}

namespace leaf {bool Read_Planetary_Chunk_Records_JU(void* self,void* reader){return ::Read_Chunk_Record_List(static_cast<Chunk_Record_List_Owner*>(self),static_cast<ChunkReaderClass*>(reader));}}

namespace leaf {
void Copy_Formation_Id_Values_JU(void* self) {::Copy_Id_Values_To_Sub_Records(static_cast<Id_Map_Owner*>(self));}
}
