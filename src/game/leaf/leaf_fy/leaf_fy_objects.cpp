#include "game/foundation/last_formation_order.hpp"
#include "game/config/game_constants.hpp"
#include "game/foundation/string_case.hpp"
// Leaf group fy: small routines on object fields and tables. Original names are
// unknown for all of them; the names describe what each routine does.

#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_gf/leaf_api_gf.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/collision/collision_common.hpp"
#include "game/core/debug.hpp"
#include "game/leaf/leaf_fy/leaf_api_fy.hpp"
#include "game/statics/static_templates.hpp"

#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_cv/leaf_api_cv.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_ri/leaf_api_ri.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"

// Recovered entry points of other groups, called directly (not forwarded).
namespace leaf {
float Set_Clamped_Scalar_0_To_Limit(void* self, float value);  // leaf_s, 0x140387ca0
std::int32_t Current_Pointer_Field_4C(void* list);             // leaf_c, 0x140294a70
float Find_Type_Pair_Multiplier_CV(void* self, std::int32_t row_key, std::int32_t column_key);  // leaf_cv, 0x1402c7d80
}  // namespace leaf

namespace leaf {
namespace {

// ---- 0x1403f2dd0 -----------------------------------------------------------
// Original name unknown. Writes a bit cursor {address, bit} to out. The address
// is the input's first qword and the bit starts at 0 (the input's qword at +8
// is never read). The input's qword at +0x18 is a signed bit delta: the address
// moves by 4 * floor(delta / 32) bytes and the bit becomes delta & 31. Returns out.
struct Bit_Cursor_Input {
    std::uint64_t Address_0;
    std::uint8_t Pad_8[0x18 - 0x08];
    std::int64_t Delta_18;
};
static_assert(offsetof(Bit_Cursor_Input, Delta_18) == 0x18);

struct Bit_Cursor {
    std::uint64_t Address_0;
    std::uint64_t Bit_8;
};
static_assert(sizeof(Bit_Cursor) == 0x10);

// ---- 0x14041b600 -----------------------------------------------------------
// Original name unknown. Scans the 0x68-byte records of [+0xf8, +0x100) from the
// last to the first and returns the first one (highest index) whose int at +0x24
// is 3. Without one it returns the static at 0x140a28b10. The index is always
// below the count, so the out-of-range branch (static 0x140a28950) is the
// record the original would read there.
struct Kind_Record {
    std::uint8_t Pad_0[0x24];
    std::int32_t Kind_24;
    std::uint8_t Pad_28[0x68 - 0x28];
};
static_assert(sizeof(Kind_Record) == 0x68);
static_assert(offsetof(Kind_Record, Kind_24) == 0x24);

struct Kind_Record_Owner {
    std::uint8_t Pad_0[0xf8];
    Kind_Record* Begin_f8;
    Kind_Record* End_100;
};
static_assert(offsetof(Kind_Record_Owner, Begin_f8) == 0xf8);
static_assert(offsetof(Kind_Record_Owner, End_100) == 0x100);

// ---- 0x1403f8520 -----------------------------------------------------------
// Original name unknown. Counts the entries of the table at owner+0xb8 whose
// item (entry +0x18) passes 0x14039a2c0(item, owner_of_index, 0). The owner is
// collision::Find_Owner_By_Index(global 0x140a16fd0, owner+0x58), looked up
// again for each entry. Returns the count of matches (0 without a table).
struct Match_Record {
    std::uint8_t Pad_0[0x18];
    void* Item_18;
};
static_assert(sizeof(Match_Record) == 0x20);

struct Match_Table {
    std::uint8_t Pad_0[0x58];
    Match_Record* Records_58;
    std::int32_t Count_60;
};
static_assert(offsetof(Match_Table, Records_58) == 0x58);
static_assert(offsetof(Match_Table, Count_60) == 0x60);

struct Match_Owner {
    std::uint8_t Pad_0[0x58];
    std::int32_t Index_58;
    std::uint8_t Pad_5c[0xb8 - 0x5c];
    Match_Table* Table_b8;
};
static_assert(offsetof(Match_Owner, Index_58) == 0x58);
static_assert(offsetof(Match_Owner, Table_b8) == 0xb8);

// ---- 0x1403b7b60 -----------------------------------------------------------
// Original name unknown. Returns the first entry of the vector of entry pointers
// at +0x3a0 / +0x3a8 whose name (std::string at +0x10) equals the key under
// _stricmp (case-insensitive), or null. The vector is re-read on every step.
struct Named_Entry {
    std::uint8_t Pad_0[0x10];
    statics::GameString Name_10;
};
static_assert(offsetof(Named_Entry, Name_10) == 0x10);

struct Named_Entry_List {
    std::uint8_t Pad_0[0x3a0];
    Named_Entry** Begin_3a0;
    Named_Entry** End_3a8;
};
static_assert(offsetof(Named_Entry_List, Begin_3a0) == 0x3a0);
static_assert(offsetof(Named_Entry_List, End_3a8) == 0x3a8);

std::int32_t Named_Entry_Count(const Named_Entry_List* self) {
    return static_cast<std::int32_t>(self->End_3a8 - self->Begin_3a0);
}

// ---- 0x1403facc0 -----------------------------------------------------------
// Original name unknown. Credit siphon note: with holder+0x28 = source (which
// has a sub-object at +0xb8) and target, when 0x1403956c0(source) has an int at
// +4 equal to leaf_c's 0x140294a70(global 0x140a16fd0), it reports the two
// source/target names and sets byte +0x210 of the sub-object. Debug_Printf is
// empty in the retail build; the call is kept.
struct Credit_Sub {
    std::uint8_t Pad_0[0x210];
    std::uint8_t Flag_210;
};
static_assert(offsetof(Credit_Sub, Flag_210) == 0x210);

struct Credit_Named {
    std::uint8_t Pad_0[0xf8];
    statics::GameString Name_f8;
};
static_assert(offsetof(Credit_Named, Name_f8) == 0xf8);

struct Credit_Source {
    std::uint8_t Pad_0[0xb8];
    Credit_Sub* Sub_b8;
    std::uint8_t Pad_c0[0x298 - 0xc0];
    Credit_Named* Named_298;
};
static_assert(offsetof(Credit_Source, Sub_b8) == 0xb8);
static_assert(offsetof(Credit_Source, Named_298) == 0x298);

struct Credit_Holder {
    std::uint8_t Pad_0[0x28];
    Credit_Source* Source_28;
};
static_assert(offsetof(Credit_Holder, Source_28) == 0x28);

struct Lookup_Result {
    std::uint8_t Pad_0[4];
    std::int32_t Int_4;
};
static_assert(offsetof(Lookup_Result, Int_4) == 4);

// ---- 0x14038ca90 and 0x14038e4f0 -------------------------------------------
// Both walk the item list at owner+0x2d0 (count at +0x10, item pointers at +8)
// by index, re-reading the list and its count on every step, and adjust the
// float at item+0x28. Items with a zero value are skipped (NaN is not zero).
struct Scale_Item {
    std::uint8_t Pad_0[0x28];
    float Value_28;
};
static_assert(offsetof(Scale_Item, Value_28) == 0x28);

struct Scale_Item_List {
    std::uint8_t Pad_0[8];
    Scale_Item** Items_8;
    std::int32_t Count_10;
};
static_assert(offsetof(Scale_Item_List, Items_8) == 0x08);
static_assert(offsetof(Scale_Item_List, Count_10) == 0x10);

struct Scale_Owner {
    std::uint8_t Pad_0[0x2d0];
    Scale_Item_List* List_2d0;
};
static_assert(offsetof(Scale_Owner, List_2d0) == 0x2d0);

std::int32_t Scale_Item_Count(const Scale_Owner* owner) {
    const Scale_Item_List* list = owner->List_2d0;
    return list == nullptr ? 0 : list->Count_10;
}

// ---- 0x140395850 -----------------------------------------------------------
// Original name unknown. Returns 1.0f when object is null. Otherwise, for type
// index 1 then 0, when 0x14039b950(self, index, true) holds, the entry from
// 0x140397d90(self, index) with a nonzero int at +0x168 replaces the fallback
// value. Returns leaf_cv's Find_Type_Pair_Multiplier_CV(global 0x140b15800,
// row, value). The second argument is not read. The tail call does not pass
// the fourth argument: r9 is clobbered by the calls in the loop.
struct Type_Pair_Entry {
    std::uint8_t Pad_0[0x168];
    std::int32_t Override_168;
};
static_assert(offsetof(Type_Pair_Entry, Override_168) == 0x168);

struct Type_Pair_Owner {
    std::uint8_t Pad_0[0x298];
    void* Owner_298;
};
static_assert(offsetof(Type_Pair_Owner, Owner_298) == 0x298);

// ---- 0x1403bcaa0 -----------------------------------------------------------
// Original name unknown. Clears the qword vector at out (end = begin), then for
// each micro chunk of the reader whose id is 3 reads 8 bytes. A value is pushed
// only while every such read has succeeded (the flag is ANDed and never set
// again). Returns that flag as 0 or 1.
struct Qword_Vector {
    std::uint64_t* Begin_0;
    std::uint64_t* End_8;
    std::uint64_t* Capacity_10;
};
static_assert(offsetof(Qword_Vector, End_8) == 0x08);
static_assert(offsetof(Qword_Vector, Capacity_10) == 0x10);

}  // namespace

// ---- 0x1403f2dd0 -----------------------------------------------------------
void* Bit_Cursor_Advance(const void* input, void* out) {
    const auto* in = static_cast<const Bit_Cursor_Input*>(input);
    auto* cursor = static_cast<Bit_Cursor*>(out);
    cursor->Address_0 = in->Address_0;
    cursor->Bit_8 = 0;
    const std::int64_t delta = in->Delta_18;
    const std::uint64_t sum = static_cast<std::uint64_t>(delta) + cursor->Bit_8;
    if (delta < 0 && cursor->Bit_8 < static_cast<std::uint64_t>(0) - static_cast<std::uint64_t>(delta)) {
        // Original: address += -4 - 4 * (~sum >> 5), i.e. 4 * floor(delta / 32).
        cursor->Address_0 += (~sum >> 5) * static_cast<std::uint64_t>(-4) + static_cast<std::uint64_t>(-4);
    } else {
        cursor->Address_0 += (sum >> 5) * 4;
    }
    cursor->Bit_8 = static_cast<std::uint32_t>(sum) & 0x1f;
    return out;
}
REIMPL_REPLACE(0x1403f2dd0, leaf::Bit_Cursor_Advance);

// ---- 0x14041b600 -----------------------------------------------------------
void* Find_Last_Kind3_Record_Or_Sentinel(void* self) {
    auto* owner = static_cast<Kind_Record_Owner*>(self);
    const std::int64_t count = owner->End_100 - owner->Begin_f8;
    const std::uint64_t limit = static_cast<std::uint64_t>(count);
    if (static_cast<std::int32_t>(count) != 0) {
        std::uint32_t index = static_cast<std::uint32_t>(count);
        do {
            index = index - 1;
            Kind_Record* record = static_cast<std::uint64_t>(index) < limit
                                      ? owner->Begin_f8 + index
                                      : static_cast<Kind_Record*>(foundation::Queued_Record_Fallback());
            if (record->Kind_24 == 3) return record;
        } while (index != 0);
    }
    return foundation::Kind3_Order_Fallback();
}
REIMPL_REPLACE(0x14041b600, leaf::Find_Last_Kind3_Record_Or_Sentinel);

// ---- 0x1403f8520 -----------------------------------------------------------
std::int32_t Count_Table_Items_Matching_Owner(void* unused, void* owner_void) {
    (void)unused;
    auto* owner = static_cast<Match_Owner*>(owner_void);
    Match_Table* table = owner->Table_b8;
    if (table == nullptr) return 0;
    std::int32_t matches = 0;
    std::int32_t index = 0;
    if (table->Count_60 > 0) {
        do {
            void* manager_owner =
                collision::Find_Owner_By_Index(::players::Primary_Field<void>(), owner->Index_58);
            void* item = table->Records_58[index].Item_18;
            if (leaf::Child_Id_Lookup_Then_Flag_Clear(item, manager_owner, std::uint8_t{0})) {
                ++matches;
            }
            ++index;
        } while (index < table->Count_60);
    }
    return matches;
}
REIMPL_REPLACE(0x1403f8520, leaf::Count_Table_Items_Matching_Owner);

// ---- 0x1403b7b60 -----------------------------------------------------------
void* Find_Named_Entry_CI(void* self_void, void* key_void) {
    auto* self = static_cast<Named_Entry_List*>(self_void);
    const auto* key = static_cast<const statics::GameString*>(key_void);
    std::int32_t index = 0;
    if (Named_Entry_Count(self) > 0) {
        do {
            Named_Entry* entry = self->Begin_3a0[index];
            if (foundation::Compare_Case_Insensitive(entry->Name_10.c_str(), key->c_str()) == 0) {
                return entry;
            }
            ++index;
        } while (index < Named_Entry_Count(self));
    }
    return nullptr;
}
REIMPL_REPLACE(0x1403b7b60, leaf::Find_Named_Entry_CI);

// ---- 0x1403facc0 -----------------------------------------------------------
void Credit_Siphon_Discovery_Note(void* holder_void, void* target_void) {
    auto* holder = static_cast<Credit_Holder*>(holder_void);
    auto* target = static_cast<Credit_Source*>(target_void);
    Credit_Source* source = holder->Source_28;
    if (source == nullptr || target == nullptr) return;
    Credit_Sub* sub = source->Sub_b8;
    if (sub == nullptr) return;
    auto* lookup = static_cast<Lookup_Result*>(static_cast<void*>(leaf::Get_Cached_Owner_Value_KR(source)));
    const std::int32_t expected = Current_Pointer_Field_4C(::players::Primary_Field<void>());
    if (lookup->Int_4 != expected) return;
    const char* source_name = source->Named_298->Name_f8.c_str();
    const char* target_name = target->Named_298->Name_f8.c_str();
    Debug_Printf("A credit siphon effect on %s has been discovered by %s!\012", source_name, target_name);
    sub->Flag_210 = 1;
}
REIMPL_REPLACE(0x1403facc0, leaf::Credit_Siphon_Discovery_Note);

// ---- 0x14038ca90 -----------------------------------------------------------
// Scales each non-zero item value by factor through leaf_s's
// Set_Clamped_Scalar_0_To_Limit. Returns the last count read, as eax holds it.
std::int32_t Scale_Items_Field_28_By(void* self_void, float factor) {
    auto* self = static_cast<Scale_Owner*>(self_void);
    std::int32_t index = 0;
    std::int32_t count = Scale_Item_Count(self);
    if (count > 0) {
        do {
            Scale_Item_List* list = self->List_2d0;
            if (list != nullptr && index < list->Count_10) {
                Scale_Item* item = list->Items_8[index];
                if (item != nullptr && item->Value_28 != 0.0f) {
                    leaf::Set_Clamped_Scalar_0_To_Limit(item, item->Value_28 * factor);
                }
            }
            ++index;
            count = Scale_Item_Count(self);
        } while (index < count);
    }
    return count;
}
REIMPL_REPLACE(0x14038ca90, leaf::Scale_Items_Field_28_By);

// ---- 0x14038e4f0 -----------------------------------------------------------
// Lowers each item value to the limit from 0x140385ae0 (called twice, as the
// original does) through leaf_s's Set_Clamped_Scalar_0_To_Limit. Returns the
// last count read, as eax holds it.
std::int32_t Scale_Items_Field_28_Down_To_Limit(void* self_void) {
    auto* self = static_cast<Scale_Owner*>(self_void);
    std::int32_t index = 0;
    std::int32_t count = Scale_Item_Count(self);
    if (count > 0) {
        do {
            Scale_Item_List* list = self->List_2d0;
            if (list != nullptr && index < list->Count_10) {
                Scale_Item* item = list->Items_8[index];
                if (item != nullptr) {
                    const float value = item->Value_28;
                    if (value > static_cast<float>(leaf::Get_Modified_Mode_Value_RI(item))) {
                        leaf::Set_Clamped_Scalar_0_To_Limit(item, static_cast<float>(leaf::Get_Modified_Mode_Value_RI(item)));
                    }
                }
            }
            ++index;
            count = Scale_Item_Count(self);
        } while (index < count);
    }
    return count;
}
REIMPL_REPLACE(0x14038e4f0, leaf::Scale_Items_Field_28_Down_To_Limit);

// ---- 0x140395850 -----------------------------------------------------------
float Find_Type_Pair_Multiplier_Override(void* self, std::uintptr_t unused, std::int32_t row,
                                         void* object, std::int32_t fallback) {
    (void)unused;
    if (object == nullptr) return 1.0f;  // constant at 0x1407ffaf8
    auto* owner = static_cast<Type_Pair_Owner*>(self);
    std::int32_t value = fallback;
    for (std::int32_t index = 1; index >= 0; --index) {
        const std::uint32_t type_index =
            collision::Type_Behavior_Index(owner->Owner_298, index);
        if (static_cast<bool>(leaf::Is_Unit_Ability_Enabled_VU(self, type_index, true))) {
            auto* entry = static_cast<Type_Pair_Entry*>(static_cast<void*>(leaf::Scan_Records_From_Index_Entry(self, type_index)));
            if (entry != nullptr && entry->Override_168 != 0) {
                value = entry->Override_168;
            }
        }
    }
    return leaf::Find_Type_Pair_Multiplier_CV(engine::config::Game_Constants_Field<void,0x0>(), row, value);
}
REIMPL_REPLACE(0x140395850, leaf::Find_Type_Pair_Multiplier_Override);

// ---- 0x1403bcaa0 -----------------------------------------------------------
std::uint32_t Read_Micro_Qwords_Tag3(void* reader_void, void* out_void) {
    auto* reader = static_cast<ChunkReaderClass*>(reader_void);
    auto* out = static_cast<Qword_Vector*>(out_void);
    out->End_8 = out->Begin_0;
    bool all_ok = true;
    while (reader->Open_Micro_Chunk()) {
        const std::uint32_t id = reader->Cur_Micro_Chunk_Id();
        if (id == 3) {
            std::uint64_t value = 0;
            // Read length is id + 5, which is 8 for id 3.
            const bool read_ok = reader->Read(&value, 8, nullptr);
            all_ok = all_ok && read_ok;
            if (all_ok) {
                if (out->End_8 == out->Capacity_10) {
                    leaf::Insert_Qword_SV(out, out->End_8, &value);
                } else {
                    *out->End_8 = value;
                    out->End_8 += 1;
                }
            }
        }
        reader->Close_Micro_Chunk();
    }
    return all_ok ? 1u : 0u;
}
REIMPL_REPLACE(0x1403bcaa0, leaf::Read_Micro_Qwords_Tag3);

}  // namespace leaf
