#include "game/behaviors/indigenous_registry.hpp"
#include "game/leaf/leaf_ec/leaf_api_ec.hpp"
#include "game/config/game_constants.hpp"
#include "game/modes/perception_grid.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/audio/lifecycle.hpp"
// Leaf group ec: small original virtual methods (VIRTUAL_ROUND.txt). Every
// function takes `this` first. Class names come from RTTI. The original
// method names are unknown, so each function is named <Class>_<What it does>.
// Untouched argument registers that flow into a call are passed through as
// parameters, so the callee sees the same values as in the original.
// Calls to `ret 0` stubs (0x14001fa90, the CFG guard-check no-op) are dropped.
#include <cstddef>
#include <cstdint>

#include "core/hook.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_cu/leaf_api_cu.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_pf/leaf_api_pf.hpp"
#include "game/leaf/leaf_ps/leaf_api_ps.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_ws/leaf_api_ws.hpp"
#include "game/leaf/leaf_abs/leaf_api_abs.hpp"

namespace leaf_ec {

// cvttss2si: truncation toward zero; out-of-range and NaN give the "integer
// indefinite" value (0x80000000 for 32-bit, 0x8000000000000000 for 64-bit).
std::int32_t Truncate_Float_To_Int32(float value) {
    if (!(value >= -2147483648.0f && value < 2147483648.0f)) {
        return static_cast<std::int32_t>(0x80000000u);
    }
    return static_cast<std::int32_t>(value);
}

std::int64_t Truncate_Float_To_Int64(float value) {
    if (!(value >= -9223372036854775808.0f && value < 9223372036854775808.0f)) {
        return static_cast<std::int64_t>(0x8000000000000000ull);
    }
    return static_cast<std::int64_t>(value);
}

// ---- GarrisonStructureBehaviorClass -----------------------------------------

// Output record: two dwords and a float (12 bytes).
struct GarrisonRecord {
    std::uint32_t Dword_00;
    std::uint32_t Dword_04;
    float Float_08;
};
// Object at +0x210 of the source; its record is at +0x10.
struct GarrisonRecordHolder {
    std::uint8_t Pad_00[0x10];
    GarrisonRecord Record_10;
};
static_assert(offsetof(GarrisonRecordHolder, Record_10) == 0x10);
static_assert(sizeof(GarrisonRecord) == 0x0c);
static_assert(offsetof(GarrisonRecord, Float_08) == 0x08);

// The second argument object: its record pointer lives at +0x210.
struct GarrisonRecordSourceFields {
    std::uint8_t Pad_00[0x210];
    GarrisonRecordHolder* Ptr_210;
};
static_assert(offsetof(GarrisonRecordSourceFields, Ptr_210) == 0x210);

// 0x140636120: GarrisonStructureBehaviorClass slot 26. Original name unknown.
// Copies the 12-byte record at +0x10 of [source+0x210] to *out. If source is null or
// its record pointer is null, *out is set to zero instead. The record is read
// as three fields (dword, dword, float); the original copies them unchanged.
void GarrisonStructureBehaviorClass_Copy_Record_Or_Zero(void* self, void* source, void* out) {
    (void)self;
    auto* dst = static_cast<GarrisonRecord*>(out);
    const GarrisonRecordHolder* holder = nullptr;
    if (source != nullptr) {
        holder = static_cast<GarrisonRecordSourceFields*>(source)->Ptr_210;
    }
    if (holder == nullptr) {
        dst->Dword_00 = 0;
        dst->Dword_04 = 0;
        dst->Float_08 = 0.0f;
        return;
    }
    const GarrisonRecord* src = &holder->Record_10;
    dst->Dword_00 = src->Dword_00;
    dst->Dword_04 = src->Dword_04;
    dst->Float_08 = src->Float_08;
}
REIMPL_REPLACE(0x140636120, leaf_ec::GarrisonStructureBehaviorClass_Copy_Record_Or_Zero);

// ---- GreaterThan<int> -------------------------------------------------------

// 0x1403f3790: GreaterThan<int> slot 0. Original name unknown. Signed compare
// of the int at *a against the int at *b; true when *a > *b.
bool GreaterThanInt_Is_Greater(void* self, const std::int32_t* a, const std::int32_t* b) {
    (void)self;
    return *a > *b;
}
REIMPL_REPLACE(0x1403f3790, leaf_ec::GreaterThanInt_Is_Greater);

// ---- HackAbilityClass -------------------------------------------------------

struct HackAbilityFields {
    std::uint8_t Pad_00[0x1f0];
    void* Ptr_1f0;
};
static_assert(offsetof(HackAbilityFields, Ptr_1f0) == 0x1f0);

// The target object: a byte at +0x348 equal to 0xff means "not valid".
struct HackAbilityTargetFields {
    std::uint8_t Pad_00[0x348];
    std::uint8_t Byte_348;
};
static_assert(offsetof(HackAbilityTargetFields, Byte_348) == 0x348);

// 0x140701ab0: HackAbilityClass slot 10. Original name unknown. The same
// function sits in RepairAbilityClass (slot 10); both derive from
// SpecialAbilityClass, so it is recovered once here. Returns the pointer at
// +0x1f0 of this, or null when the target is null or its byte at +0x348 is 0xff.
void* HackAbilityClass_Get_Ptr_1f0_Unless_Target_Invalid(void* self, void* target) {
    if (target == nullptr ||
        static_cast<HackAbilityTargetFields*>(target)->Byte_348 == 0xff) {
        return nullptr;
    }
    return static_cast<HackAbilityFields*>(self)->Ptr_1f0;
}
REIMPL_REPLACE(0x140701ab0, leaf_ec::HackAbilityClass_Get_Ptr_1f0_Unless_Target_Invalid);

// ---- IndigenousUnitBehaviorClass --------------------------------------------

// 0x1406222f0: IndigenousUnitBehaviorClass slot 15. Original name unknown.
// Passes the key to the global pointer vector at 0x140a442a8 by address (a
// stack copy of rdx) and returns the bool from its remove-first routine
// (0x1400474a0, leaf::Remove_First_Vector_Pointer_BV): it removes the first
// matching entry and returns true when one was removed.
bool IndigenousUnitBehaviorClass_Remove_Key_From_Global_List(void* self, std::uint64_t key) {
    (void)self;
    std::uint64_t stored = key;
    return leaf::Remove_First_Vector_Pointer_BV(&behaviors::Indigenous_Units().Objects, &stored);
}
REIMPL_REPLACE(0x1406222f0, leaf_ec::IndigenousUnitBehaviorClass_Remove_Key_From_Global_List);

// ---- LandExecutionPathFinderClass -------------------------------------------

struct LandExecutionPathFinderFields {
    std::uint8_t Pad_00[0x08];
    std::uint8_t* Ptr_08;  // array base; each element is 16 bytes
    std::uint8_t Pad_10[0x20 - 0x10];
    void* Ptr_20;          // owner object, must have a non-zero qword at +0x360
};
static_assert(offsetof(LandExecutionPathFinderFields, Ptr_08) == 0x08);
static_assert(offsetof(LandExecutionPathFinderFields, Ptr_20) == 0x20);

struct LandExecutionPathOwnerFields {
    std::uint8_t Pad_00[0x360];
    std::uint64_t Qword_360;
};
static_assert(offsetof(LandExecutionPathOwnerFields, Qword_360) == 0x360);

// 0x1406940e0: LandExecutionPathFinderClass slot 3. Original name unknown.
// Returns 0 unless the owner (this+0x20) has a non-zero qword at +0x360 and the
// global at 0x140b31900 is set. Then it calls 0x140653e90 with the global, the
// element at index (16-byte stride) + 0x90 as rdx, and the owner as r8, and
// returns the float result truncated to int64 when it is greater than zero.
std::int64_t LandExecutionPathFinderClass_Positive_Value_Or_Zero(void* self, std::int32_t index) {
    auto* f = static_cast<LandExecutionPathFinderFields*>(self);
    void* owner = f->Ptr_20;
    if (static_cast<LandExecutionPathOwnerFields*>(owner)->Qword_360 == 0) {
        return 0;
    }
    void* manager = *engine::modes::Tactical_Perception_Grid_Field<void*>();
    if (manager == nullptr) {
        return 0;
    }
    // Element i is the pointer at base + i * 16 (the original doubles the index
    // and scales by 8).
    std::uint8_t* element_slot =
        f->Ptr_08 + static_cast<std::intptr_t>(index) * 16;
    void* element = *reinterpret_cast<void**>(element_slot);
    void* argument = static_cast<std::uint8_t*>(element) + 0x90;
    float value = static_cast<float>(leaf::Sum_Threat_Cells_PF(manager, argument, owner));
    if (value > 0.0f) {
        return Truncate_Float_To_Int64(value);
    }
    return 0;  // xorps + cvttss2si of 0.0f on the fall-through path
}
REIMPL_REPLACE(0x1406940e0, leaf_ec::LandExecutionPathFinderClass_Positive_Value_Or_Zero);

// ---- LandRetreatCoordinatorClass --------------------------------------------

struct LandRetreatCoordinatorFields {
    std::uint8_t Pad_00[0x28];
    std::int32_t Int_28;
};
static_assert(offsetof(LandRetreatCoordinatorFields, Int_28) == 0x28);

// 0x140535490: LandRetreatCoordinatorClass slot 3. Original name unknown.
// Resets the object through 0x140340080 (passing the int argument in edx), then
// stores at +0x28 the sum of the argument and the global int at 0x140b0a340
// scaled by the float at 0x140b16db4 (converted with truncation). Returns the
// stored value.
std::int32_t LandRetreatCoordinatorClass_Store_Scaled_Global_Plus_Arg(void* self,
                                                                       std::int32_t arg) {
    leaf::Reset_Retreat_Owner_ABS(self, arg);
    float scaled = static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
    scaled *= *engine::config::Game_Constants_Field<float,0x15b4>();
    std::uint32_t sum = static_cast<std::uint32_t>(Truncate_Float_To_Int32(scaled)) +
                        static_cast<std::uint32_t>(arg);
    auto* f = static_cast<LandRetreatCoordinatorFields*>(self);
    f->Int_28 = static_cast<std::int32_t>(sum);
    return f->Int_28;
}
REIMPL_REPLACE(0x140535490, leaf_ec::LandRetreatCoordinatorClass_Store_Scaled_Global_Plus_Arg);

// ---- LaserDefenseAbilityClass -----------------------------------------------

struct LaserDefenseSourceFields {
    std::uint8_t Pad_00[0x100];
    void* Ptr_100;
};
static_assert(offsetof(LaserDefenseSourceFields, Ptr_100) == 0x100);

struct LaserDefenseTargetFields {
    std::uint8_t Pad_00[0x318];
    std::uint64_t Qword_318;
};
static_assert(offsetof(LaserDefenseTargetFields, Qword_318) == 0x318);

// 0x140716810: LaserDefenseAbilityClass slot 15. Original name unknown. If the
// argument and its pointer at +0x100 are both non-null, calls 0x140716640 (this,
// argument) and then sets the qword at +0x318 of the +0x100 object to zero.
// Returns nothing; on the early exits rax keeps its entry value.
void LaserDefenseAbilityClass_Call_Helper_And_Clear_Qword_318(void* self, void* source) {
    if (source == nullptr) {
        return;
    }
    void* target = static_cast<LaserDefenseSourceFields*>(source)->Ptr_100;
    if (target == nullptr) {
        return;
    }
    leaf::Clear_AI_Plan_Display_PS(self, source);
    static_cast<LaserDefenseTargetFields*>(target)->Qword_318 = 0;
}
REIMPL_REPLACE(0x140716810, leaf_ec::LaserDefenseAbilityClass_Call_Helper_And_Clear_Qword_318);

// ---- LogWindowItem ----------------------------------------------------------

// The string at +0x80 is a game-owned std::string laid out as in the MSVC STL:
// 16 bytes of inline buffer or pointer to the heap buffer, then size and
// capacity (see statics::GameString).
struct LogWindowStringFields {
    std::uint8_t Buffer_00[0x10];
    std::uint64_t Size_10;
    std::uint64_t Capacity_18;
};
static_assert(offsetof(LogWindowStringFields, Size_10) == 0x10);
static_assert(offsetof(LogWindowStringFields, Capacity_18) == 0x18);

struct LogWindowItemFields {
    std::uint8_t Pad_00[0x30];
    std::uint64_t Qword_30;
    std::uint8_t Pad_38[0x80 - 0x38];
    LogWindowStringFields Str_80;
};
static_assert(offsetof(LogWindowItemFields, Qword_30) == 0x30);
static_assert(offsetof(LogWindowItemFields, Str_80) == 0x80);

// 0x140530f30: LogWindowItem slot 5. Original name unknown; the same function
// is in MainLogWindow, AILogWindow, StoryLogWindow and EventLogWindow, all of
// which derive from LogWindowItem. Returns false when +0x30 is non-zero or the
// argument is the string at +0x80 itself. Otherwise assigns the string at +0x80
// to the argument with 0x140022730 (string::assign(ptr, len)) and returns true.
bool LogWindowItem_Assign_Text_From_Member_80(void* self, void* dst) {
    auto* f = static_cast<LogWindowItemFields*>(self);
    if (f->Qword_30 != 0) {
        return false;
    }
    if (dst == &f->Str_80) {
        return true;
    }
    // Small-string check: the inline buffer is used while capacity < 0x10.
    const std::uint8_t* data = f->Str_80.Capacity_18 < 0x10
                                   ? reinterpret_cast<const std::uint8_t*>(&f->Str_80)
                                   : *reinterpret_cast<const std::uint8_t* const*>(&f->Str_80);
    leaf::Assign_String_TA(dst, reinterpret_cast<const char *>(data), f->Str_80.Size_10);
    return true;
}
REIMPL_REPLACE(0x140530f30, leaf_ec::LogWindowItem_Assign_Text_From_Member_80);

// ---- LuaFOWCellsClass -------------------------------------------------------

struct LuaFOWCellsFields {
    std::uint8_t Pad_00[0x28];
    std::uint64_t Qword_28;
    std::uint64_t Qword_30;
    std::uint8_t Pad_38[0x40 - 0x38];
    std::int32_t Int_40;
};
static_assert(offsetof(LuaFOWCellsFields, Qword_28) == 0x28);
static_assert(offsetof(LuaFOWCellsFields, Qword_30) == 0x30);
static_assert(offsetof(LuaFOWCellsFields, Int_40) == 0x40);

// 0x1406a5560: LuaFOWCellsClass slot 10. Original name unknown. Calls
// 0x140365760 on the global manager at 0x140b15418 with the int at +0x40 and a
// pointer to the qword at +0x28, then copies that qword (read after the call)
// into +0x30. Returns 0.
std::int32_t LuaFOWCellsClass_Refresh_Cell_Then_Copy_Qword(void* self) {
    auto* f = static_cast<LuaFOWCellsFields*>(self);
    void* manager = *engine::modes::Manager_Field<void*,0x38>();
    leaf::GameMode_Decay_Player_Table_NA(manager, f->Int_40, &f->Qword_28);
    f->Qword_30 = f->Qword_28;
    return 0;
}
REIMPL_REPLACE(0x1406a5560, leaf_ec::LuaFOWCellsClass_Refresh_Cell_Then_Copy_Qword);

// ---- LuaMasterVolumeRestoreClass --------------------------------------------

// 0x140543150: LuaMasterVolumeRestore slot 10. Original name unknown. Calls
// 0x14021cfa0 (leaf::Restore_Audio_Fade_Channel_CU) on the object at
// 0x140a7d0a0 with index 0. Returns 0.
std::int32_t LuaMasterVolumeRestoreClass_Restore_Entry_0(void* self) {
    (void)self;
    leaf::Restore_Audio_Fade_Channel_CU(audio::Primary_Audio_Field<void,0x0>(), 0);  // return value discarded
    return 0;
}
REIMPL_REPLACE(0x140543150, leaf_ec::LuaMasterVolumeRestoreClass_Restore_Entry_0);

// ---- LuaResumeModeBasedMusicClass -------------------------------------------

// 0x1406a6900: LuaResumeModeBasedMusicClass slot 10. Original name unknown.
// Calls 0x14028e800 on the object at 0x140b153e0 with the bool argument true
// (dl = 1). Returns 0.
std::int32_t LuaResumeModeBasedMusicClass_Call_Global_With_True(void* self) {
    (void)self;
    leaf::Play_Environment_By_Mode_WS(engine::modes::Manager_Field<void,0x0>(), true);
    return 0;
}
REIMPL_REPLACE(0x1406a6900, leaf_ec::LuaResumeModeBasedMusicClass_Call_Global_With_True);

}  // namespace leaf_ec
