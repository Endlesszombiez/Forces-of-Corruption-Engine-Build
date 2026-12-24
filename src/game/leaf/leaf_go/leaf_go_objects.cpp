#include "game/camera/motion_runtime.hpp"
#include "game/application/development_session.hpp"
#include "game/production/modifier_entries.hpp"
#include "game/camera/tactical_runtime.hpp"
#include "game/gameobject/object_search.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
// Leaf group go: small routines on object fields, intrusive lists, a 64-bit
// keyed hash map, a counting loop, a float ratio step and a chunk reader loop.
// Original names are unknown for all of them; the names describe what each
// routine does.

#include "core/hook.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/foundation/hash_map_layout.hpp"
#include "game/gameobject/go_b/go_b.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_cc/leaf_api_cc.hpp"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <limits>
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_xn/leaf_api_xn.hpp"

namespace leaf {
namespace {

// ---- 0x1402773e0 -----------------------------------------------------------
// Original name unknown. Copies 27 dwords from the second argument into the
// object at +0xc0 and 3 dwords from the third argument into +0x12c.
struct Word_Blocks_Owner {
    std::uint8_t Pad_0[0xc0];
    std::uint32_t Words_c0[27];
    std::uint32_t Words_12c[3];
};
static_assert(offsetof(Word_Blocks_Owner, Words_c0) == 0xc0);
static_assert(offsetof(Word_Blocks_Owner, Words_12c) == 0x12c);

void Copy_Two_Word_Blocks(void* self, const std::uint32_t* words_a, const std::uint32_t* words_b) {
    auto* owner = static_cast<Word_Blocks_Owner*>(self);
    for (std::size_t i = 0; i < 27; ++i) {
        owner->Words_c0[i] = words_a[i];
    }
    for (std::size_t i = 0; i < 3; ++i) {
        owner->Words_12c[i] = words_b[i];
    }
}
REIMPL_REPLACE(0x1402773e0, Copy_Two_Word_Blocks);

// ---- Intrusive list links (used by 0x1402a8b50, 0x1402a9570, 0x1402aa200) ---
// A node keeps the owner's address plus 0x18 at +0x18 and the next node at +8.
// A zero reference marks an empty slot. The sentinel of a list is a node too.
struct Link_Node {
    std::uint8_t Pad_0[8];
    Link_Node* Next_8;
    std::uint8_t Pad_10[8];
    std::uintptr_t Owner_Ref_18;
};
static_assert(offsetof(Link_Node, Next_8) == 8);
static_assert(offsetof(Link_Node, Owner_Ref_18) == 0x18);
static_assert(sizeof(Link_Node) == 0x20);

// Recovers the owner from a node: the stored reference minus 0x18.
void* Owner_Of_Link(const Link_Node* link) {
    const std::uintptr_t ref = link->Owner_Ref_18;
    return ref == 0 ? nullptr : reinterpret_cast<void*>(ref - 0x18);
}

// A list base object: its sentinel node sits at +8, so the first element is
// the sentinel's Next (at base + 0x10).
struct Link_List_Head {
    std::uint8_t Pad_0[8];
    Link_Node Sentinel_8;
};
static_assert(offsetof(Link_List_Head, Sentinel_8) == 8);
static_assert(sizeof(Link_List_Head) == 0x28);

// Appends a pointer to a DynamicVectorClass<void*>. When the count has reached
// the capacity the original grows it through 0x140047aa0 by max(capacity / 10,
// 10) with activate = 0 and preserve = 1, then stores at the count.
void Push_Pointer(DynamicVectorClass<void*>* vector, void* value) {
    if (vector->Count() >= vector->VectorMax) {
        const std::int32_t capacity = vector->VectorMax;
        std::int32_t growth = capacity / 10;
        if (growth < 10) {
            growth = 10;
        }
        Resize_Pointer_Vector_BV(vector, static_cast<std::uint32_t>(capacity + growth), 0, 1);
    }
    (*vector)[vector->Count()] = value;
    vector->ActiveCount += 1;
}

// ---- 0x1402a8b50 -----------------------------------------------------------
// Original name unknown. Walks the list at +0x38 and returns the object with the
// smallest squared distance (0x140397640) to the three floats at point. Objects
// are skipped when bit 1 of the byte at +0x3a0 is set, when index is not -1 and
// the byte at +0x332 + index is 0xff, and when the object is the excluded one.
// The distance must be strictly smaller to replace the best so far. Returns
// null when nothing qualifies.
struct Candidate_List_Owner {
    std::uint8_t Pad_0[0x38];
    Link_List_Head List_38;
};
static_assert(offsetof(Candidate_List_Owner, List_38) == 0x38);

struct Candidate_Object {
    std::uint8_t Pad_0[0x332];
    std::uint8_t Byte_332[0x6e];  // indexed by the int32 argument
    std::uint8_t Flags_3a0;       // bit 1 excludes the object
};
static_assert(offsetof(Candidate_Object, Byte_332) == 0x332);
static_assert(offsetof(Candidate_Object, Flags_3a0) == 0x3a0);

void* Find_Nearest_Candidate(void* self, const float* point, std::int32_t index, void* excluded) {
    auto* owner = static_cast<Candidate_List_Owner*>(self);
    Link_Node* sentinel = &owner->List_38.Sentinel_8;
    void* best = nullptr;
    // 0x14085c078: DBL_MAX.
    double best_distance = std::numeric_limits<double>::max();
    for (Link_Node* link = sentinel->Next_8; link != sentinel; link = link->Next_8) {
        auto* candidate = static_cast<Candidate_Object*>(Owner_Of_Link(link));
        if ((candidate->Flags_3a0 & 2) != 0) {
            continue;
        }
        if (index != -1 && candidate->Byte_332[index] == 0xff) {
            continue;
        }
        if (static_cast<void*>(candidate) == excluded) {
            continue;
        }
        const float candidate_point[3] = {point[0], point[1], point[2]};
        const double distance = gameobject::Get_Squared_Distance_To_Point(
            reinterpret_cast<GameObjectClass*>(candidate), candidate_point);
        // comisd: a NaN distance never replaces the best.
        if (best_distance > distance) {
            best_distance = distance;
            best = candidate;
        }
    }
    return best;
}
REIMPL_REPLACE(0x1402a8b50, Find_Nearest_Candidate);

// ---- 0x1402a9570 -----------------------------------------------------------
// Original name unknown. Clears the pointer vector at +0x3f0 and looks for the
// first object in the list (the argument, or the default list at +0x38) whose
// pointer at +0x298 equals key. A found object is appended (the search stops at
// the first match). Returns the vector.
struct Listed_Object_298 {
    std::uint8_t Pad_0[0x298];
    void* Key_298;
};
static_assert(offsetof(Listed_Object_298, Key_298) == 0x298);

struct Listed_Owner_A {
    std::uint8_t Pad_0[0x38];
    Link_List_Head Default_List_38;
    std::uint8_t Pad_60[0x3f0 - 0x60];
    DynamicVectorClass<void*> Result_3f0;
};
static_assert(offsetof(Listed_Owner_A, Default_List_38) == 0x38);
static_assert(offsetof(Listed_Owner_A, Result_3f0) == 0x3f0);

DynamicVectorClass<void*>* Find_First_Listed_Object_By_Key(void* self, void* key, Link_List_Head* list) {
    auto* owner = static_cast<Listed_Owner_A*>(self);
    DynamicVectorClass<void*>* result = &owner->Result_3f0;
    result->ActiveCount = 0;
    if (key == nullptr) {
        return result;
    }
    if (list == nullptr) {
        list = &owner->Default_List_38;
    }
    Link_Node* sentinel = &list->Sentinel_8;
    void* found = nullptr;
    for (Link_Node* link = sentinel->Next_8; link != sentinel; link = link->Next_8) {
        void* object = Owner_Of_Link(link);
        if (object != nullptr && static_cast<Listed_Object_298*>(object)->Key_298 == key) {
            found = object;
            break;
        }
    }
    if (found != nullptr) {
        Push_Pointer(result, found);
    }
    return result;
}
REIMPL_REPLACE(0x1402a9570, Find_First_Listed_Object_By_Key);

// ---- 0x1402aa200 -----------------------------------------------------------
// Original name unknown. Clears the pointer vector at +0x450 and appends every
// object in the list at +0x218 whose int32 at +0x58 equals the argument.
struct Listed_Object_58 {
    std::uint8_t Pad_0[0x58];
    std::int32_t Id_58;
};
static_assert(offsetof(Listed_Object_58, Id_58) == 0x58);

struct Listed_Owner_B {
    std::uint8_t Pad_0[0x218];
    Link_Node Sentinel_218;
    std::uint8_t Pad_238[0x450 - 0x238];
    DynamicVectorClass<void*> Result_450;
};
static_assert(offsetof(Listed_Owner_B, Sentinel_218) == 0x218);
static_assert(offsetof(Listed_Owner_B, Result_450) == 0x450);

DynamicVectorClass<void*>* Collect_Listed_Objects_By_Id(void* self, std::int32_t id) {
    auto* owner = static_cast<Listed_Owner_B*>(self);
    DynamicVectorClass<void*>* result = &owner->Result_450;
    result->ActiveCount = 0;
    Link_Node* sentinel = &owner->Sentinel_218;
    for (Link_Node* link = sentinel->Next_8; link != sentinel; link = link->Next_8) {
        void* object = Owner_Of_Link(link);
        if (object != nullptr && static_cast<Listed_Object_58*>(object)->Id_58 == id) {
            Push_Pointer(result, object);
        }
    }
    return result;
}
REIMPL_REPLACE(0x1402aa200, Collect_Listed_Objects_By_Id);

// ---- Hash map helpers (0x140280cc0, 0x140280dc0) ---------------------------
// Bucket index shared with the other hash-map lookups: the low 32 bits of the
// key are xored with 0xdeadbeef and masked to 31 bits, then reduced through
// 0x1f31d: index = 0x41a7 * remainder - 0xb14 * quotient (32-bit wrap). A
// negative index gets 0x7fffffff added.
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

// Two iterators per bucket: First is the stop marker, Start is where the search
// begins.
template <class Node>
struct Hash_Bucket {
    Node* First_0;
    Node* Start_8;
};
static_assert(sizeof(Hash_Bucket<foundation::HashMapNode<std::uint64_t, std::uint64_t>>) == 0x10);

// Value of a node in the 64-bit keyed map. The insertion path (0x140280cc0 and
// 0x140280dc0) sets the float at +0x14 to 0.99 and the byte at +0x19 to 1.
struct Map_Entry_Value {
    std::uint8_t Pad_0[0x14];
    float Scale_14;
    std::uint8_t Pad_18;
    std::uint8_t Flag_19;
};
static_assert(offsetof(Map_Entry_Value, Scale_14) == 0x14);
static_assert(offsetof(Map_Entry_Value, Flag_19) == 0x19);

using Entry_Map = foundation::HashMapLayout<std::uint64_t, Map_Entry_Value>;
using Entry_Node = Entry_Map::Node;

struct Entry_Map_Owner_230 {
    std::uint8_t Pad_0[0x230];
    Entry_Map Map_230;
};
static_assert(offsetof(Entry_Map_Owner_230, Map_230) == 0x230);

struct Entry_Map_Owner_1f0 {
    std::uint8_t Pad_0[0x1f0];
    Entry_Map Map_1f0;
};
static_assert(offsetof(Entry_Map_Owner_1f0, Map_1f0) == 0x1f0);

// Lookup of a 64-bit key. Returns the node or null (the sentinel is not a hit).
Entry_Node* Find_Entry_Node(Entry_Map& map, std::uint64_t key) {
    auto* buckets = reinterpret_cast<Hash_Bucket<Entry_Node>*>(map.BucketsBegin);
    const auto index = static_cast<std::uint64_t>(Hash_Bucket_Index(static_cast<std::uint32_t>(key)));
    Hash_Bucket<Entry_Node>& bucket = buckets[index & map.Mask];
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

// Find-or-insert: returns the value address of the node for key. When the key
// is absent, 0x14027dc60 inserts a default node and the original sets the two
// fields described above on it.
void* Find_Or_Insert_Entry_Value(Entry_Map& map, std::uint64_t key) {
    if (Entry_Node* node = Find_Entry_Node(map, key); node != nullptr) {
        return &node->Value;
    }
    std::uint8_t pair_buffer[0x18];
    std::uint64_t key_copy = key;
    Entry_Node** inserted_slot = static_cast<Entry_Node**>(leaf::Insert_Identity_Tree_QP(&map, pair_buffer, &key_copy));
    // The original returns the node unchecked; a node at -0x18 would have
    // returned null, which cannot happen for a heap node.
    Entry_Node* inserted = *inserted_slot;
    inserted->Value.Scale_14 = [] {
        // 0x3f7d70a4 is 0.99f.
        const std::uint32_t bits = 0x3f7d70a4u;
        float value;
        std::memcpy(&value, &bits, sizeof value);
        return value;
    }();
    inserted->Value.Flag_19 = 1;
    return &inserted->Value;
}

// ---- 0x140280cc0 -----------------------------------------------------------
// Original name unknown. Find-or-insert in the 64-bit keyed map at +0x230.
void* Find_Or_Insert_Entry_230(void* self, std::uint64_t key) {
    return Find_Or_Insert_Entry_Value(static_cast<Entry_Map_Owner_230*>(self)->Map_230, key);
}
REIMPL_REPLACE(0x140280cc0, Find_Or_Insert_Entry_230);

// ---- 0x140280dc0 -----------------------------------------------------------
// Original name unknown. Same as 0x140280cc0 for the map at +0x1f0.
void* Find_Or_Insert_Entry_1f0(void* self, std::uint64_t key) {
    return Find_Or_Insert_Entry_Value(static_cast<Entry_Map_Owner_1f0*>(self)->Map_1f0, key);
}
REIMPL_REPLACE(0x140280dc0, Find_Or_Insert_Entry_1f0);

// ---- 0x140281620 -----------------------------------------------------------
// Original name unknown. Counts the entries of the int32 array at +0x338 (count
// at +0x340) that equal the argument. The original compares 8 lanes at a time
// with SIMD; the result is the same count.
struct Int32_Array_Owner {
    std::uint8_t Pad_0[0x338];
    std::int32_t* Values_338;
    std::int32_t Count_340;
};
static_assert(offsetof(Int32_Array_Owner, Values_338) == 0x338);
static_assert(offsetof(Int32_Array_Owner, Count_340) == 0x340);

std::uint32_t Count_Entries_Equal_Int32(void* self, std::int32_t value) {
    auto* owner = static_cast<Int32_Array_Owner*>(self);
    std::uint32_t count = 0;
    for (std::int32_t i = 0; i < owner->Count_340; ++i) {
        if (owner->Values_338[i] == value) {
            ++count;
        }
    }
    return count;
}
REIMPL_REPLACE(0x140281620, Count_Entries_Equal_Int32);

// ---- 0x1402cc940 -----------------------------------------------------------
// Original name unknown. When the owner is in mode 3 (+0x37c), enabled (+0x34c),
// the global at 0x140b15490 is zero, at least 5 * 0x140b0a340 ticks passed since
// the last update (+0x3a0), and the source object's context holds data, reads
// the cursor position (GetCursorInfo, import 0x1407fd840) into +0x390/+0x394
// (copied to +0x398/+0x39c), resets the state through 0x1402cbb80 when the mode
// is above 1, then calls 0x1404a3b40 with the global at 0x140b15418 and the
// source id. On success it records the source at +0x360 and sets mode 3,
// +0x34a = 1 and the stamp.
struct Cursor_Info_Record {
    std::uint32_t cbSize;
    std::uint32_t flags;
    void* hCursor;
    std::int32_t x;
    std::int32_t y;
};
static_assert(sizeof(Cursor_Info_Record) == 0x18);
using Get_Cursor_Info_Fn = int (*)(Cursor_Info_Record*);

struct Cursor_Context {
    std::uint8_t Pad_0[0x21b8];
    std::uintptr_t Begin_21b8;
    std::uintptr_t End_21c0;
};
static_assert(offsetof(Cursor_Context, Begin_21b8) == 0x21b8);
static_assert(offsetof(Cursor_Context, End_21c0) == 0x21c0);

struct Cursor_Source {
    std::uint8_t Pad_0[0x50];
    std::int32_t Id_50;
    std::uint8_t Pad_54[0x298 - 0x54];
    Cursor_Context* Context_298;
};
static_assert(offsetof(Cursor_Source, Id_50) == 0x50);
static_assert(offsetof(Cursor_Source, Context_298) == 0x298);

struct Cursor_Owner {
    std::uint8_t Pad_0[0x34a];
    std::uint8_t Flag_34a;
    std::uint8_t Pad_34b;
    std::uint8_t Enabled_34c;
    std::uint8_t Pad_34d[0x360 - 0x34d];
    void* Target_360;
    std::uint8_t Pad_368[0x37c - 0x368];
    std::int32_t Mode_37c;
    std::uint8_t Pad_380[0x390 - 0x380];
    float Cursor_X_390;
    float Cursor_Y_394;
    float Cursor_X_398;
    float Cursor_Y_39c;
    std::int32_t Stamp_3a0;
};
static_assert(offsetof(Cursor_Owner, Flag_34a) == 0x34a);
static_assert(offsetof(Cursor_Owner, Enabled_34c) == 0x34c);
static_assert(offsetof(Cursor_Owner, Target_360) == 0x360);
static_assert(offsetof(Cursor_Owner, Mode_37c) == 0x37c);
static_assert(offsetof(Cursor_Owner, Cursor_X_390) == 0x390);
static_assert(offsetof(Cursor_Owner, Cursor_Y_394) == 0x394);
static_assert(offsetof(Cursor_Owner, Cursor_X_398) == 0x398);
static_assert(offsetof(Cursor_Owner, Cursor_Y_39c) == 0x39c);
static_assert(offsetof(Cursor_Owner, Stamp_3a0) == 0x3a0);

void Update_Cursor_Target(void* self, void* source) {
    auto* owner = static_cast<Cursor_Owner*>(self);
    auto* src = static_cast<Cursor_Source*>(source);
    const std::int32_t now = *engine::simulation::Synchronizer_Field<std::int32_t,0x0>();
    const std::int32_t threshold = *engine::simulation::Synchronizer_Field<std::int32_t,0x20>();
    if (owner->Enabled_34c == 0 || *engine::modes::Manager_Field<std::uint8_t,0xb0>() != 0 || owner->Mode_37c != 3) {
        return;
    }
    // 32-bit wrap as in the original: elapsed < 5 * threshold (signed) skips.
    const auto elapsed = static_cast<std::int32_t>(static_cast<std::uint32_t>(now) -
                                                   static_cast<std::uint32_t>(owner->Stamp_3a0));
    const auto limit = static_cast<std::int32_t>(static_cast<std::uint32_t>(threshold) * 5u);
    if (elapsed < limit) {
        return;
    }
    Cursor_Context* context = src->Context_298;
    if (((context->End_21c0 - context->Begin_21b8) & ~std::uintptr_t{0x1f}) == 0) {
        return;
    }

    Cursor_Info_Record info{};
    info.cbSize = 0x18;
    info.flags = 0;
    std::int32_t cursor_y = 0;
    const int found = (*reimpl::at<Get_Cursor_Info_Fn>(reimpl::Import::USER32_GetCursorInfo))(&info);
    if (found == 0) {
        info.x = 0;
        info.y = 0;
    } else {
        cursor_y = info.y;
    }
    owner->Cursor_X_390 = static_cast<float>(info.x);
    owner->Cursor_Y_394 = static_cast<float>(cursor_y);
    owner->Cursor_X_398 = owner->Cursor_X_390;
    owner->Cursor_Y_39c = owner->Cursor_Y_394;
    if (static_cast<std::uint32_t>(owner->Mode_37c) > 1) {
        Reset_State_Block(self);
    }
    const bool accepted = static_cast<bool>(leaf::Initialize_File_Camera_XN(self, *engine::modes::Manager_Field<void*,0x38>(), src->Id_50));
    if (accepted) {
        owner->Target_360 = source;
        owner->Mode_37c = 3;
        owner->Flag_34a = 1;
        owner->Stamp_3a0 = now;
        if (engine::development::Background() && engine::development::Environment("EAW_FORK_MENU_CAMERA_SOAK") == "1")
            std::fprintf(stderr, "Death cinematic accepted: object=%u frame=%d\n", static_cast<unsigned>(src->Id_50), now);
    }
}
REIMPL_REPLACE(0x1402cc940, Update_Cursor_Target);

// ---- 0x1402cf190 -----------------------------------------------------------
// Original name unknown. Moves the ratio value at +0x48 by count * rate and the
// ratio at +0xfc by count / divisor (added when increase is nonzero, subtracted
// otherwise). Both are clamped; +0xfc is clamped to [0, 1]. The tables are the
// global at 0x140a2a6f0 or the object's table at +0x148 (chosen by the byte at
// +0x10e). The step is passed to 0x1402ce520 first (negated when decreasing).
struct Ratio_Table {
    std::uint8_t Pad_0[0x30];
    float Min_30;
    float Max_34;
    float Rate_38;
    std::uint8_t Pad_3c[0xac - 0x3c];
    std::int32_t Divisor_ac;
};
static_assert(offsetof(Ratio_Table, Min_30) == 0x30);
static_assert(offsetof(Ratio_Table, Max_34) == 0x34);
static_assert(offsetof(Ratio_Table, Rate_38) == 0x38);
static_assert(offsetof(Ratio_Table, Divisor_ac) == 0xac);

struct Ratio_Owner {
    std::uint8_t Pad_0[0x48];
    float Value_48;
    std::uint8_t Pad_4c[0xfc - 0x4c];
    float Value_fc;
    std::uint8_t Pad_100[0x10e - 0x100];
    std::uint8_t Use_Table_10e;
    std::uint8_t Pad_10f[0x148 - 0x10f];
    Ratio_Table* Table_148;
};
static_assert(offsetof(Ratio_Owner, Value_48) == 0x48);
static_assert(offsetof(Ratio_Owner, Value_fc) == 0xfc);
static_assert(offsetof(Ratio_Owner, Use_Table_10e) == 0x10e);
static_assert(offsetof(Ratio_Owner, Table_148) == 0x148);

// Clamp as the original's comiss/minss pair: min wins when min > value,
// otherwise the result is minss(max, value) = (max < value) ? max : value.
float Clamp_Ratio_Value(float value, float min, float max) {
    if (min > value) {
        return min;
    }
    return (max < value) ? max : value;
}

Ratio_Table* Select_Ratio_Table(Ratio_Owner* owner) {
    return owner->Use_Table_10e != 0 ? owner->Table_148 : engine::camera::Tactical_Settings_As<Ratio_Table>(engine::camera::Tactical_Kind::Unlocked);
}

void Advance_Ratio_Pair(void* self, std::uint8_t increase, std::int32_t amount) {
    auto* owner = static_cast<Ratio_Owner*>(self);
    // The divisor comes from the table chosen before the call.
    Ratio_Table* divisor_table = Select_Ratio_Table(owner);
    const float step = static_cast<float>(amount);
    if (increase == 0) {
        leaf::Scroll_Camera_TX(self, step * -1.0f);  // -1.0f at 0x14080080c
        Ratio_Table* table = Select_Ratio_Table(owner);
        const float moved = owner->Value_48 - step * table->Rate_38;
        owner->Value_48 = Clamp_Ratio_Value(moved, table->Min_30, table->Max_34);
        owner->Value_fc = owner->Value_fc - step / static_cast<float>(divisor_table->Divisor_ac);
    } else {
        leaf::Scroll_Camera_TX(self, step);
        Ratio_Table* table = Select_Ratio_Table(owner);
        const float moved = step * table->Rate_38 + owner->Value_48;
        owner->Value_48 = Clamp_Ratio_Value(moved, table->Min_30, table->Max_34);
        owner->Value_fc = step / static_cast<float>(divisor_table->Divisor_ac) + owner->Value_fc;
    }
    // 0.0f and 1.0f (0x1407ffaf8) as the original's clamp bounds.
    owner->Value_fc = Clamp_Ratio_Value(owner->Value_fc, 0.0f, 1.0f);
}
REIMPL_REPLACE(0x1402cf190, Advance_Ratio_Pair);

// ---- 0x1402aa300 -----------------------------------------------------------
// Original name unknown. Clears the pointer vector at +0x450 and appends every
// object in the list at +0x1d0 except the excluded object and null slots.
struct Listed_Owner_C {
    std::uint8_t Pad_0[0x1d0];
    Link_Node Sentinel_1d0;
    std::uint8_t Pad_1f0[0x450 - 0x1f0];
    DynamicVectorClass<void*> Result_450;
};
static_assert(offsetof(Listed_Owner_C, Sentinel_1d0) == 0x1d0);
static_assert(offsetof(Listed_Owner_C, Result_450) == 0x450);

DynamicVectorClass<void*>* Collect_Listed_Objects_Except(void* self, void* excluded) {
    auto* owner = static_cast<Listed_Owner_C*>(self);
    DynamicVectorClass<void*>* result = &owner->Result_450;
    result->ActiveCount = 0;
    Link_Node* sentinel = &owner->Sentinel_1d0;
    for (Link_Node* link = sentinel->Next_8; link != sentinel; link = link->Next_8) {
        void* object = Owner_Of_Link(link);
        if (object != excluded && object != nullptr) {
            Push_Pointer(result, object);
        }
    }
    return result;
}
REIMPL_REPLACE(0x1402aa300, Collect_Listed_Objects_Except);

// ---- 0x140282da0 -----------------------------------------------------------
// Original name unknown. Reads one level of chunks into the record at self. A
// null reader returns 0. Chunk id 0 holds micro chunks: micro ids 0, 1 and 2
// store a dword at self+0, +4 and +8, other micro ids are skipped. Chunk id 1
// is handed to leaf::Load_Object_Key_Record_CC at self+0x10. The result is 1
// ANDed with every micro and chunk close result and with the loader's result.
struct Chunk_Level_Record {
    std::uint32_t Dwords_0[3];
    std::uint8_t Pad_c[4];
    std::uint8_t Key_Record_10[1];  // the object at +0x10 is passed by address only
};
static_assert(offsetof(Chunk_Level_Record, Dwords_0) == 0);
static_assert(offsetof(Chunk_Level_Record, Key_Record_10) == 0x10);

std::uint8_t Read_Chunk_Level_Into_Record(void* self, ChunkReaderClass* reader) {
    if (reader == nullptr) {
        return 0;
    }
    auto* record = static_cast<Chunk_Level_Record*>(self);
    std::uint8_t all_ok = 1;
    while (reader->Open_Chunk()) {
        const std::uint32_t chunk_id = reader->Cur_Chunk_Id();
        if (chunk_id == 0) {
            while (reader->Open_Micro_Chunk()) {
                const std::uint32_t micro_id = reader->Cur_Micro_Chunk_Id();
                if (micro_id <= 2) {
                    reader->Read(&record->Dwords_0[micro_id], 4, nullptr);
                }
                all_ok &= static_cast<std::uint8_t>(reader->Close_Micro_Chunk());
            }
        } else if (chunk_id == 1) {
            all_ok &= static_cast<std::uint8_t>(leaf::Load_Object_Key_Record_CC(&record->Key_Record_10, reader));
        }
        all_ok &= static_cast<std::uint8_t>(reader->Close_Chunk());
    }
    return all_ok;
}
REIMPL_REPLACE(0x140282da0, Read_Chunk_Level_Into_Record);

}  // namespace
void* Find_First_Object_By_Type(void* owner,void* type,void* list){return Find_First_Listed_Object_By_Key(owner,type,static_cast<Link_List_Head*>(list));}
DynamicVectorClass<void*>* Collect_Objects_By_Owner_Id(void* owner,std::int32_t id) {
    return Collect_Listed_Objects_By_Id(owner,id);
}
}  // namespace leaf

namespace engine::production {
void* Player_Cost_Modifier_Entry(void* player,const void* type) {
    return leaf::Find_Or_Insert_Entry_230(player,reinterpret_cast<std::uint64_t>(type));
}
void* Player_Time_Modifier_Entry(void* player,const void* type) {
    return leaf::Find_Or_Insert_Entry_1f0(player,reinterpret_cast<std::uint64_t>(type));
}
}

void engine::camera::Update_Cursor_Target(void* motion,void* object) {
 leaf::Update_Cursor_Target(motion,object);
}
