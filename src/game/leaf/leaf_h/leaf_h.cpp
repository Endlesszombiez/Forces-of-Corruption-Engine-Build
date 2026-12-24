#include "game/story/name_registry.hpp"
#include "game/simulation/random_state.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"

#include <cstring>

#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_zi/leaf_api_zi.hpp"

namespace game {
// Recovered CRC-32 at 0x140215a30 (game/crc32.cpp).
std::uint32_t crc32_bytes(const void* source, std::uint32_t bytes, std::uint32_t previous) noexcept;
}  // namespace game

namespace leaf_h {

// 0x14041b450. Element `index` of the span, or null when index >= count.
// The count is (End - Begin) / 8 as a signed span, compared unsigned.
void* Pointer_Span_At_Or_Null(PointerSpanOwner* self, std::uint32_t index) {
    const auto span = static_cast<std::int64_t>(reinterpret_cast<std::intptr_t>(self->End_18) -
                                                reinterpret_cast<std::intptr_t>(self->Begin_10));
    const auto count = static_cast<std::uint64_t>(span >> 3);
    if (static_cast<std::uint64_t>(index) < count) {
        return self->Begin_10[index];
    }
    return nullptr;
}

// 0x14042f7a0. Slot numbers 1..76 only (index - 1 compared unsigned against
// 0x4c). Requires the sub-object and table to be non-null. True when the
// slot's flag byte is zero, or when Value_13c <= Value_8 (signed).
bool Slot_Flag_Clear_Or_Value_Ordered(SlotOwner* self, std::int32_t index) {
    const auto slot = static_cast<std::uint32_t>(index) - 1u;
    if (!(slot < 0x4cu)) {
        return false;
    }
    SlotSub* sub = self->Sub_28;
    if (sub == nullptr) {
        return false;
    }
    SlotTable* table = sub->Table_1e8;
    if (table == nullptr) {
        return false;
    }
    if (table->Flag_270[index] == 0) {
        return true;
    }
    return table->Value_13c[index] <= table->Value_8[index];
}

// 0x14042f8e0. Same slot range and null checks as above. True when the
// slot's Value_8 is zero or negative.
bool Slot_Value_Nonpositive(SlotOwner* self, std::int32_t index) {
    const auto slot = static_cast<std::uint32_t>(index) - 1u;
    if (!(slot < 0x4cu)) {
        return false;
    }
    SlotSub* sub = self->Sub_28;
    if (sub == nullptr) {
        return false;
    }
    SlotTable* table = sub->Table_1e8;
    if (table == nullptr) {
        return false;
    }
    return table->Value_8[index] <= 0;
}

// 0x140432710. The first argument (rcx) is not read by the original. Element
// `index` of the holder's array, or null when index >= Count.
void* Holder_Pointer_At_Or_Null(void*, PointerHolderOwner* self, std::uint32_t index) {
    const PointerArray* array = self->Array_c0;
    if (index < array->Count_18) {
        return array->Items_10[static_cast<std::int32_t>(index)];
    }
    return nullptr;
}

// 0x14045c3f0. Looks up a 32-bit hash of the string (CRC helper 0x140215a30
// with seed 0 over the byte length) in a tree at the global 0x140b30728 and
// returns the value stored for that hash. Returns 0 for a null string or a
// missing hash. This is an inline lower_bound walk; the header's Parent is
// the root, and the final test requires the candidate key to equal the hash.
std::uint32_t Hashed_Name_Value(const char* name) {
    if (name == nullptr) {
        return 0;
    }
    const auto length = static_cast<std::uint32_t>(std::strlen(name));
    const auto hash = game::crc32_bytes(name, length, 0);
    HashNode* header = *engine::story::Name_Registry_As<HashNode*>();
    HashNode* node = header->Parent_8;
    HashNode* candidate = header;
    while (node->IsNil_19 == 0) {
        if (node->Key_1c < hash) {
            node = node->Right_10;
        } else {
            candidate = node;
            node = node->Left_0;
        }
    }
    if (candidate->IsNil_19 == 0 && candidate->Key_1c <= hash && candidate != header) {
        return candidate->Value_20;
    }
    return 0;
}

// 0x14048cf20. Releases the object (helper 0x140391310 with dl = 1), then its
// child at +0x2b0 unless the child's flag byte at +0x337 is 0xff.
void Release_Self_And_Child(ReleasableObject* self) {
    if (self == nullptr) {
        return;
    }
    leaf::Destroy_Object_ZI(static_cast<void*>(self), true);
    ReleasableChild* child = self->Child_2b0;
    if (child != nullptr && child->Flag_337 != 0xff) {
        leaf::Destroy_Object_ZI(static_cast<void*>(child), true);
    }
}

// 0x14048e290. False for a null object. Otherwise forwards the object with
// the owner's two values and the addresses of its two blocks to 0x14039f300.
bool Test_Object_Against_Owner(PairFieldsOwner* self, void* object) {
    if (object == nullptr) {
        return false;
    }
    return leaf::Mask_Pair_Filter(object, self->Value_60, static_cast<void*>(self->Block_68), self->Value_88,
                                  static_cast<void*>(self->Block_90));
}

// 0x1404ad4c0. Sets id 0x3fffff (an unset marker in the original), zero
// pointer, then the given value and int. A non-null source overwrites the id
// with its int at +0x50 and the pointer with its value at +0x298.
RecordKey* Key_Init_From_Source(RecordKey* self, const RecordSource* source, std::uint64_t value_10,
                                std::int32_t value_18) {
    self->Id_0 = 0x3fffff;
    self->Ptr_8 = 0;
    self->Value_10 = value_10;
    self->Value_18 = value_18;
    if (source != nullptr) {
        self->Id_0 = source->Field_50;
        self->Ptr_8 = source->Field_298;
    }
    return self;
}

// 0x1404ad350. True when (First + Second) is at most the global limit's
// int at +0x10, or at most 0 when the global object pointer is null.
bool Span_Sum_Within_Global_Limit(const IntSpan* span) {
    const auto sum = static_cast<std::int32_t>(static_cast<std::uint32_t>(span->Second_4) +
                                               static_cast<std::uint32_t>(span->First_0));
    const LimitObject* limit = *engine::modes::Manager_Field<LimitObject*,0x38>();
    if (limit == nullptr) {
        return sum <= 0;
    }
    return sum <= limit->Limit_10;
}

// 0x1404ad550. Ids and +8 values must match. Each +0x10 value matches if it is
// the wildcard -2 on either side; otherwise the two must be equal.
bool Record_Key_Equal(const RecordKey* a, const RecordKey* b) {
    constexpr std::uint64_t kWildcard = 0xfffffffffffffffeull;
    if (a->Id_0 != b->Id_0 || a->Ptr_8 != b->Ptr_8) {
        return false;
    }
    if (a->Value_10 == kWildcard || b->Value_10 == kWildcard) {
        return true;
    }
    return a->Value_10 == b->Value_10;
}

// 0x1404ad580. Exact negation of Record_Key_Equal.
bool Record_Key_Not_Equal(const RecordKey* a, const RecordKey* b) {
    return !Record_Key_Equal(a, b);
}

// Raw-storage facade for 0x1404ad580. Preserve conditional field reads and avoid
// assuming that either input contains an aligned, live RecordKey object.
bool Record_Key_Not_Equal_Raw(const void* a, const void* b) {
    const auto* first = static_cast<const unsigned char*>(a);
    const auto* second = static_cast<const unsigned char*>(b);
    std::uint32_t second_id, first_id;
    std::memcpy(&second_id, second, sizeof(second_id));
    std::memcpy(&first_id, first, sizeof(first_id));
    if (first_id != second_id) return true;
    std::uint64_t second_pointer, first_pointer;
    std::memcpy(&second_pointer, second + 8, sizeof(second_pointer));
    std::memcpy(&first_pointer, first + 8, sizeof(first_pointer));
    if (first_pointer != second_pointer) return true;
    constexpr std::uint64_t wildcard = 0xfffffffffffffffeull;
    std::uint64_t first_value;
    std::memcpy(&first_value, first + 0x10, sizeof(first_value));
    if (first_value == wildcard) return false;
    std::uint64_t second_value;
    std::memcpy(&second_value, second + 0x10, sizeof(second_value));
    return second_value != wildcard && first_value != second_value;
}

bool Record_Key_Equal_Raw(const void* a, const void* b) {
    return !Record_Key_Not_Equal_Raw(a,b);
}

// 0x140532480. Random float between a and b using the LCG at global 0x140a13e24:
// seed = seed * 1103515245 + 3039 (32-bit), then ((seed >> 10) & 0x7fff) / 32767.
// The bounds are swapped when a > b; an unordered compare keeps a as the lower
// bound, as the original's jbe does.
float Random_Float_Between(float a, float b) {
    float lo = a;
    float hi = b;
    if (a > b) {
        lo = b;
        hi = a;
    }
    std::int32_t& seed = *engine::simulation::Random_State_Field<std::int32_t>();
    seed = static_cast<std::int32_t>(static_cast<std::uint32_t>(seed) * 1103515245u + 3039u);
    const std::uint32_t bits = (static_cast<std::uint32_t>(seed) >> 10) & 0x7fffu;
    const float t = static_cast<float>(static_cast<std::int64_t>(bits)) / 32767.0f;
    return t * (hi - lo) + lo;
}

// 0x1405324d0. Random float in [0, 1] from the same LCG as above (seed at
// 0x140a13e24, multiplier 1103515245, increment 3039, divisor 32767.0f).
float Random_Unit() {
    std::int32_t& seed = *engine::simulation::Random_State_Field<std::int32_t>();
    seed = static_cast<std::int32_t>(static_cast<std::uint32_t>(seed) * 1103515245u + 3039u);
    const std::uint32_t bits = (static_cast<std::uint32_t>(seed) >> 10) & 0x7fffu;
    return static_cast<float>(static_cast<std::int64_t>(bits)) / 32767.0f;
}

// 0x14054e450. Copy assignment of a 13-dword record (MFC CMFCToolTipInfo
// operator= in the original's signature). Returns this.
ToolTipInfo* ToolTipInfo_Assign(ToolTipInfo* self, const ToolTipInfo* other) {
    for (std::size_t i = 0; i < 13; ++i) {
        self->Words[i] = other->Words[i];
    }
    return self;
}

// 0x14054e4a0. Copies the first vector from `first` and the second from
// `second`, then zeroes the middle fields and sets the 0x3fffff sentinel at
// +0x2c (a qword store in the original, so the dword at +0x30 is zero).
Record52* Construct_Record52(Record52* self, const std::uint32_t* first, const std::uint32_t* second) {
    for (std::size_t i = 0; i < 3; ++i) {
        self->First_0[i] = first[i];
        self->Second_c[i] = second[i];
    }
    for (std::uint32_t& d : self->Zero_18) {
        d = 0;
    }
    self->Zero_28 = 0;
    self->Sentinel_2c = 0x3fffff;
    self->Zero_30 = 0;
    return self;
}

// 0x14054e620. Zeroes the first seven qwords, sets the dword at +0x38 from the
// global at 0x140b0a320, then zeroes the dword at +0x3c, the dword at +0x40
// and the byte at +0x44.
DefaultRecord* Init_Default_Record(DefaultRecord* self) {
    for (std::uint64_t& q : self->Zero_0) {
        q = 0;
    }
    self->Default_38 = *engine::simulation::Synchronizer_Field<std::int32_t,0x0>();
    self->Zero_3c = 0;
    self->Zero_40 = 0;
    self->Zero_44 = 0;
    return self;
}

// 0x1405c5910. The element count is (End - Begin) / 52. True when the
// vector is empty or Cursor + 1 is at or past the count (unsigned compare).
bool Cursor_At_Last_Or_Empty(Entries52Owner* self) {
    const auto span = static_cast<std::int64_t>(reinterpret_cast<std::intptr_t>(self->End_20) -
                                                reinterpret_cast<std::intptr_t>(self->Begin_18));
    // The original sums (int)(span / 52) with the sign of span and its negation,
    // which cancel: the result is the 32-bit quotient.
    const auto count = static_cast<std::uint32_t>(static_cast<std::int32_t>(span / 0x34));
    if (count != 0) {
        const auto next = static_cast<std::uint32_t>(self->Cursor_60) + 1u;
        if (next < count) {
            return false;
        }
    }
    return true;
}

// 0x1405c8a30. Zeroes qwords 0..0x20 and 0x30, the dword at 0x38 and the qword
// at 0x40, and sets the 0x3fffff sentinels at +0x28 and +0x2c. The dword at
// +0x3c is not written.
SentinelRecord* Init_Sentinel_Record(SentinelRecord* self) {
    for (std::uint64_t& q : self->Zero_0) {
        q = 0;
    }
    self->Sentinel_28 = 0x3fffff;
    self->Sentinel_2c = 0x3fffff;
    self->Zero_30 = 0;
    self->Zero_38 = 0;
    self->Zero_40 = 0;
    return self;
}

}  // namespace leaf_h

namespace leaf {

// Entry points for other recovered code: untyped object parameters.
bool Slot_Flag_Clear_Or_Value_Ordered(void* owner, std::int32_t index) {
    return leaf_h::Slot_Flag_Clear_Or_Value_Ordered(static_cast<leaf_h::SlotOwner*>(owner), index);
}
bool Slot_Value_Nonpositive(void* owner, std::int32_t index) {
    return leaf_h::Slot_Value_Nonpositive(static_cast<leaf_h::SlotOwner*>(owner), index);
}
void* Key_Init_From_Source(void* key, const void* source, std::uint64_t value_10, std::int32_t value_18) {
    return leaf_h::Key_Init_From_Source(static_cast<leaf_h::RecordKey*>(key),
                                        static_cast<const leaf_h::RecordSource*>(source), value_10, value_18);
}
void* Init_Default_Record(void* self) {
    return leaf_h::Init_Default_Record(static_cast<leaf_h::DefaultRecord*>(self));
}

}  // namespace leaf

REIMPL_REPLACE(0x14041b450, leaf_h::Pointer_Span_At_Or_Null);
REIMPL_REPLACE(0x14042f7a0, leaf::Slot_Flag_Clear_Or_Value_Ordered);
REIMPL_REPLACE(0x14042f8e0, leaf::Slot_Value_Nonpositive);
REIMPL_REPLACE(0x140432710, leaf_h::Holder_Pointer_At_Or_Null);
REIMPL_REPLACE(0x14045c3f0, leaf_h::Hashed_Name_Value);
REIMPL_REPLACE(0x14048cf20, leaf_h::Release_Self_And_Child);
REIMPL_REPLACE(0x14048e290, leaf_h::Test_Object_Against_Owner);
REIMPL_REPLACE(0x1404ad350, leaf_h::Span_Sum_Within_Global_Limit);
REIMPL_REPLACE(0x1404ad4c0, leaf::Key_Init_From_Source);
REIMPL_REPLACE(0x1404ad550, leaf_h::Record_Key_Equal);
REIMPL_REPLACE(0x1404ad580, leaf_h::Record_Key_Not_Equal);
REIMPL_REPLACE(0x140532480, leaf_h::Random_Float_Between);
REIMPL_REPLACE(0x1405324d0, leaf_h::Random_Unit);
REIMPL_REPLACE(0x14054e450, leaf_h::ToolTipInfo_Assign);
REIMPL_REPLACE(0x14054e4a0, leaf_h::Construct_Record52);
REIMPL_REPLACE(0x14054e620, leaf::Init_Default_Record);
REIMPL_REPLACE(0x1405c5910, leaf_h::Cursor_At_Last_Or_Empty);
REIMPL_REPLACE(0x1405c8a30, leaf_h::Init_Sentinel_Record);
