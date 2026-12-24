#include "game/ai/hint_sets.hpp"
// Leaf group jm: routines skipped by earlier rounds whose callees are now all
// recovered or skipped with a stated reason (READY_ROUND.txt). Original names
// are unknown for most of them; the names describe the behaviour. See REPORT.txt
// for every address.

#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_jm/leaf_api_jm.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"

#include <cmath>
#include <cstddef>
#include <cstdint>
#include <string>

// Recovered elsewhere and called directly (not declared in a shared header).
std::int64_t Name_Hash_Schrage(std::uint64_t, const std::string* name);  // 0x14011f9c0
float Wrap_Degrees_180(float angle);                                     // 0x14020b6d0
namespace leaf {
std::int32_t Clamped_Count_Gap(void* self);  // 0x1404c0dc0 (leaf_af)
}

namespace {

// ---- 0x1405080d0 / 0x140538460: keyed hashed map lookup ---------------------

// Node of the keyed map: link at +8 (toward the bucket's first node), key dword
// at +0x10, value pointer at +0x18.
struct Int_Node_JM {
    std::uint8_t Pad_00[8];
    Int_Node_JM* Link_08;
    std::uint32_t Key_10;
    std::uint8_t Pad_14[4];
    void* Value_18;
};
static_assert(offsetof(Int_Node_JM, Link_08) == 0x8);
static_assert(offsetof(Int_Node_JM, Key_10) == 0x10);
static_assert(offsetof(Int_Node_JM, Value_18) == 0x18);

// Bucket of the map: first and last node of the bucket's range (16 bytes).
struct Int_Bucket_JM {
    Int_Node_JM* First_00;
    Int_Node_JM* Last_08;
};
static_assert(sizeof(Int_Bucket_JM) == 0x10);

// Bucket index: key ^ 0xdeadbeef (bit 31 cleared), reduced modulo 2^31-1 with
// Schrage's method (q = x / 127773, r = x % 127773, 16807 * r - 2836 * q, add
// 0x7fffffff when negative). The division by 127773 is the multiply-high form.
std::int32_t Schrage_Hash_JM(std::uint32_t key) {
    const std::uint32_t x = (key ^ 0xdeadbeefu) & 0x7fffffffu;
    const std::uint32_t high = static_cast<std::uint32_t>((std::uint64_t{0x69c16bdu} * x) >> 32);
    const std::uint32_t q = (((x - high) >> 1) + high) >> 16;
    const std::uint32_t r = x - q * 0x1f31du;
    const std::int32_t t = static_cast<std::int32_t>(16807u * r - 2836u * q);
    const std::uint32_t h = t < 0 ? static_cast<std::uint32_t>(t) + 0x7fffffffu : static_cast<std::uint32_t>(t);
    return static_cast<std::int32_t>(h);
}

// Walks the bucket selected by the hash. The bucket is a run of nodes sorted by
// key, from First to Last; the search steps backwards from Last while the key is
// smaller and accepts only an exact key match. Returns the node or nullptr (head).
Int_Node_JM* Find_Int_Node_JM(Int_Node_JM* head, Int_Bucket_JM* buckets, std::uint64_t mask, std::uint32_t key) {
    const std::uint64_t index = static_cast<std::uint64_t>(static_cast<std::int64_t>(Schrage_Hash_JM(key))) & mask;
    Int_Bucket_JM* bucket = &buckets[index];
    Int_Node_JM* it = bucket->Last_08;
    if (it == head) return nullptr;
    Int_Node_JM* first = bucket->First_00;
    if (it->Key_10 > key) {
        for (;;) {
            if (it == first) return nullptr;
            it = it->Link_08;
            if (!(key < it->Key_10)) break;
        }
    }
    if (it->Key_10 < key) return nullptr;
    if (it == head) return nullptr;
    return it;
}

// Map object with the head at +0x40, buckets at +0x50 and mask at +0x68.
struct Int_Map_Owner_JM {
    std::uint8_t Pad_00[0x40];
    Int_Node_JM* Head_40;
    std::uint8_t Pad_48[0x50 - 0x48];
    Int_Bucket_JM* Buckets_50;
    std::uint8_t Pad_58[0x68 - 0x58];
    std::uint64_t Mask_68;
};
static_assert(offsetof(Int_Map_Owner_JM, Head_40) == 0x40);
static_assert(offsetof(Int_Map_Owner_JM, Buckets_50) == 0x50);
static_assert(offsetof(Int_Map_Owner_JM, Mask_68) == 0x68);

// Map object with the head at +0x18, buckets at +0x28 and mask at +0x40.
struct Int_Map_Owner_Alt_JM {
    std::uint8_t Pad_00[0x18];
    Int_Node_JM* Head_18;
    std::uint8_t Pad_20[0x28 - 0x20];
    Int_Bucket_JM* Buckets_28;
    std::uint8_t Pad_30[0x40 - 0x30];
    std::uint64_t Mask_40;
};
static_assert(offsetof(Int_Map_Owner_Alt_JM, Head_18) == 0x18);
static_assert(offsetof(Int_Map_Owner_Alt_JM, Buckets_28) == 0x28);
static_assert(offsetof(Int_Map_Owner_Alt_JM, Mask_40) == 0x40);

// Object whose int key sits at +0x50 (used by the object-keyed lookup).
struct Keyed_Object_50_JM {
    std::uint8_t Pad_00[0x50];
    std::int32_t Key_50;
};
static_assert(offsetof(Keyed_Object_50_JM, Key_50) == 0x50);

// ---- 0x1404d3c60: object-keyed node search with a flag -----------------------

// Object whose signed key sits at +0x50. Node values are compared against it.
struct Flag_Object_JM {
    std::uint8_t Pad_00[0x50];
    std::int32_t Key_50;
};
static_assert(offsetof(Flag_Object_JM, Key_50) == 0x50);

// Node: link at +8, owning object at +0x10, value qword at +0x30.
struct Flag_Node_JM {
    std::uint8_t Pad_00[8];
    Flag_Node_JM* Link_08;
    Flag_Object_JM* Object_10;
    std::uint8_t Pad_18[0x30 - 0x18];
    std::uint64_t Value_30;
};
static_assert(offsetof(Flag_Node_JM, Link_08) == 0x8);
static_assert(offsetof(Flag_Node_JM, Object_10) == 0x10);
static_assert(offsetof(Flag_Node_JM, Value_30) == 0x30);

struct Flag_Bucket_JM {
    Flag_Node_JM* First_00;
    Flag_Node_JM* Last_08;
};
static_assert(sizeof(Flag_Bucket_JM) == 0x10);

// Map: head at +8, buckets at +0x18, mask at +0x30.
struct Flag_Map_JM {
    std::uint8_t Pad_00[8];
    Flag_Node_JM* Head_08;
    std::uint8_t Pad_10[0x18 - 0x10];
    Flag_Bucket_JM* Buckets_18;
    std::uint8_t Pad_20[0x30 - 0x20];
    std::uint64_t Mask_30;
};
static_assert(offsetof(Flag_Map_JM, Head_08) == 0x8);
static_assert(offsetof(Flag_Map_JM, Buckets_18) == 0x18);
static_assert(offsetof(Flag_Map_JM, Mask_30) == 0x30);

// Owner whose map pointer is at +0x40.
struct Flag_Map_Owner_JM {
    std::uint8_t Pad_00[0x40];
    Flag_Map_JM* Map_40;
};
static_assert(offsetof(Flag_Map_Owner_JM, Map_40) == 0x40);

// ---- 0x1404de190: lookup in the global string set --------------------------

// Node of the global name set: link at +8, key string at +0x10, value at +0x30.
struct Name_Node_JM {
    std::uint8_t Pad_00[8];
    Name_Node_JM* Link_08;
    std::uint8_t Key_10[0x20];  // game std::string (0x20 bytes)
    std::uint8_t Payload_30[8];
};
static_assert(offsetof(Name_Node_JM, Link_08) == 0x8);
static_assert(offsetof(Name_Node_JM, Key_10) == 0x10);
static_assert(offsetof(Name_Node_JM, Payload_30) == 0x30);

struct Name_Bucket_JM {
    Name_Node_JM* First_00;
    Name_Node_JM* Last_08;
};
static_assert(sizeof(Name_Bucket_JM) == 0x10);

// ---- 0x1404f9d50: detach from a cell grid ------------------------------------

// One grid cell: 0x48-byte intrusive membership record.
struct Cell_Element_JM {
    std::uint8_t Pad_00[0x48];
};
static_assert(sizeof(Cell_Element_JM) == 0x48);

// Grid: cells at +0, width at +8, height at +0xc, a flag byte at +0x34.
struct Cell_Grid_JM {
    Cell_Element_JM* Cells_00;
    std::int32_t Width_08;
    std::int32_t Height_0c;
    std::uint8_t Pad_10[0x34 - 0x10];
    std::uint8_t Flag_34;
};
static_assert(offsetof(Cell_Grid_JM, Width_08) == 0x8);
static_assert(offsetof(Cell_Grid_JM, Height_0c) == 0xc);
static_assert(offsetof(Cell_Grid_JM, Flag_34) == 0x34);

// Cached cell pairs (x, y) at +0x1c4 and +0x1cc of the cache object.
struct Cell_Cache_JM {
    std::uint8_t Pad_00[0x1c4];
    std::int32_t X_1c4;
    std::int32_t Y_1c4;
    std::int32_t X_1cc;
    std::int32_t Y_1cc;
};
static_assert(offsetof(Cell_Cache_JM, X_1c4) == 0x1c4);
static_assert(offsetof(Cell_Cache_JM, X_1cc) == 0x1cc);

// Owner: cache pointer at +0xa8, the membership subobject at +0x18, and an
// alternative owner pointer at +0x2b0 that is used when it is not null.
struct Cell_Owner_JM {
    std::uint8_t Pad_00[0x18];
    std::uint8_t Subobject_18[0xa8 - 0x18];
    Cell_Cache_JM* Cache_a8;
    std::uint8_t Pad_b0[0x2b0 - 0xb0];
    Cell_Owner_JM* Redirect_2b0;
};
static_assert(offsetof(Cell_Owner_JM, Subobject_18) == 0x18);
static_assert(offsetof(Cell_Owner_JM, Cache_a8) == 0xa8);
static_assert(offsetof(Cell_Owner_JM, Redirect_2b0) == 0x2b0);

// ---- 0x1405ad5a0: heading turn toward a position -----------------------------

// Owner with the position-like vector (three floats) at +0x84.
struct Heading_Owner_JM {
    std::uint8_t Pad_00[0x84];
    float Vector_84[3];
};
static_assert(offsetof(Heading_Owner_JM, Vector_84) == 0x84);

// Turner object: owner pointer at +0x28.
struct Heading_Turner_JM {
    std::uint8_t Pad_00[0x28];
    Heading_Owner_JM* Owner_28;
};
static_assert(offsetof(Heading_Turner_JM, Owner_28) == 0x28);

// ---- 0x1404c0f40: per-index code table ----------------------------------------

// Byte codes at +0, saturating use counts (uint16) at +8, a secondary byte at
// +0x10 that receives the gap count, and the element count at +0x20.
struct Index_Code_Table_JM {
    std::uint8_t* Code_00;
    std::uint16_t* Use_08;
    std::uint8_t* Gap_10;
    std::uint8_t Pad_18[0x20 - 0x18];
    std::int32_t Count_20;
};
static_assert(offsetof(Index_Code_Table_JM, Count_20) == 0x20);

// ---- 0x1404f5800: tilt limit choice --------------------------------------------

struct Tilt_Limits_JM {
    std::uint8_t Pad_00[0x3c];
    float Field_3c;
    float Field_40;
    float Field_44;
};
static_assert(offsetof(Tilt_Limits_JM, Field_3c) == 0x3c);
static_assert(offsetof(Tilt_Limits_JM, Field_40) == 0x40);
static_assert(offsetof(Tilt_Limits_JM, Field_44) == 0x44);

struct Tilt_Table_JM {
    std::uint8_t Pad_00[0x10];
    std::int32_t Count_10;
};
static_assert(offsetof(Tilt_Table_JM, Count_10) == 0x10);

struct Tilt_Owner_JM {
    std::uint8_t Pad_00[0x108];
    Tilt_Limits_JM* Limits_108;
    std::uint8_t Pad_110[0x2d0 - 0x110];
    Tilt_Table_JM* Table_2d0;
};
static_assert(offsetof(Tilt_Owner_JM, Limits_108) == 0x108);
static_assert(offsetof(Tilt_Owner_JM, Table_2d0) == 0x2d0);

struct Tilt_Self_JM {
    std::uint8_t Pad_00[0x28];
    Tilt_Owner_JM* Owner_28;
};
static_assert(offsetof(Tilt_Self_JM, Owner_28) == 0x28);

// ---- 0x14054e130: move 0x34-byte records ------------------------------------

// Record of 13 dwords (0x34 bytes), copied dword by dword in order.
struct Record_34_JM {
    std::uint32_t Dwords[13];
};
static_assert(sizeof(Record_34_JM) == 0x34);

// ---- 0x14052cad0: member block reset ----------------------------------------

// Game string at +0 (size +0x10, capacity +0x18), vectors at +0x28 and +0x40,
// a flag byte at +0x58.
struct Member_Block_JM {
    statics::GameString Name_00;
    std::uint8_t Pad_20[0x28 - 0x20];
    std::uint8_t Vector_28[0x18];
    std::uint8_t Vector_40[0x18];
    std::uint8_t Flag_58;
};
static_assert(offsetof(Member_Block_JM, Vector_28) == 0x28);
static_assert(offsetof(Member_Block_JM, Vector_40) == 0x40);
static_assert(offsetof(Member_Block_JM, Flag_58) == 0x58);

}  // namespace

namespace leaf {

// ---- 0x1405080d0: value of the record with an int key ------------------------
void* Find_Int_Keyed_Value_JM(void* self, std::uint32_t key) {
    auto* owner = static_cast<Int_Map_Owner_JM*>(self);
    Int_Node_JM* node = Find_Int_Node_JM(owner->Head_40, owner->Buckets_50, owner->Mask_68, key);
    return node != nullptr ? node->Value_18 : nullptr;
}

// ---- 0x140538460: value of the record whose key is the object's +0x50 dword --
void* Find_Int_Keyed_Value_By_Object_JM(void* self, const void* object) {
    if (object == nullptr) return nullptr;
    auto* owner = static_cast<Int_Map_Owner_Alt_JM*>(self);
    const auto* keyed = static_cast<const Keyed_Object_50_JM*>(object);
    Int_Node_JM* node =
        Find_Int_Node_JM(owner->Head_18, owner->Buckets_28, owner->Mask_40, static_cast<std::uint32_t>(keyed->Key_50));
    return node != nullptr ? node->Value_18 : nullptr;
}

// ---- 0x14054e130: move 0x34-byte records forward, returns the destination end
void* Move_Records_34_JM(void* first, void* last, void* destination) {
    auto* source = static_cast<Record_34_JM*>(first);
    auto* end = static_cast<Record_34_JM*>(last);
    auto* out = static_cast<Record_34_JM*>(destination);
    for (; source != end; ++source, ++out) {
        for (std::size_t k = 0; k < 13; ++k) out->Dwords[k] = source->Dwords[k];
    }
    return out;
}

// ---- 0x1404d3c60: node of the object's key whose value (or flag) matches ------
// The bucket is selected by key ^ 0xdeadbeef. The search steps backwards from the
// last node while the key is smaller (signed compare). A match needs an equal
// key; then the flag or the value compare decides.
bool Find_Object_Keyed_Node_Flag_JM(void* self, void* object, std::uint64_t value, std::uint8_t flag) {
    auto* map = static_cast<Flag_Map_Owner_JM*>(self)->Map_40;
    Flag_Node_JM* head = map->Head_08;
    const auto* keyed = static_cast<const Flag_Object_JM*>(object);
    const std::int32_t key = keyed->Key_50;
    const std::uint64_t index =
        (static_cast<std::uint64_t>(static_cast<std::int64_t>(key)) ^ std::uint64_t{0xdeadbeefu}) & map->Mask_30;
    Flag_Bucket_JM* bucket = &map->Buckets_18[index];

    Flag_Node_JM* found = head;
    Flag_Node_JM* it = bucket->Last_08;
    if (it != head) {
        std::int32_t node_key = it->Object_10->Key_50;
        bool stopped = false;
        while (key < node_key) {
            if (it == bucket->First_00) {
                stopped = true;
                break;
            }
            it = it->Link_08;
            node_key = it->Object_10->Key_50;
        }
        if (!stopped && key <= node_key) found = it;
    }
    if (found != head && (flag != 0 || found->Value_30 == value)) return true;
    return false;
}

// ---- 0x1404de190: payload of the global name-set entry with this key ----------
void* Find_Global_Name_Entry_JM(void* key) {return engine::ai::Find_Hint_Set(key);}

// ---- 0x1404f9d50: remove the object from its cached cell --------------------
// The cached cell pair is chosen by the grid flag; a valid pair detaches the
// owner's membership from that cell and marks the pair as -1 (cleared).
void Detach_Cell_Element_JM(void* self, void* owner_argument) {
    auto* grid = static_cast<Cell_Grid_JM*>(self);
    auto* owner = static_cast<Cell_Owner_JM*>(owner_argument);
    if (owner == nullptr) return;
    if (owner->Redirect_2b0 != nullptr) owner = owner->Redirect_2b0;
    Cell_Cache_JM* cache = owner->Cache_a8;
    if (cache == nullptr) return;

    const bool flagged = grid->Flag_34 != 0;
    const std::int32_t x = flagged ? cache->X_1c4 : cache->X_1cc;
    const std::int32_t y = flagged ? cache->Y_1c4 : cache->Y_1cc;
    if (x < 0 || x >= grid->Width_08 || y < 0 || y >= grid->Height_0c) return;

    const std::int64_t cell_index = static_cast<std::int64_t>(grid->Width_08 * y + x);
    leaf::Detach_Intrusive_Membership_BP(&grid->Cells_00[cell_index], owner->Subobject_18);
    if (flagged) {
        cache->X_1c4 = -1;
        cache->Y_1c4 = -1;
        return;
    }
    cache->X_1cc = -1;
    cache->Y_1cc = -1;
}

// ---- 0x1405ad5a0: turn the heading toward the owner's vector ----------------
// Subtracts the owner vector from the given position (Euler), wraps the z
// difference to +-180, then moves *heading by it, limited by the old value. The
// owner position is set to (0, 0, wrapped new heading).
void Turn_Owner_Heading_JM(void* self, const float* position, float* heading) {
    auto* turner = static_cast<Heading_Turner_JM*>(self);
    Heading_Owner_JM* owner = turner->Owner_28;
    float offset[3] = {owner->Vector_84[0], owner->Vector_84[1], owner->Vector_84[2]};
    float delta[3];
    leaf::Subtract_Euler_Once_CE(position, delta, offset);

    const float difference = Wrap_Degrees_180(delta[2]);
    const float old_heading = *heading;
    const float offset_z = offset[2];
    float new_heading = 0.0f;
    float value;
    if (difference > 0.0f) {
        if (difference > old_heading) {
            value = old_heading + offset_z;
        } else {
            new_heading = old_heading - difference;
            value = offset_z + difference;
        }
    } else {
        const float negated = -difference;
        if (negated > old_heading) {
            value = offset_z - old_heading;
        } else {
            new_heading = old_heading + difference;
            value = offset_z + difference;
        }
    }
    *heading = new_heading;

    float position_out[3] = {0.0f, 0.0f, leaf::Wrap_Degrees_To_0_360(value)};
    leaf::Set_Object_Position_Pair(owner, position_out);
}

// ---- 0x1404c0f40: record a code for an index --------------------------------
// The byte code is set once (0xef for zero, a scaled value for 1..15, 0xff/0 for
// 16..0xee); the gap count is then taken from Clamped_Count_Gap. The use counter
// saturates at 0xffff.
// ---- 0x1404f5800: limit value (0, 90 or -90) for an angle -------------------
float Choose_Tilt_Limit_JM(void* self, float angle) {
    auto* owner = static_cast<Tilt_Self_JM*>(self)->Owner_28;
    Tilt_Table_JM* table = owner->Table_2d0;
    if (table == nullptr || table->Count_10 == 0) return 0.0f;

    Tilt_Limits_JM* limits = owner->Limits_108;
    const float wrapped = Wrap_Degrees_180(angle);
    float result = 0.0f;
    float bound = limits->Field_3c;
    if (limits->Field_3c < limits->Field_44) {
        result = 90.0f;
        bound = limits->Field_44;
    }
    if (bound < limits->Field_40 ||
        (limits->Field_40 == bound && result != 0.0f &&
         std::fabs(Wrap_Degrees_180(90.0f - wrapped)) < std::fabs(wrapped))) {
        result = -90.0f;
    }
    return result;
}

// ---- 0x14052cad0: reset a member block (two vectors, then the string) -------
void Reset_Member_Block_JM(void* self) {
    auto* block = static_cast<Member_Block_JM*>(self);
    block->Flag_58 = 0;
    Tidy_Vector_Of_Strings_IY(block->Vector_40);
    Tidy_Vector_Of_Strings_IY(block->Vector_28);
    statics::Tidy_Game_String(&block->Name_00);  // frees the heap buffer, leaves it empty
}

}  // namespace leaf

REIMPL_REPLACE(0x1405080d0, leaf::Find_Int_Keyed_Value_JM);
REIMPL_REPLACE(0x140538460, leaf::Find_Int_Keyed_Value_By_Object_JM);
REIMPL_REPLACE(0x14054e130, leaf::Move_Records_34_JM);
REIMPL_REPLACE(0x1404d3c60, leaf::Find_Object_Keyed_Node_Flag_JM);
REIMPL_REPLACE(0x1404de190, leaf::Find_Global_Name_Entry_JM);
REIMPL_REPLACE(0x1404f9d50, leaf::Detach_Cell_Element_JM);
REIMPL_REPLACE(0x1405ad5a0, leaf::Turn_Owner_Heading_JM);

REIMPL_REPLACE(0x1404f5800, leaf::Choose_Tilt_Limit_JM);
REIMPL_REPLACE(0x14052cad0, leaf::Reset_Member_Block_JM);
