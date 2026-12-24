#include "game/ui/command_bar_runtime.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/audio/animation_database.hpp"
#include "game/leaf/leaf_kt/leaf_api_kt.hpp"
#include "game/render/render_state.hpp"
#include "core/hook.hpp"
#include "leaf_api_sd.hpp"
#include "game/leaf/leaf_rp/leaf_api_rp.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_ri/leaf_api_ri.hpp"
#include "game/leaf/leaf_pj/leaf_api_pj.hpp"
#include <cstddef>
#include <cstring>

namespace {
using ForwardFn = std::uintptr_t (*)(void*, std::uintptr_t, std::uintptr_t, std::uintptr_t);
struct Record32 { std::uint8_t Storage[32]; };
struct Record56 { std::uint8_t Storage[56]; };
struct Quad { std::uint32_t Words[4]; };
static_assert(sizeof(Record32) == 32);
static_assert(sizeof(Record56) == 56);
static_assert(sizeof(Quad) == 16);
// Original names unknown except alEmitter. Layout evidence: assigned load/store
// displacements; Emitter::ParticleGroup is constructed by 0x14013b820.
#pragma pack(push, 1)
struct NonzeroState {
    std::uint8_t Padding_0[0x214];
    std::uint32_t State;
};
static_assert(offsetof(NonzeroState, State) == 0x214);
struct Emitter {
    std::uint8_t Padding_0[0xd0];
    void* ParticleGroup;
};
static_assert(offsetof(Emitter, ParticleGroup) == 0xd0);
struct Snapshot {
    std::uint8_t Padding_0[0x88];
    std::uint32_t Current;
    std::uint32_t Saved;
};
static_assert(offsetof(Snapshot, Current) == 0x88);
static_assert(offsetof(Snapshot, Saved) == 0x8c);
struct Records32 {
    std::uint8_t Padding_0[0x18];
    Record32* Records;
};
static_assert(offsetof(Records32, Records) == 0x18);
struct PointerPair {
    std::uint8_t Padding_0[0x108];
    void* First;
    void* Second;
};
static_assert(offsetof(PointerPair, First) == 0x108);
static_assert(offsetof(PointerPair, Second) == 0x110);
struct MemberCallback {
    std::uint8_t Padding_0[0x28];
    ForwardFn Function;
    std::int32_t Adjustment;
    std::uint8_t Padding_34[0x4];
    std::uintptr_t Object;
};
static_assert(offsetof(MemberCallback, Function) == 0x28);
static_assert(offsetof(MemberCallback, Adjustment) == 0x30);
static_assert(offsetof(MemberCallback, Object) == 0x38);
struct DwordTable {
    std::uint8_t Padding_0[0x370];
    std::uint32_t* Values;
};
static_assert(offsetof(DwordTable, Values) == 0x370);
struct Records56 {
    std::uint8_t Padding_0[0xd0];
    Record56* Records;
};
static_assert(offsetof(Records56, Records) == 0xd0);
struct ComponentFlags {
    std::uint8_t Padding_0[0x270];
    std::uint8_t Flags;
};
static_assert(offsetof(ComponentFlags, Flags) == 0x270);
struct QuadOwner {
    std::uint8_t Padding_0[0x124];
    Quad Value;
};
static_assert(offsetof(QuadOwner, Value) == 0x124);
struct DwordPair {
    std::uint8_t Padding_0[0x48];
    std::uint32_t First;
    std::uint32_t Second;
};
static_assert(offsetof(DwordPair, First) == 0x48);
static_assert(offsetof(DwordPair, Second) == 0x4c);
struct FloatRecord {
    std::uint8_t Padding_0[0x68];
    float Value;
};
static_assert(offsetof(FloatRecord, Value) == 0x68);
struct FloatRecordOwner {
    std::uint8_t Padding_0[0xc0];
    FloatRecord* Record;
};
static_assert(offsetof(FloatRecordOwner, Record) == 0xc0);
struct TripleOwner {
    std::uint8_t Padding_0[0x150];
    std::uint32_t Value;
    std::uint64_t Pair;
};
static_assert(offsetof(TripleOwner, Value) == 0x150);
static_assert(offsetof(TripleOwner, Pair) == 0x154);
struct MaskOwner {
    std::uint8_t Padding_0[0x48];
    std::uint32_t Mask;
};
static_assert(offsetof(MaskOwner, Mask) == 0x48);
struct OutputOwner {
    std::uint8_t Padding_0[0x80];
    void* Object;
};
static_assert(offsetof(OutputOwner, Object) == 0x80);
struct BudgetPlan {
    std::uint8_t Padding_0[0x88];
    void* Budget;
};
static_assert(offsetof(BudgetPlan, Budget) == 0x88);
struct BudgetOwner {
    std::uint8_t Padding_0[0x28];
    BudgetPlan* Plan;
};
static_assert(offsetof(BudgetOwner, Plan) == 0x28);
struct Ratio {
    std::uint8_t Padding_0[0x58];
    float Denominator;
    float Numerator;
};
static_assert(offsetof(Ratio, Denominator) == 0x58);
static_assert(offsetof(Ratio, Numerator) == 0x5c);
#pragma pack(pop)
} // namespace

namespace leaf {
// 14006e1a0: Original name unknown; dword predicate.
bool Has_State_SD(void* self) {
    return static_cast<NonzeroState*>(self)->State != 0;
}
REIMPL_REPLACE(0x14006e1a0, leaf::Has_State_SD);

// 14012b06d: POWRPROF CallNtPowerInformation import thunk; five arguments.
std::int32_t Call_Nt_Power_Information_SD(std::int32_t level, void* input, std::uint32_t input_size, void* output, std::uint32_t output_size) {
    using Fn = std::int32_t (*)(std::int32_t, void*, std::uint32_t, void*, std::uint32_t);
    return (*reimpl::at<Fn>(reimpl::Import::POWRPROF_CallNtPowerInformation))(level, input, input_size, output, output_size);
}
REIMPL_REPLACE(0x14012b06d, leaf::Call_Nt_Power_Information_SD);

// 14013be70: alEmitter -> alParticleGroup slot 7, implementation 0x140171120 reads xmm1 delta; residual rax passes through (rule 5).
std::uintptr_t Update_Emitter_Particles_SD(void* self, float delta, std::uintptr_t pass_r8, std::uintptr_t pass_r9) {
    void* group = static_cast<Emitter*>(self)->ParticleGroup;
    using Fn = std::uintptr_t (*)(void*, float, std::uintptr_t, std::uintptr_t);
    return (*static_cast<Fn**>(group))[7](group, delta, pass_r8, pass_r9);
}
REIMPL_REPLACE(0x14013be70, leaf::Update_Emitter_Particles_SD);

// 14013f110: Forward to private Scan_Global_Word_Table_Position, leaf_hu.

// 140195bc0: Original name unknown; global enable byte.
// 140196fb0: Original name unknown; splats xmm0 after storing its scalar.
void Set_Global_Uniform_Quad_SD(float value) {
    *engine::graphics::Lighting_Field<float,0x140a704d8>() = value;
    const float values[4] = {value, value, value, value};
    std::memcpy(engine::graphics::Lighting_Field<void,0x140a701f0>(), values, sizeof values);
}
REIMPL_REPLACE(0x140196fb0, leaf::Set_Global_Uniform_Quad_SD);

// 1401e4030: Original name unknown; eax retains copied dword.


// 1401faa50: Original name unknown; unsigned index, 32-byte stride.
void* Get_Record32_SD(void* self, std::uint32_t index) {
    return static_cast<Records32*>(self)->Records + index;
}
REIMPL_REPLACE(0x1401faa50, leaf::Get_Record32_SD);

// 14023c980: Original name unknown; stores two pointers.


// 140244d70: Lua member wrapper callback. Signature from call site 0x140244d7b: rcx adjusted object, entry rdx/r8/r9 unchanged; Lua wrappers pass script/parameters, no xmm arguments; rax tail result.
std::uintptr_t Invoke_Adjusted_Member_SD(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9) {
    auto* member = static_cast<MemberCallback*>(self);
    void* object = reinterpret_cast<void*>(member->Object + static_cast<std::intptr_t>(member->Adjustment));
    return member->Function(object, pass_rdx, pass_r8, pass_r9);
}
REIMPL_REPLACE(0x140244d70, leaf::Invoke_Adjusted_Member_SD);

// 14024ab20: Original name unknown; pointer identity.
bool Pointers_Equal_SD(const void* self, const void* other) {
    return self == other;
}
REIMPL_REPLACE(0x14024ab20, leaf::Pointers_Equal_SD);

// 140254a4c: TaskForceClass/LuaCreateThread slot 23, registered by 0x1405f8760/0x1402545a0; 0x1405fc3b0 and 0x140255c90 return rax; latter reads rdx/r8, neither reads xmm arguments.
std::uintptr_t Lua_Form_Units_Or_Thread_Active_SD(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9) {
    return (*static_cast<ForwardFn**>(self))[23](self, pass_rdx, pass_r8, pass_r9);
}
REIMPL_REPLACE(0x140254a4c, leaf::Lua_Form_Units_Or_Thread_Active_SD);

// 140263cc4: ModelClass deleting destructor this adjustment.

// 1402813b0: Original name unknown; sign-extended index.
std::uint32_t Get_Table_Dword_SD(void* self, std::int32_t index) {
    return static_cast<DwordTable*>(self)->Values[index];
}
REIMPL_REPLACE(0x1402813b0, leaf::Get_Table_Dword_SD);

// 1402acb60: Original name unknown; signed index, 56-byte stride.
void* Get_Record56_SD(void* self, std::int32_t index) {
    return static_cast<Records56*>(self)->Records + index;
}
REIMPL_REPLACE(0x1402acb60, leaf::Get_Record56_SD);

// 140346910: Global selection dispatcher, active = false.
void Dispatch_Inactive_Selection_SD(void* selection) {
    Dispatch_Selected_Object_RI(engine::ui::Command_Bar_At<void,0x140b27f60>(), selection, 0);
}
REIMPL_REPLACE(0x140346910, leaf::Dispatch_Inactive_Selection_SD);
extern "C" void* Owned_Named_Method_140346910() noexcept {return reinterpret_cast<void*>(&leaf::Dispatch_Inactive_Selection_SD);}

// 140350c00: ModelComponentClass slot 0 (0x140354e80); destructor reads this/flags, integer ABI; tail rax per rule 5.
std::uintptr_t Destroy_Model_Component_Virtual_SD(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9) {
    return (*static_cast<ForwardFn**>(self))[0](self, pass_rdx, pass_r8, pass_r9);
}
REIMPL_REPLACE(0x140350c00, leaf::Destroy_Model_Component_Virtual_SD);

// 140355170: Original name unknown; clears bit 6.
void Clear_Component_Flag40_SD(void* self) {
    static_cast<ComponentFlags*>(self)->Flags &= 0xbf;
}
REIMPL_REPLACE(0x140355170, leaf::Clear_Component_Flag40_SD);

// 14035deb0: Folded float-zero virtual stub; xorps defines xmm0.
float Return_Zero_Float_SD() {
    return 0.0f;
}
REIMPL_REPLACE(0x14035deb0, leaf::Return_Zero_Float_SD);

// 140380160: Original name unknown; read all 16 bytes before writing, including overlap.
void Set_Quad_SD(void* self, const void* value) {
    Quad copy;
    std::memcpy(&copy, value, sizeof copy);
    static_cast<QuadOwner*>(self)->Value = copy;
}
REIMPL_REPLACE(0x140380160, leaf::Set_Quad_SD);

// 1403af450: Original name unknown; preserves store order.
void Set_Dword_Pair_SD(void* self, std::uint32_t first, std::uint32_t second) {
    auto* pair = static_cast<DwordPair*>(self);
    pair->Second = second;
    pair->First = first;
}
REIMPL_REPLACE(0x1403af450, leaf::Set_Dword_Pair_SD);

// 1404355f0: Original name unknown; receiver in rdx, value xmm2, rax retains record.
void* Set_Contained_Float_SD(void* unused, void* object, float value) {
    (void)unused;
    auto* record = static_cast<FloatRecordOwner*>(object)->Record;
    record->Value = value;
    return record;
}
REIMPL_REPLACE(0x1404355f0, leaf::Set_Contained_Float_SD);

// 14044d110: Forwards xmm1 seconds while replacing rcx.
std::uint32_t Return_Global_Camera_SD(void* unused, float seconds) {
    (void)unused;
    return Return_Camera_To_Current_RZ(engine::camera::Motion_Field<void,0x0>(), seconds);
}
REIMPL_REPLACE(0x14044d110, leaf::Return_Global_Camera_SD);

// 1404775c0: Forward to private Clear_Name_And_Map30, leaf_ik.
void Clear_Name_And_Map_SD(void* self) {
    audio::Clear_Animation_Mapper(*static_cast<audio::Animation_Mapper*>(self));
}
REIMPL_REPLACE(0x1404775c0, leaf::Clear_Name_And_Map_SD);

// 140557c10: Original name unknown; clears 12 bytes, eax remains zero.
std::uint32_t Clear_Triple_SD(void* self) {
    auto* owner = static_cast<TripleOwner*>(self);
    owner->Pair = 0;
    owner->Value = 0;
    return 0;
}
REIMPL_REPLACE(0x140557c10, leaf::Clear_Triple_SD);

// 140583670: Original name unknown; mask predicate.
bool Has_Mask_Bits_SD(void* self, std::uint32_t mask) {
    return (static_cast<MaskOwner*>(self)->Mask & mask) != 0;
}
REIMPL_REPLACE(0x140583670, leaf::Has_Mask_Bits_SD);

// 1405abbf0: LocomotorCommonClass slot 56: 0x14042cbd0, 0x14062c980, 0x14063c290, 0x140640ff0, 0x140645ba0; integer-only, mixed residual/bool rax. Signature from call site 0x1405abbf5: edx=0, entry r8/r9 forwarded.
std::uintptr_t Query_Locomotor_Default_SD(void* self, std::uintptr_t unused_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9) {
    (void)unused_rdx;
    return (*static_cast<ForwardFn**>(self))[56](self, 0, pass_r8, pass_r9);
}
REIMPL_REPLACE(0x1405abbf0, leaf::Query_Locomotor_Default_SD);

// 1405f95f8: TaskForceClass slot 40, 0x1405fffd0 reads rcx/rdx/r8, returns rax; registered by 0x1405f8760, no xmm arguments.
std::uintptr_t TaskForce_Set_Single_Ability_Autofire_SD(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9) {
    return (*static_cast<ForwardFn**>(self))[40](self, pass_rdx, pass_r8, pass_r9);
}
REIMPL_REPLACE(0x1405f95f8, leaf::TaskForce_Set_Single_Ability_Autofire_SD);

// 1405f9688: TaskForceClass slot 30, 0x1405fda50 reads rcx/rdx and returns rax; registered by 0x1405f8760, no xmm arguments.
std::uintptr_t TaskForce_Get_Stage_SD(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9) {
    return (*static_cast<ForwardFn**>(self))[30](self, pass_rdx, pass_r8, pass_r9);
}
REIMPL_REPLACE(0x1405f9688, leaf::TaskForce_Get_Stage_SD);

// 14064dc50: Original name unknown; out pointer in r8, result only al.
bool Get_Object_Output_SD(void* self, void* unused, void** output) {
    (void)unused;
    *output = static_cast<OutputOwner*>(self)->Object;
    return true;
}
REIMPL_REPLACE(0x14064dc50, leaf::Get_Object_Output_SD);

// 1406bd790: Private statics::Forward_Float_To_Record<0x140615700>, preserves xmm1.
void Set_Plan_Budget_SD(void* self, float value) {
    auto* plan = static_cast<BudgetOwner*>(self)->Plan;
    void* table=*reinterpret_cast<void**>(static_cast<std::uint8_t*>(plan->Budget)+0x80);
    if(table)Decrement_Timers_KT(table,plan->Budget,value);
}
REIMPL_REPLACE(0x1406bd790, leaf::Set_Plan_Budget_SD);

// 1406cc0a0: Original name unknown; single-precision division.
float Get_Ratio_SD(void* self) {
    auto* ratio = static_cast<Ratio*>(self);
    return ratio->Numerator / ratio->Denominator;
}
REIMPL_REPLACE(0x1406cc0a0, leaf::Get_Ratio_SD);

// 1406d7200: Target radius evaluation with flag 1.
bool Evaluate_Target_Radius_Enabled_SD(void* self, void* context, double* output) {
    return Evaluate_Target_Radius_PJ(self, context, output, 1);
}
REIMPL_REPLACE(0x1406d7200, leaf::Evaluate_Target_Radius_Enabled_SD);

} // namespace leaf
