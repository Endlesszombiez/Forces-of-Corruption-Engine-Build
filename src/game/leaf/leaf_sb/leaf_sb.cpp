#include "game/lua/script/global_values.hpp"
#include "game/lua/script/debugger_state.hpp"
#include "game/profile/player_profile.hpp"
#include "game/render/terrain_queries.hpp"
#include "game/render/effect_bindings.hpp"
#include "game/render/window_activity.hpp"
#include "game/render/display_enumeration.hpp"
#include "game/render/transform_state.hpp"
#include "game/render/device_state.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_zt/leaf_api_zt.hpp"
#include "game/leaf/leaf_sb/leaf_api_sb.hpp"
#include "game/leaf/leaf_og/leaf_api_og.hpp"
#include "game/leaf/leaf_lp/leaf_api_lp.hpp"
#include "game/leaf/leaf_nz/leaf_api_nz.hpp"
#include "game/leaf/leaf_oe/leaf_api_oe.hpp"
#include "game/leaf/leaf_oq/leaf_api_oq.hpp"
#include <windows.h>
#include <cstddef>
#include <cstring>
#include <cmath>

namespace {
using ForwardFn = std::uintptr_t (*)(void*, std::uintptr_t, std::uintptr_t, std::uintptr_t);
struct Block16 { std::uint8_t Bytes[16]; };
// Original names unknown; layouts follow the assigned field loads and stores.
struct PointerOwner {
    std::uint8_t Padding_0[0xd0];
    void* Link;
};
static_assert(offsetof(PointerOwner, Link) == 0xd0);
struct TableIndex {
    std::uint8_t Padding_0[0x204];
    std::int32_t Index;
};
static_assert(offsetof(TableIndex, Index) == 0x204);
struct FloatPair {
    std::uint8_t Padding_0[0x28];
    float First;
    float Second;
};
static_assert(offsetof(FloatPair, First) == 0x28);
static_assert(offsetof(FloatPair, Second) == 0x2c);
struct Accumulator {
    std::uint8_t Padding_0[0x38];
    float Value;
};
static_assert(offsetof(Accumulator, Value) == 0x38);
struct ThreadOwner {
    std::uint8_t Padding_0[0x18];
    void* Handle;
};
static_assert(offsetof(ThreadOwner, Handle) == 0x18);
struct ByteRecord {
    std::uint8_t Padding_0[0x1f];
    std::uint8_t Flag;
};
static_assert(offsetof(ByteRecord, Flag) == 0x1f);
struct FlagOwner {
    std::uint8_t Padding_0[0xc8];
    ByteRecord* Record;
};
static_assert(offsetof(FlagOwner, Record) == 0xc8);
struct LimitObject {
    std::uint8_t Padding_0[0x1810];
    std::int32_t Limit;
};
static_assert(offsetof(LimitObject, Limit) == 0x1810);
struct LinkRecord {
    std::uint8_t Padding_0[0x70];
    void* Link;
};
static_assert(offsetof(LinkRecord, Link) == 0x70);
struct LinkOwner {
    std::uint8_t Padding_0[0xc0];
    LinkRecord* Record;
};
static_assert(offsetof(LinkOwner, Record) == 0xc0);
struct IntegerPair {
    std::uint8_t Padding_0[0x28];
    std::uint32_t First;
    std::uint32_t Second;
};
static_assert(offsetof(IntegerPair, First) == 0x28);
static_assert(offsetof(IntegerPair, Second) == 0x2c);
struct CountObject {
    std::uint8_t Padding_0[0x3c];
    std::int32_t Count;
};
static_assert(offsetof(CountObject, Count) == 0x3c);
struct PlanOwner {
    std::uint8_t Padding_0[0xf0];
    void* Plan;
};
static_assert(offsetof(PlanOwner, Plan) == 0xf0);
struct ForceOwner {
    std::uint8_t Padding_0[0xa0];
    PlanOwner* Force;
};
static_assert(offsetof(ForceOwner, Force) == 0xa0);
struct FloatRecord {
    std::uint8_t Padding_0[0xdec];
    float Value;
};
static_assert(offsetof(FloatRecord, Value) == 0xdec);
struct FloatOwner {
    std::uint8_t Padding_0[0x50];
    FloatRecord* Record;
};
static_assert(offsetof(FloatOwner, Record) == 0x50);
struct CopyOwner {
    std::uint8_t Padding_0[0x8];
    Block16 Value;
};
static_assert(offsetof(CopyOwner, Value) == 0x8);
struct Callback {
    std::uint8_t Padding_0[0x10];
    void* Object;
    ForwardFn Function;
};
static_assert(offsetof(Callback, Object) == 0x10);
static_assert(offsetof(Callback, Function) == 0x18);
}

namespace leaf {

// 1400338e0: Original name unknown; exact tiny operation.
void Clear_Link_SB(void* self) {
    static_cast<PointerOwner*>(self)->Link = nullptr;
}
REIMPL_REPLACE(0x1400338e0, leaf::Clear_Link_SB);

// 14006c630: CCallback slot 1; signature from call site 0x14006c637: rcx = +0x10 object; rdx/r8/r9 pass through. Integer callback payload ABI; return rax per tail-forward rule.
std::uintptr_t Steam_Callback_Run_SB(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9) {
    auto* callback = static_cast<Callback*>(self);
    return callback->Function(callback->Object, pass_rdx, pass_r8, pass_r9);
}
REIMPL_REPLACE(0x14006c630, leaf::Steam_Callback_Run_SB);

// 140101eb0: Original name unknown; exact tiny operation.
void Clear_Global_Flag_SB() {
    *reimpl::at<std::uint8_t>(0x140a62281) = 0;
}
REIMPL_REPLACE(0x140101eb0, leaf::Clear_Global_Flag_SB);

// 140136820: Original name unknown; exact tiny operation.
std::uint32_t Get_Indexed_Table_Value_SB(void* self) { return engine::graphics::Terrain_Water_Material(self); }

// 14013e800: Original name unknown; exact tiny operation.
std::uintptr_t Capture_Back_Buffer_SB(void** output, std::uint32_t* size) {
    return Capture_Back_Buffer_OG(output, size);
}
REIMPL_REPLACE(0x14013e800, leaf::Capture_Back_Buffer_SB);

// 14013ef40: Exact private Counter_Enter signature in leaf_ht.cpp.
std::uint32_t Enter_Sampling_Counter_SB() {
    return engine::graphics::Enter_Display_Timer();
}

// 140152c0c: Original name unknown; exact tiny operation.
void* alTerrainDecal_Delete_Adjusted_SB(void* self, std::uint32_t flags) {
    return alTerrainDecal_Delete_LP(static_cast<std::uint8_t*>(self) - 0x10, flags);
}
REIMPL_REPLACE(0x140152c0c, leaf::alTerrainDecal_Delete_Adjusted_SB);

// 140177240: Original name unknown; exact tiny operation.
std::uint32_t Get_Global_Word_SB() {
    return *engine::graphics::Device_Info_Field<std::uint16_t,0xc4>();
}
REIMPL_REPLACE(0x140177240, leaf::Get_Global_Word_SB);

// 140177c10: Unknown renderer slot 49; signature from call site 0x140177c1d: rcx global receiver, rdx incoming rcx, r8/r9 untouched. Caller 0x1401b52f0 uses integer payload and ignores rax; tail result preserved.
std::uintptr_t Dispatch_Renderer_49_SB(std::uintptr_t argument, std::uintptr_t, std::uintptr_t pass_r8, std::uintptr_t pass_r9) {
    void* renderer = *engine::graphics::Device_Field<void*>();
    auto fn = (*static_cast<ForwardFn**>(renderer))[49];
    return fn(renderer, argument, pass_r8, pass_r9);
}
REIMPL_REPLACE(0x140177c10, leaf::Dispatch_Renderer_49_SB);

// 14017fb10: Exact private Copy_Indexed_Records signature in leaf_fk_tables.cpp.
std::uint8_t* Copy_Global_Indexed_Records_SB(std::uint32_t index, std::int32_t* count) {
    return engine::graphics::Copy_Indexed_Transforms(&engine::graphics::Transforms(),count);
}
REIMPL_REPLACE(0x14017fb10, leaf::Copy_Global_Indexed_Records_SB);

// 1401b1e50: COMISS/SETBE includes unordered (NaN) values.

// 1401b2260: Original name unknown; exact tiny operation.

// 14022e470: IAT SetThreadPriority; edx passes through (caller 0x1402060b0 sets 1).


// 140252a30: Original name unknown; exact tiny operation.
std::uint32_t Copy_Global_Dword_SB() {
    const auto value = *reimpl::at<std::uint32_t>(0x140b09e84);
    *engine::lua::Debugger_Field<std::uint32_t,0x140b09e74>() = value;
    return value;
}
REIMPL_REPLACE(0x140252a30, leaf::Copy_Global_Dword_SB);

// 140254a34: LuaCreateThread/TaskForceClass slot 21, implementations 0x140255ef0/0x1405fe240; signature from call site 0x140254a37: rcx receiver and untouched rdx/r8/r9. Integer/pointer arguments; preserve tail rax.
std::uintptr_t Dispatch_Kill_All_Or_Produce_Force_SB(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9) {
    auto fn = (*static_cast<ForwardFn**>(self))[21];
    return fn(self, pass_rdx, pass_r8, pass_r9);
}
REIMPL_REPLACE(0x140254a34, leaf::Dispatch_Kill_All_Or_Produce_Force_SB);

// 1405f95e0: TaskForceClass slot 38, implementation 0x1405fc4d0; signature from call site 0x1405f95e3: rcx receiver and untouched rdx/r8/r9. Integer/pointer arguments; preserve tail rax.
std::uintptr_t TaskForce_Get_AI_Power_Vs_Unit_SB(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9) {
    auto fn = (*static_cast<ForwardFn**>(self))[38];
    return fn(self, pass_rdx, pass_r8, pass_r9);
}
REIMPL_REPLACE(0x1405f95e0, leaf::TaskForce_Get_AI_Power_Vs_Unit_SB);

// 1405f9670: TaskForceClass slot 28, implementation 0x1405fa150; signature from call site 0x1405f9673: rcx receiver and untouched rdx/r8/r9. Integer/pointer arguments; preserve tail rax.
std::uintptr_t TaskForce_Block_Goal_Proposal_SB(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9) {
    auto fn = (*static_cast<ForwardFn**>(self))[28];
    return fn(self, pass_rdx, pass_r8, pass_r9);
}
REIMPL_REPLACE(0x1405f9670, leaf::TaskForce_Block_Goal_Proposal_SB);

// 1407347bc: TacticalPlayerPerceptualEvaluatorClass slot 14 (0x1406d4450), visible evaluator callback installed at 0x1407368eb; signature from call site 0x1407347bf: rcx receiver and untouched rdx/r8/r9. Integer/pointer arguments; preserve tail rax.
std::uintptr_t TacticalPlayer_Visible_Dispatch_SB(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9) {
    auto fn = (*static_cast<ForwardFn**>(self))[14];
    return fn(self, pass_rdx, pass_r8, pass_r9);
}
REIMPL_REPLACE(0x1407347bc, leaf::TacticalPlayer_Visible_Dispatch_SB);

// 1402566d0: Original name unknown; exact tiny operation.
void Clear_Global_Lua_Name_Table_SB() {
    engine::lua::Clear_Global_Values();
}
REIMPL_REPLACE(0x1402566d0, leaf::Clear_Global_Lua_Name_Table_SB);

// 140278000: Full source loaded before destination store, including overlapping ranges.
void Copy_Block16_To_Member_SB(void* self, const void* source) {
    Block16 value;
    std::memcpy(&value, source, sizeof value);
    std::memcpy(&static_cast<CopyOwner*>(self)->Value, &value, sizeof value);
}
REIMPL_REPLACE(0x140278000, leaf::Copy_Block16_To_Member_SB);

// 1402c0700: Nonreturning exception helper; original ends in INT3 after call.
[[noreturn]] void Throw_Container_Error_SB() {
    reimpl::original<void (*)(const char*)>(0x1407408dc)(reimpl::at<const char>(0x1407ffa90));
    __assume(0);
}
REIMPL_REPLACE(0x1402c0700, leaf::Throw_Container_Error_SB);

// 14034d460: RAX retains the record pointer.
void* Set_Record_Flag_SB(void* self, std::uint8_t flag) {
    auto* record = static_cast<FlagOwner*>(self)->Record;
    record->Flag = flag;
    return record;
}
REIMPL_REPLACE(0x14034d460, leaf::Set_Record_Flag_SB);

// 140375250: Callers 0x1403a5178, 0x1403a919a, 0x1403be80a read AL only.
bool Is_Global_At_Least_Limit_SB(void* self) {
    return *player_profile::Field<std::int32_t>(&PlayerProfileClass::GraphicsDetail) >= static_cast<LimitObject*>(self)->Limit;
}
REIMPL_REPLACE(0x140375250, leaf::Is_Global_At_Least_Limit_SB);

// 1404355e0: RAX retains secondary owner record pointer.
void* Set_Secondary_Record_Link_SB(void*, void* owner, void* link) {
    auto* record = static_cast<LinkOwner*>(owner)->Record;
    record->Link = link;
    return record;
}
REIMPL_REPLACE(0x1404355e0, leaf::Set_Secondary_Record_Link_SB);

// 140445ac0: Original name unknown; exact tiny operation.
void Reset_Display_Settings_SB(void* self) {
    Reset_Display_Settings_OE(self);
}
REIMPL_REPLACE(0x140445ac0, leaf::Reset_Display_Settings_SB);

// 1404c2020: Original name unknown; exact tiny operation.
void Set_Integer_Pair_SB(void* self, std::uint32_t first, std::uint32_t second) {
    auto* pair = static_cast<IntegerPair*>(self);
    pair->First = first;
    pair->Second = second;
}
REIMPL_REPLACE(0x1404c2020, leaf::Set_Integer_Pair_SB);

// 1404c36f0: Original name unknown; exact tiny operation.
bool Has_Positive_Count_SB(void* self) {
    return static_cast<CountObject*>(self)->Count > 0;
}
REIMPL_REPLACE(0x1404c36f0, leaf::Has_Positive_Count_SB);

// 140649110: tiny::Forward_Field<0x58,0x1406021a0> signature void*(void*).
void* Get_Force_Plan_Player_SB(void* self) {
    return reimpl::original<void* (*)(void*)>(0x1405f7020)(static_cast<ForceOwner*>(self)->Force->Plan);
}
REIMPL_REPLACE(0x140649110, leaf::Get_Force_Plan_Player_SB);

// 1406907c0: Target reads rcx/rdx/r8d only; original void signal handler.
void Forward_Non22_Signal_SB(void* self, void* source, std::int32_t signal) {
    if (signal != 0x16) leaf::Handle_Command_Signal_ZT(self, source, signal);
}
REIMPL_REPLACE(0x1406907c0, leaf::Forward_Non22_Signal_SB);

// 140691240: Original name unknown; exact tiny operation.
void* Get_Vtable_Entry_SB(void* self, std::int32_t index) {
    return (*static_cast<void***>(self))[index];
}
REIMPL_REPLACE(0x140691240, leaf::Get_Vtable_Entry_SB);

// 1406cbbb0: Original name unknown; exact tiny operation.
float Get_Record_Float_SB(void* self) {
    return static_cast<FloatOwner*>(self)->Record->Value;
}
REIMPL_REPLACE(0x1406cbbb0, leaf::Get_Record_Float_SB);

// 1406d5740: Original name unknown; exact tiny operation.
bool LandLocation_Visible_SB(void* self, void* context, double* result) {
    return LandLocationPerceptualEvaluatorClass_Visible_OQ(self, context, result, 0);
}
REIMPL_REPLACE(0x1406d5740, leaf::LandLocation_Visible_SB);

} // namespace leaf
