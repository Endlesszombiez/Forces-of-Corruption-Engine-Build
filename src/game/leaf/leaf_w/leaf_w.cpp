#include "game/gameobject/team_types.hpp"
#include "game/foundation/movement_order_fallback.hpp"
#include "game/players/credit_queues.hpp"
#include "game/ai/scoring_manager.hpp"
#include "game/ai/data_manager.hpp"
#include "game/config/modal.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/foundation/trigonometry.hpp"
// Leaf group w: small original routines called from many places. Each struct
// below declares only the fields the disassembly touches, at the offsets the
// original uses. Original names are unknown unless noted. Routines that could
// not be reproduced exactly are listed in the group report, not written here.
#include "game/players/registry_access.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string>

#include "core/hook.hpp"
#include "game/core/debug.hpp"
#include "game/leaf/leaf_w/leaf_api_w.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/collision/collision_common.hpp"
#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_sf/leaf_api_sf.hpp"
#include "game/leaf/leaf_xk/leaf_api_xk.hpp"

namespace {

// ---- Shared layouts for the object at +0x28 used by several routines -------
struct Ext110;
struct AbilityRecharge;
struct Named;
struct Data28;

// `this` for the routines that work on the object's +0x28 data block.
struct Holder28 {
    std::uint8_t Pad0[0x28];
    Data28* Data_28;
};
static_assert(offsetof(Holder28, Data_28) == 0x28);

struct Data28 {
    std::uint8_t Pad0[0x110];
    Ext110* Ext_110;
    std::uint8_t Pad118[0x1e8 - 0x118];
    AbilityRecharge* Recharge_1e8;
    std::uint8_t Pad1f0[0x298 - 0x1f0];
    Named* Named_298;
};
static_assert(offsetof(Data28, Ext_110) == 0x110);
static_assert(offsetof(Data28, Recharge_1e8) == 0x1e8);
static_assert(offsetof(Data28, Named_298) == 0x298);

// Record at +0x110 of the +0x28 block. Only the fields the routines use.
struct Ext110 {
    std::uint8_t Pad0[0x20];
    std::uint32_t Vec_20[3];     // copied from a 12-byte source by 0x1404061a0
    std::uint8_t Pad2c[0x19];    // 0x2c..0x44
    std::uint8_t Byte_45;
    std::uint8_t Pad46[2];
    std::int32_t Int_48;         // set to 10 by 0x1404061a0
    std::uint8_t Pad4c[4];
    void* Ptr_50;
    void* Ptr_58;
};
static_assert(offsetof(Ext110, Vec_20) == 0x20);
static_assert(offsetof(Ext110, Byte_45) == 0x45);
static_assert(offsetof(Ext110, Int_48) == 0x48);
static_assert(offsetof(Ext110, Ptr_50) == 0x50);
static_assert(offsetof(Ext110, Ptr_58) == 0x58);

// Per-ability countdown table at +0x1e8. Both arrays hold 77 ints; index 0 is
// unused by the writer. The first array starts at +8 and ends at +0x13c.
struct AbilityRecharge {
    std::uint8_t Pad0[8];
    std::int32_t Countdown_08[77];
    std::int32_t Countdown_13c[77];
};
static_assert(offsetof(AbilityRecharge, Countdown_08) == 0x8);
static_assert(offsetof(AbilityRecharge, Countdown_13c) == 0x13c);
static_assert(sizeof(AbilityRecharge) == 0x270);

// Named object at +0x298 of the +0x28 block; the name is a std::string.
struct Named {
    std::uint8_t Pad0[0xf8];
    std::string Name_f8;
};
static_assert(offsetof(Named, Name_f8) == 0xf8);
static_assert(sizeof(std::string) == 0x20);

// ---- 0x140401ac0 ------------------------------------------------------------
// Original name unknown. The `rcx` argument is unused. `self`->+0xd0 holds two groups
// of 0x18 bytes at +0x10 and +0x28 (see Groups_10), each with a pointer array
// and a count. With key 0 the result is the sum of both counts. Otherwise it
// counts entries whose key (+8) equals `key`, over both groups.
struct KeyedItem {
    std::uint8_t Pad0[8];
    std::uint64_t Key_8;
};
static_assert(offsetof(KeyedItem, Key_8) == 0x8);

struct KeyedGroup {
    KeyedItem** Items_0;
    std::int32_t Count_8;
    std::uint8_t Pad12[0xc];
};
static_assert(sizeof(KeyedGroup) == 0x18);

struct KeyedGroupOwner {
    std::uint8_t Pad0[0x10];
    KeyedGroup Groups_10[2];
};
static_assert(offsetof(KeyedGroupOwner, Groups_10) == 0x10);

struct KeyedGroupHolder {
    std::uint8_t Pad0[0xd0];
    KeyedGroupOwner* Owner_d0;
};
static_assert(offsetof(KeyedGroupHolder, Owner_d0) == 0xd0);

std::int32_t Count_Groups_Matching_Key(void* /*rcx: unused*/, void* self, std::uint64_t key) {
    KeyedGroupOwner* owner = static_cast<KeyedGroupHolder*>(self)->Owner_d0;
    if (key == 0) {
        return owner->Groups_10[1].Count_8 + owner->Groups_10[0].Count_8;
    }
    std::int32_t matches = 0;
    for (const KeyedGroup& group : owner->Groups_10) {
        for (std::int32_t i = 0; i < group.Count_8; ++i) {
            if (group.Items_0[i]->Key_8 == key) {
                ++matches;
            }
        }
    }
    return matches;
}
REIMPL_REPLACE(0x140401ac0, Count_Groups_Matching_Key);

// ---- 0x140404be0 (leaf::) ---------------------------------------------------
// Returns the pointer at +0x58 of owner->+0x28->+0x110, or null when that
// record is missing. Unlike 0x140404c20, the +0x28 pointer is not null-checked.
}  // namespace

namespace leaf {



}  // namespace leaf

namespace {


// ---- 0x140404c20 ------------------------------------------------------------
// Original name unknown. Returns the pointer at +0x50 of owner->+0x28->+0x110,
// or null when the +0x28 block or the +0x110 record is missing.


// ---- 0x1404061a0 ------------------------------------------------------------
// Original name unknown. If owner->+0x28->+0x110 exists, copies three dwords
// from `triple` into its +0x20..+0x28 and sets its +0x48 field to 10. The
// +0x28 block is not null-checked.
void Ext110_Store_Triple_At_20_Set_Mode_10(void* self, const std::uint32_t* triple) {
    auto* holder = static_cast<Holder28*>(self);
    Ext110* ext = holder->Data_28->Ext_110;
    if (ext != nullptr) {
        ext->Vec_20[0] = triple[0];
        ext->Vec_20[1] = triple[1];
        ext->Vec_20[2] = triple[2];
        ext->Int_48 = 10;
    }
}
REIMPL_REPLACE(0x1404061a0, Ext110_Store_Triple_At_20_Set_Mode_10);

// ---- 0x1404061d0 ------------------------------------------------------------
// Original name unknown. Stores the byte argument at owner->+0x28->+0x110->+0x45
// when that record exists. The +0x28 block is not null-checked.
void Ext110_Set_Byte_45(void* self, std::uint8_t value) {
    auto* holder = static_cast<Holder28*>(self);
    Ext110* ext = holder->Data_28->Ext_110;
    if (ext != nullptr) {
        ext->Byte_45 = value;
    }
}
REIMPL_REPLACE(0x1404061d0, Ext110_Set_Byte_45);

// ---- 0x14041af60 -----------------------------------------------------------
// Original name unknown. A table of 0x68-byte records between +0xe8 (begin)
// and +0xf0 (end). Returns record `index` when index is below the count
// (the byte distance divided by 0x68, signed), otherwise the address of a
// shared dummy object at 0x140a289c0.
struct Record68Table {
    std::uint8_t Pad0[0xe8];
    std::uint8_t* Begin_e8;
    std::uint8_t* End_f0;
};
static_assert(offsetof(Record68Table, Begin_e8) == 0xe8);
static_assert(offsetof(Record68Table, End_f0) == 0xf0);

void* Record68_At_Index_Or_Dummy(void* self, std::uint32_t index) {
    auto* table = static_cast<Record68Table*>(self);
    const auto bytes = static_cast<std::int64_t>(table->End_f0 - table->Begin_e8);
    const std::int64_t count = bytes / 0x68;
    if (static_cast<std::uint64_t>(index) < static_cast<std::uint64_t>(count)) {
        return table->Begin_e8 + static_cast<std::uint64_t>(index) * 0x68;
    }
    return foundation::Movement_Order_Fallback();
}
REIMPL_REPLACE(0x14041af60, Record68_At_Index_Or_Dummy);

// ---- 0x14041b480 -----------------------------------------------------------
// Original name unknown. A vector of pointers (begin at +0, end at +8). Returns
// element `index`, or null when the index is not below the element count.
struct PointerVector {
    void** Begin_0;
    void** End_8;
};
static_assert(offsetof(PointerVector, End_8) == 0x8);

void* Pointer_Vector_Get_Or_Null(void* self, std::uint32_t index) {
    auto* vec = static_cast<PointerVector*>(self);
    const auto count = (reinterpret_cast<std::intptr_t>(vec->End_8) - reinterpret_cast<std::intptr_t>(vec->Begin_0)) >> 3;
    if (static_cast<std::uint64_t>(index) < static_cast<std::uint64_t>(count)) {
        return vec->Begin_0[index];
    }
    return nullptr;
}
REIMPL_REPLACE(0x14041b480, Pointer_Vector_Get_Or_Null);

// ---- 0x140428580 -----------------------------------------------------------
// Original name unknown. Zeroes three pointer-sized fields (an empty vector-like
// header) and returns the object.
struct PointerTriple {
    void* A_0;
    void* B_8;
    void* C_10;
};
static_assert(offsetof(PointerTriple, C_10) == 0x10);

void* Init_Empty_Pointer_Triple(void* self) {
    auto* triple = static_cast<PointerTriple*>(self);
    triple->A_0 = nullptr;
    triple->B_8 = nullptr;
    triple->C_10 = nullptr;
    return self;
}
REIMPL_REPLACE(0x140428580, Init_Empty_Pointer_Triple);

// ---- 0x14042daf0 -----------------------------------------------------------
// Original name unknown. The `rcx` argument is unused. Returns true when the
// object's +0x150 record exists and its level (+0x28) is at most the level
// (+0x10) of the global at the pointer stored at 0x140b15418 (0 if null).
struct Level150Object {
    std::uint8_t Pad0[0x150];
    struct Record150* Record_150;
};
static_assert(offsetof(Level150Object, Record_150) == 0x150);

struct Record150 {
    std::uint8_t Pad0[0x28];
    std::int32_t Level_28;
};
static_assert(offsetof(Record150, Level_28) == 0x28);

struct GlobalLevel {
    std::uint8_t Pad0[0x10];
    std::int32_t Level_10;
};
static_assert(offsetof(GlobalLevel, Level_10) == 0x10);

bool Record150_Level_Le_Global_Level(void* /*rcx: unused*/, void* object) {
    if (object == nullptr) {
        return false;
    }
    Record150* record = static_cast<Level150Object*>(object)->Record_150;
    if (record == nullptr) {
        return false;
    }
    std::int32_t global_level = 0;
    GlobalLevel* global = *engine::modes::Manager_Field<GlobalLevel*,0x38>();
    if (global != nullptr) {
        global_level = global->Level_10;
    }
    return record->Level_28 <= global_level;
}
REIMPL_REPLACE(0x14042daf0, Record150_Level_Le_Global_Level);

// ---- 0x14042fae0 (leaf::) ---------------------------------------------------
// Sets the ability recharge countdown for `index` to
// (int)((float)global_int * seconds) in both arrays of the +0x1e8 table, then
// logs "%s: Ability recharge countdown %d set to %.2f seconds" with the name at
// the +0x298 object (Debug_Printf is empty in retail). Index must be 1..76, and
// the call returns early for a negative `seconds` (0.0 > seconds is ordered,
// so NaN continues).
}  // namespace

namespace leaf {

void Set_Ability_Recharge_Countdown(void* self, std::int32_t index, float seconds) {
    if (static_cast<std::uint32_t>(index - 1) > 0x4bu) {
        return;
    }
    if (0.0f > seconds) {
        return;
    }
    auto* holder = static_cast<Holder28*>(self);
    if (holder->Data_28 == nullptr) {
        return;
    }
    AbilityRecharge* recharge = holder->Data_28->Recharge_1e8;
    if (recharge == nullptr) {
        return;
    }
    const float scaled = static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>()) * seconds;
    const auto countdown = static_cast<std::int32_t>(scaled);
    recharge->Countdown_13c[index] = countdown;
    recharge->Countdown_08[index] = countdown;

    Named* named = holder->Data_28->Named_298;
    Debug_Printf("%s: Ability recharge countdown %d set to %.2f seconds\n", named->Name_f8.c_str(), index,
                 static_cast<double>(seconds));
}

}  // namespace leaf

namespace {
REIMPL_REPLACE(0x14042fae0, leaf::Set_Ability_Recharge_Countdown);

// ---- 0x140435750 -----------------------------------------------------------
// Original name unknown. The `rdx` argument is the object. If its +0xc0
// sub-object exists, stores the 64-bit value at sub+0x80.
struct Sub80Holder {
    std::uint8_t Pad0[0xc0];
    struct Sub80* Sub_c0;
};
static_assert(offsetof(Sub80Holder, Sub_c0) == 0xc0);

struct Sub80 {
    std::uint8_t Pad0[0x80];
    std::uint64_t Value_80;
};
static_assert(offsetof(Sub80, Value_80) == 0x80);

void Set_Sub_C0_Value_80(void* /*rcx: unused*/, void* object, std::uint64_t value) {
    if (object == nullptr) {
        return;
    }
    Sub80* sub = static_cast<Sub80Holder*>(object)->Sub_c0;
    if (sub != nullptr) {
        sub->Value_80 = value;
    }
}
REIMPL_REPLACE(0x140435750, Set_Sub_C0_Value_80);

// ---- 0x140446480 ------------------------------------------------------------
// Original name unknown. Searches the pointer list at +0xc8 (count at +0xd0)
// for `key`. Returns false when found, true otherwise. The found-index test
// (index == -1) is kept as in the original; it is never true for a found
// element.
struct PointerListC8 {
    std::uint8_t Pad0[0xc8];
    void** Items_c8;
    std::int32_t Count_d0;
};
static_assert(offsetof(PointerListC8, Items_c8) == 0xc8);
static_assert(offsetof(PointerListC8, Count_d0) == 0xd0);

bool Pointer_List_Does_Not_Contain(void* self, void* key) {
    auto* list = static_cast<PointerListC8*>(self);
    void** items = list->Items_c8;
    if (items != nullptr) {
        std::int32_t index = 0;
        for (std::int32_t i = 0; i < list->Count_d0; ++i) {
            if (items[i] == key) {
                return index == -1;
            }
            ++index;
        }
    }
    return true;
}
REIMPL_REPLACE(0x140446480, Pointer_List_Does_Not_Contain);

// ---- 0x1404472a0 ------------------------------------------------------------
// Original name unknown. True when the byte at +0x41 is 1, or when `key` is
// non-null and appears in the pointer list at +0x308 (count at +0x310).
struct FlaggedListObject {
    std::uint8_t Pad0[0x41];
    std::uint8_t Flag_41;
    std::uint8_t Pad42[0x308 - 0x42];
    void** List_308;
    std::int32_t Count_310;
};
static_assert(offsetof(FlaggedListObject, Flag_41) == 0x41);
static_assert(offsetof(FlaggedListObject, List_308) == 0x308);
static_assert(offsetof(FlaggedListObject, Count_310) == 0x310);

bool Flag_41_Or_List_308_Contains(void* self, void* key) {
    auto* object = static_cast<FlaggedListObject*>(self);
    if (object->Flag_41 == 1) {
        return true;
    }
    if (key != nullptr && object->Count_310 > 0) {
        for (std::int32_t i = 0; i < object->Count_310; ++i) {
            if (object->List_308[i] == key) {
                return true;
            }
        }
    }
    return false;
}
REIMPL_REPLACE(0x1404472a0, Flag_41_Or_List_308_Contains);

// ---- 0x14044b6f0 (leaf::) ---------------------------------------------------
// Original name unknown (a timer-like object). When enabled (+0), with a
// pending update (+0x20 set), a non-scaled object (+0x21 clear) calls
// 0x14044cc20 and sets +0x1c to the global 0x140b27334. A scaled one
// (+0x21 set) divides `value` by that global and multiplies it by the
// virtual speed query (vtable slot 17) of the object at +0x40. Then
// +0x14 and +0x18 get the value, +0x21 is set and +0x20 is cleared.
struct PendingScaledTimer {
    std::uint8_t Enabled_00;
    std::uint8_t Pad1[0x13];
    float Value_14;
    float Value_18;
    float Base_1c;
    std::uint8_t Pending_20;
    std::uint8_t Scaled_21;
    std::uint8_t Pad22[0x40 - 0x22];
    void* Scale_Source_40;
};
static_assert(offsetof(PendingScaledTimer, Value_14) == 0x14);
static_assert(offsetof(PendingScaledTimer, Base_1c) == 0x1c);
static_assert(offsetof(PendingScaledTimer, Pending_20) == 0x20);
static_assert(offsetof(PendingScaledTimer, Scaled_21) == 0x21);
static_assert(offsetof(PendingScaledTimer, Scale_Source_40) == 0x40);

}  // namespace

namespace leaf {

void Timer_Apply_Pending_Scaled_Value(void* self, float value) {
    auto* timer = static_cast<PendingScaledTimer*>(self);
    if (timer->Enabled_00 == 0) {
        return;
    }
    if (timer->Scaled_21 == 0) {
        if (timer->Pending_20 == 0) {
            return;
        }
        leaf::Prepare_Transition_XK(self);
        timer->Base_1c = engine::config::Current_Modal_Configuration().Letterbox_Height;
    } else {
        if (timer->Pending_20 == 0) {
            return;
        }
        // Virtual call, slot 17 (+0x88) of the object at +0x40: this only,
        // float result (xmm0).
        void* source = timer->Scale_Source_40;
        using SpeedFn = float (*)(void*);
        auto fn = reinterpret_cast<SpeedFn>((*static_cast<void***>(source))[17]);
        const float speed = fn(source);
        value = value * (speed / engine::config::Current_Modal_Configuration().Letterbox_Height);
    }
    timer->Value_14 = value;
    timer->Value_18 = value;
    timer->Scaled_21 = 1;
    timer->Pending_20 = 0;
}

}  // namespace leaf

namespace {
REIMPL_REPLACE(0x14044b6f0, leaf::Timer_Apply_Pending_Scaled_Value);

// ---- 0x1404747e0 ------------------------------------------------------------
// Constructor of TheAIDataManagerClass (RTTI-confirmed vtable 0x1408736d0).
// Sets the vtable, runs the sub-object initializer at +8 (0x140254520), then
// clears the byte at +0x48 and the seven pointers at +0x50..+0x80.
struct AIDataManagerLayout {
    void* Vtable_00;
    std::uint8_t Sub_08[0x40];
    std::uint8_t Flag_48;
    std::uint8_t Pad49[0x50 - 0x49];
    void* Ptr_50;
    void* Ptr_58;
    void* Ptr_60;
    void* Ptr_68;
    void* Ptr_70;
    void* Ptr_78;
    void* Ptr_80;
};
static_assert(offsetof(AIDataManagerLayout, Flag_48) == 0x48);
static_assert(offsetof(AIDataManagerLayout, Ptr_50) == 0x50);
static_assert(offsetof(AIDataManagerLayout, Ptr_80) == 0x80);

void* AI_Data_Manager_Construct(void* self) {return engine::ai::Construct_Data_Manager(self);}
REIMPL_REPLACE(0x1404747e0, AI_Data_Manager_Construct);

// ---- 0x140485340 ------------------------------------------------------------
// Constructor of TheGameScoringManagerClass (RTTI-confirmed vtable 0x1408742b8).
// Sets the vtable, then zeroes two qwords at +8 and +0x10 and the word at +0x18.
struct GameScoringLayout {
    void* Vtable_00;
    std::uint64_t Field_08;
    std::uint64_t Field_10;
    std::uint16_t Field_18;
};
static_assert(offsetof(GameScoringLayout, Field_08) == 0x8);
static_assert(offsetof(GameScoringLayout, Field_10) == 0x10);
static_assert(offsetof(GameScoringLayout, Field_18) == 0x18);

void* Game_Scoring_Manager_Construct(void* self) {return engine::ai::Construct_Scoring_Manager(self);}
REIMPL_REPLACE(0x140485340, Game_Scoring_Manager_Construct);

// ---- 0x14048e070 ------------------------------------------------------------
// Original name unknown. The `rcx` argument is unused. Returns true unless
// `owner` or `entity` is null, the entity's byte at +0x335 is 0xff, or the
// call 0x14039a230(owner, field, 0) returns 1, where field is the int at +0xc of
// the record returned by 0x1403956c0(entity).
struct EntityByte335 {
    std::uint8_t Pad0[0x335];
    std::uint8_t Byte_335;
};
static_assert(offsetof(EntityByte335, Byte_335) == 0x335);

struct RecordWithField0c {
    std::uint8_t Pad0[0xc];
    std::int32_t Value_c;
};
static_assert(offsetof(RecordWithField0c, Value_c) == 0xc);

bool Owner_Entity_Field_Check(void* /*rcx: unused*/, void* owner, void* entity) {
    if (owner == nullptr || entity == nullptr) {
        return false;
    }
    if (static_cast<EntityByte335*>(entity)->Byte_335 == 0xff) {
        return false;
    }
    const void* record = static_cast<const void*>(leaf::Get_Cached_Owner_Value_KR(entity));
    const std::int32_t field = static_cast<const RecordWithField0c*>(record)->Value_c;
    const char result = static_cast<char>(leaf::Relate_Flag_Owner_Pair_Entry(owner, field, std::int32_t{0}));
    return result != 1;
}
REIMPL_REPLACE(0x14048e070, Owner_Entity_Field_Check);

// ---- 0x140490750 ------------------------------------------------------------
// Original name unknown. Counts the 12-byte records at +0x18 (count at +0x48)
// whose second dword (+4) equals `a` and whose third dword (+8) equals `b`.
struct Record12 {
    std::int32_t Unused_0;
    std::int32_t A_4;
    std::int32_t B_8;
};
static_assert(sizeof(Record12) == 12);

struct Record12Owner {
    std::uint8_t Pad0[0x18];
    Record12* Records_18;
    std::uint8_t Pad20[0x48 - 0x20];
    std::int32_t Count_48;
};
static_assert(offsetof(Record12Owner, Records_18) == 0x18);
static_assert(offsetof(Record12Owner, Count_48) == 0x48);

std::int32_t Count_Records_Matching_Pair(void* self, std::int32_t a, std::int32_t b) {
    auto* owner = static_cast<Record12Owner*>(self);
    std::int32_t matches = 0;
    for (std::int32_t i = 0; i < owner->Count_48; ++i) {
        const Record12& record = owner->Records_18[i];
        if (record.A_4 == a && record.B_8 == b) {
            ++matches;
        }
    }
    return matches;
}
REIMPL_REPLACE(0x140490750, Count_Records_Matching_Pair);

// ---- 0x140499000 ------------------------------------------------------------
// Original name unknown. Looks up the entry with key (+0x20) in the global list
// at 0x140a16fd0. Returns 0 when absent. When the entry passes 0x140289050,
// returns value (+0x28) times the fraction 1 - current (+0x1c) / max (+0x10),
// clamped to [0, 1] with the exact min/max operand order of minss/maxss (NaN
// passes through). Otherwise returns the value itself.
struct RatioEntry {
    std::uint8_t Pad0[0x10];
    float Max_10;
    std::uint8_t Pad14[0x1c - 0x14];
    float Current_1c;
    std::int32_t Key_20;
    std::uint8_t Pad24[0x28 - 0x24];
    float Value_28;
};
static_assert(offsetof(RatioEntry, Max_10) == 0x10);
static_assert(offsetof(RatioEntry, Current_1c) == 0x1c);
static_assert(offsetof(RatioEntry, Key_20) == 0x20);
static_assert(offsetof(RatioEntry, Value_28) == 0x28);

float Remaining_Ratio_Clamped_Times_Value(void* self) {
    auto* entry_source = static_cast<RatioEntry*>(self);
    void* entry = collision::Find_Owner_By_Index(::players::Primary_Field<void>(), entry_source->Key_20);
    if (entry == nullptr) {
        return 0.0f;
    }
    const std::uint8_t flag = static_cast<std::uint8_t>(leaf::Flag62_Zero_Or_Global_Byte(entry));
    if (flag == 0) {
        return entry_source->Value_28;
    }
    const float rest = 1.0f - entry_source->Current_1c / entry_source->Max_10;
    // minss(1.0, rest) and maxss(0.0, clamped): dst < src ? dst : src style.
    const float capped = (1.0f < rest) ? 1.0f : rest;
    const float clamped = (0.0f > capped) ? 0.0f : capped;
    return clamped * entry_source->Value_28;
}
REIMPL_REPLACE(0x140499000, Remaining_Ratio_Clamped_Times_Value);

// ---- 0x1404aaa40 ------------------------------------------------------------
// Original name unknown. Rotates the pair of floats (x at +0, z at +8) by
// `angle`. cos is taken as 1.0 for |angle| below the threshold where the
// exponent is at most 0x1d000000 bits (and 0x140776150 otherwise); sin is
// `angle` itself under the same test, else 0x140776650(angle).
void Rotate_Float_Pair_By_Angle_Approx(float* pair, float angle) {
    std::uint32_t bits;
    std::memcpy(&bits, &angle, sizeof bits);
    const float cos_value = ((bits & 0x7f800000u) < 0x1d000001u) ? 1.0f : foundation::Cosine(angle);
    float sin_value = angle;
    if ((bits & 0x7f800000u) > 0x1d000000u) {
        sin_value = foundation::Sine(angle);
    }
    const float old_z = pair[2];
    pair[2] = cos_value * old_z - sin_value * pair[0];
    pair[0] = sin_value * old_z + cos_value * pair[0];
}
REIMPL_REPLACE(0x1404aaa40, Rotate_Float_Pair_By_Angle_Approx);

// ---- 0x1404ad9a0 ------------------------------------------------------------
// Original name unknown. `key` (rdx) is not read here; it is passed through to
// 0x140294bc0 as the second argument, which uses its int32 low half. Looks up
// the entry in the global list at 0x140a16fd0. When it exists and 0x1402823c0
// (entry, int32 bits of the float at +4) returns true, the result is whether
// the float at +0 is above zero.
struct LookupEntry {
    float Value_0;
    std::int32_t Index_4;
};
static_assert(sizeof(LookupEntry) == 8);

bool Global_Lookup_Flag_And_Positive(void* self, std::uint64_t key) {
    auto* entry_source = static_cast<LookupEntry*>(self);
    void* entry = collision::Find_Owner_By_Index(::players::Primary_Field<void>(), static_cast<std::int32_t>(key));
    if (entry == nullptr) {
        return false;
    }
    const std::uint8_t flag = static_cast<std::uint8_t>(leaf::Flag_Table_Is_Clear(entry, entry_source->Index_4));
    return flag != 0 && entry_source->Value_0 > 0.0f;
}
REIMPL_REPLACE(0x1404ad9a0, Global_Lookup_Flag_And_Positive);

// ---- 0x1404ada70 ------------------------------------------------------------
// Original name unknown. Looks up the entry whose key is the int32 at +4 in the
// global list at 0x140a16fd0. Returns false when the entry exists and either
// its +0x68 sub-object is null or the sub-object's byte at +0x108 is zero;
// returns true otherwise (absent entry, or the byte is set).
struct SubFlagged {
    std::uint8_t Pad0[0x108];
    std::uint8_t Flag_108;
};
static_assert(offsetof(SubFlagged, Flag_108) == 0x108);

struct SubHolderEntry {
    std::uint8_t Pad0[0x68];
    SubFlagged* Sub_68;
};
static_assert(offsetof(SubHolderEntry, Sub_68) == 0x68);

struct KeyedLookup {
    std::uint8_t Pad0[4];
    std::int32_t Key_4;
};
static_assert(offsetof(KeyedLookup, Key_4) == 0x4);

bool Entry_Absent_Or_Sub_Flag_Set(void* self) {
    auto* lookup = static_cast<KeyedLookup*>(self);
    void* entry = collision::Find_Owner_By_Index(::players::Primary_Field<void>(), lookup->Key_4);
    if (entry != nullptr) {
        SubFlagged* sub = static_cast<SubHolderEntry*>(entry)->Sub_68;
        if (sub == nullptr || sub->Flag_108 == 0) {
            return false;
        }
    }
    return true;
}
REIMPL_REPLACE(0x1404ada70, Entry_Absent_Or_Sub_Flag_Set);

// ---- 0x1404b03b0 ------------------------------------------------------------
// Original name unknown. Searches the pointer vector at +0x38 (end at +0x40)
// for the first element whose 0x1405f55e0 result equals `key`. Stores the
// element's address into *out when found, otherwise the end pointer, and
// returns out. The end is re-read after each element, as in the original.
struct IterVector {
    std::uint8_t Pad0[0x38];
    void** Begin_38;
    void** End_40;
};
static_assert(offsetof(IterVector, Begin_38) == 0x38);
static_assert(offsetof(IterVector, End_40) == 0x40);

void** Find_Element_Iterator_By_Key(void* self, void** out, std::uint64_t key) {
    auto* vec = static_cast<IterVector*>(self);
    void** it = vec->Begin_38;
    void** end = vec->End_40;
    if (it != end) {
        do {
            const std::uint64_t value = reinterpret_cast<std::uint64_t>(leaf::Find_Global_Child_SF(*it));
            if (value == key) {
                *out = it;
                return out;
            }
            end = vec->End_40;
            ++it;
        } while (it != end);
    }
    *out = end;
    return out;
}
REIMPL_REPLACE(0x1404b03b0, Find_Element_Iterator_By_Key);

}  // namespace

namespace leaf {

bool Owner_Entity_Field_Check(void* self, void* owner, void* entity) { return ::Owner_Entity_Field_Check(self, owner, entity); }
}
namespace leaf { bool Record150_Level_Le_Global_Level_Entry(void* a0, void* object) { return ::Record150_Level_Le_Global_Level(a0, object); } }  // 0x14042daf0
namespace leaf { void* Find_Element_Iterator_By_Key_Entry(void* self, void* out, std::uint64_t key) { return ::Find_Element_Iterator_By_Key(self, static_cast<void**>(out), key); } }  // 0x1404b03b0
namespace leaf { void Rotate_Float_Pair_By_Angle_Approx_MD_Entry(float* pair, float angle) { ::Rotate_Float_Pair_By_Angle_Approx(pair, angle); } }  // 0x1404aaa40
namespace leaf {float Credit_Queue_Refund_Amount_Entry(void* self){return ::Remaining_Ratio_Clamped_Times_Value(self);}}

namespace leaf {
bool Global_Lookup_Flag_And_Positive_Entry(void* self, std::uint64_t key) {
    return ::Global_Lookup_Flag_And_Positive(self, key);
}
}  // namespace leaf

namespace leaf {bool Entry_Absent_Or_Sub_Flag_Set_W(void* self){return ::Entry_Absent_Or_Sub_Flag_Set(self);}}

namespace foundation {void* Movement_Order_At(void* owner,std::uint32_t index){return ::Record68_At_Index_Or_Dummy(owner,index);}}

void gameobject::Set_Team_Destination(void* team,const void* xyz){::Ext110_Store_Triple_At_20_Set_Mode_10(team,static_cast<const std::uint32_t*>(xyz));}
void gameobject::Set_Team_Flag_45(void* team,std::uint8_t value){::Ext110_Set_Byte_45(team,value);}

namespace leaf {bool Pointer_List_Does_Not_Contain_W(void* self,void* key){return ::Pointer_List_Does_Not_Contain(self,key);}}
