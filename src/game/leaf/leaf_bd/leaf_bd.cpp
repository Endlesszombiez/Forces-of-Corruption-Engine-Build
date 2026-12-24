#include "game/video/playback.hpp"
#include "game/render/surface_fx_database.hpp"
#include "game/modes/manager.hpp"
// Leaf group bd: small original routines called from many places. Each struct
// below declares only the fields the disassembly touches, at the offsets the
// original uses. Original names are unknown unless noted. Routines that could
// not be reproduced exactly are listed in the group report, not written here.
#include <cstddef>
#include "game/leaf/sum_of_squares_sqrt.hpp"
#include <cstdint>
#include <new>
#include <string>

#include "core/hook.hpp"
#include "game/core/debug.hpp"
#include "game/events/ev_b/tactical_special_ability_with_dummy_target_event.hpp"
#include "game/events/ev_c/game_options_event.hpp"
#include "game/events/ev_d/place_beacon_event.hpp"
#include "game/events/ev_d/select_all_event.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bd/leaf_api_bd.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_ns/leaf_api_ns.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_aac/leaf_api_aac.hpp"

namespace {

// ---- layouts ----------------------------------------------------------------

// 0x68-byte record written by 0x140425610. Packed: the 8-byte fields start at
// offsets 4, 0xc and 0x4c, which the original writes unaligned.
#pragma pack(push, 1)
struct Record68 {
    std::uint32_t Field_00;
    std::uint64_t Field_04;
    std::uint64_t Field_0c;
    std::uint32_t Field_14;
    std::uint32_t Field_18;
    std::uint32_t Field_1c;
    std::uint64_t Field_20;
    std::uint64_t Field_28;
    std::uint64_t Field_30;
    std::uint64_t Field_38;
    std::uint64_t Field_40;
    std::uint32_t Field_48;
    std::uint64_t Field_4c;
    std::uint64_t Field_54;
    std::uint32_t Field_5c;
    std::uint32_t Field_60;
    std::uint8_t Pad64[4];
};
#pragma pack(pop)
static_assert(sizeof(Record68) == 0x68);
static_assert(offsetof(Record68, Field_04) == 0x04);
static_assert(offsetof(Record68, Field_14) == 0x14);
static_assert(offsetof(Record68, Field_20) == 0x20);
static_assert(offsetof(Record68, Field_4c) == 0x4c);
static_assert(offsetof(Record68, Field_60) == 0x60);

// 0x30-byte entries of a table whose first member is a std::string (0x14043ebc0).
struct StringEntry30 {
    std::string Text_0;
    std::uint8_t Pad20[0x10];
};
static_assert(sizeof(StringEntry30) == 0x30);

// Raw layout of a std::string/std::wstring object: data or inline buffer at
// +0, length at +0x10, capacity at +0x18.
struct StringObjectRaw {
    void* Data_0;
    std::uint8_t Pad8[8];
    std::uint64_t Size_10;
    std::uint64_t Capacity_18;
};
static_assert(sizeof(StringObjectRaw) == 0x20);
static_assert(offsetof(StringObjectRaw, Size_10) == 0x10);
static_assert(offsetof(StringObjectRaw, Capacity_18) == 0x18);

// Owner with a child pointer at +0xc0 whose int at +0x90 is set (0x1404355c0).
struct OwnerC0 {
    std::uint8_t Pad0[0xc0];
    void* Sub_c0;
};
static_assert(offsetof(OwnerC0, Sub_c0) == 0xc0);

struct SubC0 {
    std::uint8_t Pad0[0x90];
    std::uint32_t Value_90;
};
static_assert(offsetof(SubC0, Value_90) == 0x90);

// Object whose +0x28 holds the sub object tested by 0x140443cc0.
struct ChildSlotSub210 {
    std::uint8_t Pad0[0x8];
    std::int32_t Type_8;
};
static_assert(offsetof(ChildSlotSub210, Type_8) == 0x8);

struct ChildSlotObject {
    std::uint8_t Pad0[0x210];
    ChildSlotSub210* Sub_210;
};
static_assert(offsetof(ChildSlotObject, Sub_210) == 0x210);

struct ChildSlotOwner {
    std::uint8_t Pad0[0x28];
    ChildSlotObject* Child_28;
};
static_assert(offsetof(ChildSlotOwner, Child_28) == 0x28);

// Pointer-sized values with a count at +0x290 (0x1404472e0).
struct ValueListOwner {
    std::uint8_t Pad0[0x288];
    std::uint64_t* Values_288;
    std::int32_t Count_290;
};
static_assert(offsetof(ValueListOwner, Values_288) == 0x288);
static_assert(offsetof(ValueListOwner, Count_290) == 0x290);

// Two floats and two flag bytes (0x14044b2c0).
struct PairSetter {
    std::uint8_t Enabled_0;
    std::uint8_t Pad1[3];
    float First_4;
    float Second_8;
    std::uint8_t Flag_c;
    std::uint8_t Flag_d;
};
static_assert(offsetof(PairSetter, First_4) == 0x4);
static_assert(offsetof(PairSetter, Second_8) == 0x8);
static_assert(offsetof(PairSetter, Flag_c) == 0xc);
static_assert(offsetof(PairSetter, Flag_d) == 0xd);

// Owner with a 0x20-byte string at +0x28 and a flag byte at +0x48 (0x14044d470).
struct NamedFlagObject {
    std::uint8_t Pad0[0x28];
    std::uint8_t Name_28[0x20];
    std::uint8_t Flag_48;
};
static_assert(offsetof(NamedFlagObject, Name_28) == 0x28);
static_assert(offsetof(NamedFlagObject, Flag_48) == 0x48);

// Wide string object read as the source of 0x14044d470 (same layout as the
// std::wstring copied by 0x1400228a0 in leaf_ax).
struct WideStringObject {
    void* Data_0;
    std::uint8_t Pad8[8];
    std::uint64_t Size_10;
    std::uint64_t Capacity_18;
};
static_assert(offsetof(WideStringObject, Size_10) == 0x10);
static_assert(offsetof(WideStringObject, Capacity_18) == 0x18);

// Object at 0x140b306d0 whose byte at +0xd0 is read by 0x14044d840.
struct GlobalObjectD0 {
    std::uint8_t Pad0[0xd0];
    std::uint8_t Flag_d0;
};
static_assert(offsetof(GlobalObjectD0, Flag_d0) == 0xd0);

// Table of pointers at +0x30 (0x140470700).
struct SlotTableOwner {
    std::uint8_t Pad0[0x30];
    void** Slots_30;
};
static_assert(offsetof(SlotTableOwner, Slots_30) == 0x30);

// Circular list with a sentinel pointer at +0x10 (0x140477b00).
struct MaskNode {
    MaskNode* Next_0;
    std::uint8_t Pad8[8];
    std::int32_t Value_10;
    std::uint32_t Mask_14;
};
static_assert(offsetof(MaskNode, Value_10) == 0x10);
static_assert(offsetof(MaskNode, Mask_14) == 0x14);

struct MaskListOwner {
    std::uint8_t Pad0[0x10];
    MaskNode* Sentinel_10;
};
static_assert(offsetof(MaskListOwner, Sentinel_10) == 0x10);

// Ability countdown tables and a named object (0x14042fa70).
struct CountdownTable {
    std::uint8_t Pad0[0x8];
    std::int32_t Countdown_8[0x4d];
    std::int32_t Countdown_13c[0x4d];
};
static_assert(offsetof(CountdownTable, Countdown_8) == 0x8);
static_assert(offsetof(CountdownTable, Countdown_13c) == 0x13c);

struct NamedObject {
    std::uint8_t Pad0[0xf8];
    std::string Name_f8;
};
static_assert(offsetof(NamedObject, Name_f8) == 0xf8);

struct CountdownHost {
    std::uint8_t Pad0[0x1e8];
    CountdownTable* Table_1e8;
    std::uint8_t Pad1f0[0x298 - 0x1f0];
    NamedObject* Named_298;
};
static_assert(offsetof(CountdownHost, Table_1e8) == 0x1e8);
static_assert(offsetof(CountdownHost, Named_298) == 0x298);

struct CountdownOwner {
    std::uint8_t Pad0[0x28];
    CountdownHost* Host_28;
};
static_assert(offsetof(CountdownOwner, Host_28) == 0x28);

// Positions and holders for the distance routine (0x140429fb0).
struct ActorData {
    std::uint8_t Pad0[0x2140];
    float Threshold_2140;
};
static_assert(offsetof(ActorData, Threshold_2140) == 0x2140);

struct ActorObject;

struct TargetHolder {
    std::uint8_t Pad0[0x10];
    ActorObject* Target_10;
};
static_assert(offsetof(TargetHolder, Target_10) == 0x10);

struct ActorObject {
    std::uint8_t Pad0[0x78];
    float X_78;
    float Y_7c;
    float Z_80;
    std::uint8_t Pad84[0x148 - 0x84];
    TargetHolder* Holder_148;
    std::uint8_t Pad150[0x298 - 0x150];
    ActorData* Data_298;
};
static_assert(offsetof(ActorObject, X_78) == 0x78);
static_assert(offsetof(ActorObject, Holder_148) == 0x148);
static_assert(offsetof(ActorObject, Data_298) == 0x298);

struct ActorOwner {
    std::uint8_t Pad0[0x28];
    ActorObject* Actor_28;
};
static_assert(offsetof(ActorOwner, Actor_28) == 0x28);

// Object written by 0x140440d00 (original name unknown), 0xa8 bytes. Packed:
// the qword at +0x64 is unaligned.
#pragma pack(push, 1)
struct RecordA8 {
    std::uint64_t Zero_00;
    std::uint64_t Zero_08;
    std::uint64_t Zero_10;
    std::uint64_t Zero_18;
    std::uint64_t Zero_20;
    std::uint64_t Zero_28;
    std::uint64_t Zero_30;
    std::uint32_t Zero_38;
    float Value_3c;
    float One_40;
    std::uint32_t Zero_44;
    std::uint64_t Zero_48;
    std::uint64_t Zero_50;
    std::uint32_t Zero_58;
    std::uint32_t Flags_5c;
    std::uint8_t Pad60[4];
    std::uint64_t Zero_64;
    std::uint64_t Zero_6c;
    std::uint8_t Pad74[4];
    std::uint64_t Zero_78;
    std::uint64_t Zero_80;
    std::uint64_t Zero_88;
    std::uint64_t Zero_90;
    std::uint64_t Zero_98;
    std::uint64_t Zero_a0;
};
#pragma pack(pop)
static_assert(sizeof(RecordA8) == 0xa8);
static_assert(offsetof(RecordA8, Value_3c) == 0x3c);
static_assert(offsetof(RecordA8, One_40) == 0x40);
static_assert(offsetof(RecordA8, Flags_5c) == 0x5c);
static_assert(offsetof(RecordA8, Zero_64) == 0x64);
static_assert(offsetof(RecordA8, Zero_78) == 0x78);

}  // namespace

namespace leaf {

// ---- 0x140425610 ------------------------------------------------------------
// Original name unknown. Zeroes and fills `count` 0x68-byte records, the first
// parameter is unused, and returns the record after the last one. A count of
// zero returns `first` unchanged.
void* Init_Record68_Array(void* /*unused*/, void* first, std::uint64_t count) {
    auto* records = static_cast<Record68*>(first);
    for (; count != 0; --count, ++records) {
        records->Field_00 = 0;
        records->Field_04 = 0;
        records->Field_0c = 0;
        records->Field_14 = 0;
        records->Field_18 = 0x5d5e0b6b;
        records->Field_1c = 0x5d5e0b6b;
        records->Field_20 = 0x5d5e0b6b;
        records->Field_28 = 0;
        records->Field_30 = 0;
        records->Field_38 = 0;
        records->Field_40 = 0;
        records->Field_48 = 0;
        records->Field_4c = 0x3f;
        records->Field_54 = 0x5d5e0b6b;
        records->Field_5c = 0;
        records->Field_60 = 0x1000001;
    }
    return records;
}

// ---- 0x140429320 (constructor) ----------------------------------------------
// Constructor of TacticalSpecialAbilityWithDummyTargetEventClass: runs the
// ScheduledEventClass constructor, sets the event type 57, the vtable, the
// dummy target id to kNoTarget and zeroes the packed tail fields.
void* Construct_Tactical_Dummy_Target_Event(void* self) {
    return ::new (self) TacticalSpecialAbilityWithDummyTargetEventClass();
}

// ---- 0x140429fb0 ------------------------------------------------------------
// Original name unknown. Returns max(0, distance - threshold) between the
// object at +0x28 and the target held at +0x148 -> +0x10, where the threshold
// is the float at +0x2140 of the object at +0x298. A missing target gives 0.
float Excess_Distance_To_Target(void* self) {
    auto* owner = static_cast<ActorOwner*>(self);
    ActorObject* actor = owner->Actor_28;
    ActorObject* target = actor->Holder_148->Target_10;
    if (target == nullptr) {
        return 0.0f;
    }
    const float dx = actor->X_78 - target->X_78;
    const float dy = actor->Y_7c - target->Y_7c;
    const float dz = actor->Z_80 - target->Z_80;
    const float distance = leaf_math::Sqrt_Sum_Of_Squares( dx * dx + dy * dy + dz * dz);  // CRT sqrtf
    const float excess = distance - actor->Data_298->Threshold_2140;
    // MAXSS xmm0(0), excess: returns dest when dest > src, otherwise src (NaN kept).
    return 0.0f > excess ? 0.0f : excess;
}

// ---- 0x14042fa70 ------------------------------------------------------------
// Original name unknown. Sets the recharge countdown of ability id (1..0x4c)
// in both countdown arrays of the table at +0x1e8 of the object at +0x28, when
// frames is not negative, then calls the (empty in retail) Debug_Printf with
// the name at +0x298 -> +0xf8.
void Set_Ability_Recharge_Countdown_Frames(void* self, std::int32_t ability, std::int32_t frames) {
    auto* owner = static_cast<CountdownOwner*>(self);
    if (static_cast<std::uint32_t>(ability - 1) >= 0x4c || frames < 0) {
        return;
    }
    CountdownHost* host = owner->Host_28;
    if (host == nullptr) {
        return;
    }
    CountdownTable* table = host->Table_1e8;
    if (table == nullptr) {
        return;
    }
    table->Countdown_13c[ability] = frames;
    table->Countdown_8[ability] = frames;
    const char* name = host->Named_298->Name_f8.c_str();
    Debug_Printf("%s: Ability recharge countdown %d set to %d frames\012", name, ability, frames);
}

// ---- 0x1404355c0 ------------------------------------------------------------
// Original name unknown. Stores value at +0x90 of the object at +0xc0 of the
// second parameter (the first parameter is unused). Null links are skipped.
void Set_Sub_C0_Value_90(void* /*unused*/, void* self, std::uint32_t value) {
    if (self == nullptr) {
        return;
    }
    auto* owner = static_cast<OwnerC0*>(self);
    if (owner->Sub_c0 == nullptr) {
        return;
    }
    static_cast<SubC0*>(owner->Sub_c0)->Value_90 = value;
}

// ---- 0x1404362c0 (constructor) ----------------------------------------------
// Constructor of PlaceBeaconEventClass: runs the ScheduledEventClass
// constructor, sets event type 48, the vtable, Object_ID -1, the four floats
// to 0 and Field_64 to -1.
void* Construct_Place_Beacon_Event(void* self) {
    auto* event = static_cast<PlaceBeaconEventClass*>(self);
    new (self) ScheduledEventClass();  // recovered 0x140512c50 constructor
    reimpl::use_original_vtable(self, PlaceBeaconEventClass::kVTable);
    event->Type = PlaceBeaconEventClass::kEventType;
    event->Object_ID = -1;
    event->Field_4C = 0.0f;
    event->Field_50 = 0.0f;
    event->Field_54 = 0.0f;
    event->Field_58 = 0.0f;
    event->Field_5C = 0.0f;
    event->Field_60 = 0.0f;
    event->Field_64 = -1;
    return self;
}

// ---- 0x140437f40 (constructor) ----------------------------------------------
// Constructor of SelectAllEventClass: runs the ScheduledEventClass constructor,
// sets event type 37 and the vtable, then calls 0x14028d930 on the global
// object at 0x140b153e0 with 0.
void* Construct_Select_All_Event(void* self) {
    return ::new (self) SelectAllEventClass();
}

// ---- 0x14043ebc0 ------------------------------------------------------------
// Original name unknown. Copies the string entry at index (0..0x4c) of the
// 0x30-byte table into out with the original string copy (0x14001e680); any
// other index writes an empty string into out.
void* Copy_Entry_String_Or_Empty(void* table, void* out, std::uint32_t index) {
    if (index < 0x4d) {
        auto* entries = static_cast<StringEntry30*>(table);
        leaf::Copy_String_Construct(out, &entries[index].Text_0);
        return out;
    }
    auto* raw = static_cast<StringObjectRaw*>(out);
    raw->Data_0 = nullptr;
    raw->Size_10 = 0;
    raw->Capacity_18 = 0xf;
    return out;
}

// ---- 0x140440d00 ------------------------------------------------------------
// Original name unknown. Zeroes the 0xa8-byte record, sets the float at +0x3c
// to 2 * pi (the original multiplies two .rdata doubles and converts to float),
// the float at +0x40 to 1.0 and the dword at +0x5c to 0x1000000. Returns self.
void* Init_Record_A8(void* self) {
    // Doubles at .rdata 0x14086b828 (pi) and 0x140854f38 (2.0).
    constexpr double kPi = 3.141592653589793;
    constexpr double kTwo = 2.0;
    auto* record = static_cast<RecordA8*>(self);
    record->Zero_00 = 0;
    record->Zero_08 = 0;
    record->Zero_10 = 0;
    record->Zero_18 = 0;
    record->Zero_20 = 0;
    record->Zero_28 = 0;
    record->Zero_30 = 0;
    record->Zero_38 = 0;
    record->Value_3c = static_cast<float>(kPi * kTwo);
    record->One_40 = 1.0f;
    record->Zero_44 = 0;
    record->Zero_48 = 0;
    record->Zero_50 = 0;
    record->Zero_58 = 0;
    record->Flags_5c = 0x1000000;
    record->Zero_64 = 0;
    record->Zero_6c = 0;
    record->Zero_78 = 0;
    record->Zero_80 = 0;
    record->Zero_88 = 0;
    record->Zero_90 = 0;
    record->Zero_98 = 0;
    record->Zero_a0 = 0;
    return self;
}

// ---- 0x140443cc0 ------------------------------------------------------------
// Original name unknown. True when the sub object at +0x210 of the object at
// +0x28 exists and its type at +8 is 7.
bool Child_Sub210_Is_Type7(void* self) {
    auto* owner = static_cast<ChildSlotOwner*>(self);
    ChildSlotSub210* sub = owner->Child_28->Sub_210;
    return sub != nullptr && sub->Type_8 == 7;
}

// ---- 0x1404472e0 ------------------------------------------------------------
// Original name unknown. Scans the pointer-sized values at +0x288 (count at
// +0x290). Returns true when value is not present. The original leaves the
// match pointer in the upper bits of rax; only the bool result is used.
bool Value_Not_In_List(void* self, std::uint64_t value) {
    auto* owner = static_cast<ValueListOwner*>(self);
    for (std::int32_t i = 0; i < owner->Count_290; ++i) {
        if (owner->Values_288[i] == value) {
            return false;
        }
    }
    return true;
}

// ---- 0x14044b2c0 ------------------------------------------------------------
// Original name unknown. When the enable byte at +0 is set: calls 0x14044cad0
// on the object, stores value at +4 and +8, and sets the bytes at +0xc and +0xd.
void Enable_Pair_And_Set(void* self, float value) {
    auto* setter = static_cast<PairSetter*>(self);
    if (setter->Enabled_0 == 0) {
        return;
    }
    leaf::Fade_To_Black_NS(self);
    setter->First_4 = value;
    setter->Second_8 = value;
    setter->Flag_c = 1;
    setter->Flag_d = 1;
}

// ---- 0x14044d470 ------------------------------------------------------------
// Original name unknown. Assigns the wide string `source` to the string at
// +0x28 unless it is the same object or longer than 0xa0 characters, then
// stores flag at +0x48.
void Assign_Name_And_Set_Flag(void* self, void* source, std::uint8_t flag) {
    auto* object = static_cast<NamedFlagObject*>(self);
    auto* src = static_cast<WideStringObject*>(source);
    if (src->Size_10 <= 0xa0) {
        void* destination = object->Name_28;
        if (destination != source) {
            // Inline buffer below capacity 8, heap pointer otherwise.
            const void* chars = src->Capacity_18 > 7 ? src->Data_0 : source;
            leaf::Assign_Wide_Text_TC(destination, reinterpret_cast<const wchar_t *>(chars), src->Size_10);
        }
    }
    object->Flag_48 = flag;
}

// ---- 0x14044d530 (constructor) ----------------------------------------------
// Share the event factory's native vtable, wire defaults and queue lifetime.
void* Construct_Game_Options_Event(void* self) {
    return ::new (self) GameOptionsEventClass();
}

// ---- 0x14044d840 ------------------------------------------------------------
// Original name unknown. Returns the byte at +0xd0 of the object held in the
// global at 0x140b306d0 (zero-extended), or 0 when that global is null.
std::uint32_t Read_Global_Object_D0_Flag() {
    GlobalObjectD0* object = *engine::video::Field<GlobalObjectD0*,0x140b306d0>();
    if (object == nullptr) {
        return 0;
    }
    return object->Flag_d0;
}

// ---- 0x140470700 -----------------------------------------------------------
// Original name unknown. Looks up the pointer at index in the table at +0x30.
// A null entry returns the table pointer with its low byte cleared (rax keeps
// that value, so the caller's bool reads false); otherwise the result of
// 0x1405edab0(entry, value) is returned as a tail call.
std::uint64_t Forward_Slot_Or_Null(void* self, std::int32_t index, std::uint64_t value) {return engine::graphics::Emit_Surface_FX_Impact(*static_cast<engine::graphics::Surface_FX_Manager*>(self),index,reinterpret_cast<const void*>(value));}

// ---- 0x140477b00 ------------------------------------------------------------
// Original name unknown. Walks the circular list headed at +0x10. For each
// entry whose nonzero mask is a subset of `mask`, counts its set bits and keeps
// the value of the first entry with the largest count. Returns -1 when none.
std::int32_t Find_Best_Mask_Value(void* self, std::uint32_t mask) {
    auto* owner = static_cast<MaskListOwner*>(self);
    MaskNode* sentinel = owner->Sentinel_10;
    std::uint32_t best_bits = 0;
    std::int32_t best_value = -1;
    for (MaskNode* node = sentinel->Next_0; node != sentinel; node = node->Next_0) {
        const std::uint32_t node_mask = node->Mask_14;
        if ((node_mask & mask) != node_mask || node_mask == 0) {
            continue;
        }
        std::uint32_t bits = 0;
        for (std::uint32_t m = node_mask; m != 0; m >>= 1) {
            if ((m & 1) != 0) {
                ++bits;
            }
        }
        if (best_bits < bits) {
            best_value = node->Value_10;
            best_bits = bits;
        }
    }
    return best_value;
}

}  // namespace leaf

REIMPL_REPLACE(0x140425610, leaf::Init_Record68_Array);
REIMPL_REPLACE(0x140429320, leaf::Construct_Tactical_Dummy_Target_Event);
REIMPL_REPLACE(0x140429fb0, leaf::Excess_Distance_To_Target);
REIMPL_REPLACE(0x14042fa70, leaf::Set_Ability_Recharge_Countdown_Frames);
REIMPL_REPLACE(0x1404355c0, leaf::Set_Sub_C0_Value_90);
REIMPL_REPLACE(0x1404362c0, leaf::Construct_Place_Beacon_Event);
REIMPL_REPLACE(0x140437f40, leaf::Construct_Select_All_Event);
REIMPL_REPLACE(0x14043ebc0, leaf::Copy_Entry_String_Or_Empty);
REIMPL_REPLACE(0x140440d00, leaf::Init_Record_A8);
REIMPL_REPLACE(0x140443cc0, leaf::Child_Sub210_Is_Type7);
REIMPL_REPLACE(0x1404472e0, leaf::Value_Not_In_List);
REIMPL_REPLACE(0x14044b2c0, leaf::Enable_Pair_And_Set);
REIMPL_REPLACE(0x14044d470, leaf::Assign_Name_And_Set_Flag);
REIMPL_REPLACE(0x14044d530, leaf::Construct_Game_Options_Event);
REIMPL_REPLACE(0x14044d840, leaf::Read_Global_Object_D0_Flag);
REIMPL_REPLACE(0x140470700, leaf::Forward_Slot_Or_Null);
REIMPL_REPLACE(0x140477b00, leaf::Find_Best_Mask_Value);
