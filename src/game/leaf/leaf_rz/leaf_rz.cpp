#include "game/io/verbose_log.hpp"
#include "game/leaf/leaf_tw/leaf_api_tw.hpp"
#include "game/config/game_constants.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/render/fill_rect.hpp"
#include "game/input/ime_state_access.hpp"
#include "game/render/scene_object_lists.hpp"
#include "game/net/float_quantizer.hpp"
#include "leaf_api_rz.hpp"
#include "core/hook.hpp"
#include <cstddef>
#include <stdexcept>
#include "game/leaf/leaf_z/leaf_api_z.hpp"
#include "game/leaf/leaf_px/leaf_api_px.hpp"
#include "game/leaf/leaf_pt/leaf_api_pt.hpp"
#include "game/leaf/leaf_ok/leaf_api_ok.hpp"
#include "game/leaf/leaf_la/leaf_api_la.hpp"
#include "game/leaf/leaf_kf/leaf_api_kf.hpp"
#include "game/leaf/leaf_lf/leaf_api_lf.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/lua/lua_d/leaf_api_lua_d.hpp"
#include "game/behaviors/simple_g/gravity_control_field_behavior.hpp"

namespace {
// Original name unknown; fields follow the assigned instructions.
struct EffectOwner {
    std::uint8_t Pad_0[0x68];
    void* Effect;
};
static_assert(offsetof(EffectOwner, Effect) == 0x68);
// Original name unknown; fields follow the assigned instructions.
struct Node {
    std::uint8_t Pad_0[0x10];
    void* Next;
};
static_assert(offsetof(Node, Next) == 0x10);
// Original name unknown; fields follow the assigned instructions.
struct Cursor {
    std::uint8_t Pad_0[0x10];
    Node* Source;
    void* Current;
};
static_assert(offsetof(Cursor, Source) == 0x10);
static_assert(offsetof(Cursor, Current) == 0x18);
// Original name unknown; fields follow the assigned instructions.
struct LuaOwner {
    std::uint8_t Pad_0[0x58];
    lua50::lua_State* State;
};
static_assert(offsetof(LuaOwner, State) == 0x58);
// Original name unknown; fields follow the assigned instructions.
struct LuaClosureOwner {
    std::uint8_t Pad_0[0x10];
    const lua50::Closure* Closure;
};
static_assert(offsetof(LuaClosureOwner, Closure) == 0x10);
// Original name unknown; fields follow the assigned instructions.
// Original name unknown; fields follow the assigned instructions.
struct Counter {
    std::uint8_t Pad_0[0x44c];
    std::uint32_t Value;
};
static_assert(offsetof(Counter, Value) == 0x44c);
// Original name unknown; fields follow the assigned instructions.
struct IndexOwner {
    std::uint8_t Pad_0[0x1f4];
    std::int32_t Index;
};
static_assert(offsetof(IndexOwner, Index) == 0x1f4);
// Original name unknown; fields follow the assigned instructions.
struct Range {
    std::uint8_t Pad_0[0x28];
    void* First;
    void* Last;
};
static_assert(offsetof(Range, First) == 0x28);
static_assert(offsetof(Range, Last) == 0x30);
// Original name unknown; fields follow the assigned instructions.
struct ModelOwner {
    std::uint8_t Pad_0[0x2a0];
    void* Model;
    std::uint8_t Pad_2a8[0xf7];
    std::uint8_t Enabled;
};
static_assert(offsetof(ModelOwner, Model) == 0x2a0);
static_assert(offsetof(ModelOwner, Enabled) == 0x39f);
// Original name unknown; fields follow the assigned instructions.
struct FrameOwner {
    std::uint8_t Pad_0[0x1d8];
    std::uint32_t Frame;
};
static_assert(offsetof(FrameOwner, Frame) == 0x1d8);
// Original name unknown; fields follow the assigned instructions.
struct Triple {
    std::uint8_t Pad_0[0x28];
    std::uint32_t X;
    std::uint32_t Y;
    std::uint32_t Z;
};
static_assert(offsetof(Triple, X) == 0x28);
static_assert(offsetof(Triple, Y) == 0x2c);
static_assert(offsetof(Triple, Z) == 0x30);
// Original name unknown; fields follow the assigned instructions.
struct Flags {
    std::uint8_t Pad_0[0x48];
    std::uint8_t First;
    std::uint8_t Second;
};
static_assert(offsetof(Flags, First) == 0x48);
static_assert(offsetof(Flags, Second) == 0x49);
// Original name unknown; fields follow the assigned instructions.
struct TokenOwner {
    std::uint8_t Pad_0[0x40];
    void* Token;
};
static_assert(offsetof(TokenOwner, Token) == 0x40);
// Original name unknown; fields follow the assigned instructions.
struct GridOwner {
    std::uint8_t Pad_0[0x38];
    std::uint8_t Grid;
};
static_assert(offsetof(GridOwner, Grid) == 0x38);
// Original name unknown; fields follow the assigned instructions.
struct Reference {
    std::uint8_t Pad_0[0x8];
    std::uint64_t Id;
    std::uint64_t Flags;
};
static_assert(offsetof(Reference, Id) == 0x8);
static_assert(offsetof(Reference, Flags) == 0x10);
// Original name unknown; fields follow the assigned instructions.
struct FieldRecord {
    std::uint8_t Pad_0[0x40];
    std::int32_t Count;
};
static_assert(offsetof(FieldRecord, Count) == 0x40);
// Original name unknown; fields follow the assigned instructions.
struct FieldOwner {
    std::uint8_t Pad_0[0x158];
    FieldRecord* Record;
};
static_assert(offsetof(FieldOwner, Record) == 0x158);
// Original name unknown; fields follow the assigned instructions.
struct ScaledOwner {
    std::uint8_t Pad_0[0x4c];
    std::uint8_t Scaled;
};
static_assert(offsetof(ScaledOwner, Scaled) == 0x4c);
} // namespace

namespace leaf {

// 1400136a0: Original name unknown; exact tiny instruction sequence.
std::int32_t Register_Exit_Callback_RZ() {
    return reimpl::original<std::int32_t (*)(void*)>(0x140769ee4)(reimpl::at<void>(0x1407ea990));
}
REIMPL_REPLACE(0x1400136a0, leaf::Register_Exit_Callback_RZ);

// 140025760: Retail varargs home-area stores have no observable effect.
void Debug_Printf_RZ(const char* pattern, ...) {
    if (engine::verbose::Enabled() && pattern)
        engine::verbose::Debug_Event("Debug_Printf_RZ", __LINE__, pattern);
}
REIMPL_REPLACE(0x140025760, leaf::Debug_Printf_RZ);

// 1400501c0: Original name unknown; exact tiny instruction sequence.
void Throw_Vector_Too_Long_RZ() {
    throw std::length_error("map/set too long");
}
REIMPL_REPLACE(0x1400501c0, leaf::Throw_Vector_Too_Long_RZ);

// 14013d8a0: Original name unknown; exact tiny instruction sequence.
void Stage_SH_Irradiance_RZ(const float* coefficients) {
    return reimpl::original<void (*)(const float*)>(0x140196440)(coefficients);
}
REIMPL_REPLACE(0x14013d8a0, leaf::Stage_SH_Irradiance_RZ);



// 1401b0240: Effect interface slot 34 (SetVector). Callers 0x140192f97/0x140193980 pass a parameter name in rdx and vector in r8; HRESULT in eax.
std::int32_t Set_Effect_Vector_RZ(void* self, const char* parameter, const float* vector) {
    void* effect = static_cast<EffectOwner*>(self)->Effect;
    using Fn = std::int32_t (*)(void*, const char*, const float*);
    return (*reinterpret_cast<Fn* const*>(effect))[34](effect, parameter, vector);
}
REIMPL_REPLACE(0x1401b0240, leaf::Set_Effect_Vector_RZ);

// 1401b48f0: Original name unknown; exact tiny instruction sequence.
void* Advance_Cursor_RZ(void* self) {return static_cast<engine::graphics::Scene_Object_Iterator*>(self)->Reset();}

// 1401d3310: Original name unknown; exact tiny instruction sequence.
std::uint32_t Get_Global_Low_Ten_Bits_RZ() {
    return engine::ime::Shared_Language() & 0x3ffu;
}
REIMPL_REPLACE(0x1401d3310, leaf::Get_Global_Low_Ten_Bits_RZ);

// 14023b630: Original name unknown; exact tiny instruction sequence.
std::uint32_t Return_Zero_RZ() {
    return 0;
}
REIMPL_REPLACE(0x14023b630, leaf::Return_Zero_RZ);

// 14023bbf0: Original name unknown; exact tiny instruction sequence.
float Get_Indexed_Float_Step_RZ(void* self, std::uint32_t index, std::int32_t record) {
    return net::Decode_Float_Range(static_cast<std::uint8_t*>(self) + static_cast<std::int64_t>(record) * 16, index);
}
REIMPL_REPLACE(0x14023bbf0, leaf::Get_Indexed_Float_Step_RZ);

// 1402456f0: Original name unknown; exact tiny instruction sequence.
std::int32_t Get_Closure_Registry_Key_RZ(void* self, void* closure) {
    return Petroglyph_Closure_Registry_Key(static_cast<LuaOwner*>(self)->State, static_cast<LuaClosureOwner*>(closure)->Closure);
}
REIMPL_REPLACE(0x1402456f0, leaf::Get_Closure_Registry_Key_RZ);

// 140254a1c: Lua callback slot 19: implementation 0x140255560 reads self/rdx and returns a Lua value in rax; callback installed at 0x140254637.
// Unused argument registers pass through: a narrower signature lets the compiler use them as scratch.
std::uintptr_t Forward_Lua_Slot_19_RZ(void* self, void* script, std::uintptr_t pass_r8, std::uintptr_t pass_r9) {
    using Fn = std::uintptr_t (*)(void*, void*, std::uintptr_t, std::uintptr_t);
    return (*reinterpret_cast<Fn* const*>(self))[19](self, script, pass_r8, pass_r9);
}
REIMPL_REPLACE(0x140254a1c, leaf::Forward_Lua_Slot_19_RZ);

// 140268330: FillRectClass slot 9, implementation 0x14001fa90 is a bare ret; preserve residual rax per indirect rule 5.
std::uintptr_t Set_Fill_Rect_Position_RZ(void* self, float x, float y) {
    return engine::graphics::Set_Fill_Rect_Position(self,x,y);
}
REIMPL_REPLACE(0x140268330, leaf::Set_Fill_Rect_Position_RZ);

// 140282180: Original name unknown; exact tiny instruction sequence.
std::uint32_t Add_Counter_RZ(void* self, std::uint32_t amount) {
    auto* counter = static_cast<Counter*>(self);
    const auto result = counter->Value + amount;
    counter->Value = result;
    return result;
}
REIMPL_REPLACE(0x140282180, leaf::Add_Counter_RZ);

// 14028ae30: Original name unknown; exact tiny instruction sequence.
bool Has_Index_RZ(void* self) {
    return static_cast<IndexOwner*>(self)->Index != -1;
}
REIMPL_REPLACE(0x14028ae30, leaf::Has_Index_RZ);

// 1402cdba0: Original name unknown; exact tiny instruction sequence.
std::uint32_t Return_Camera_To_Current_RZ(void* self, float seconds) {
    return Return_Camera_To_Current_PX(self, seconds);
}
REIMPL_REPLACE(0x1402cdba0, leaf::Return_Camera_To_Current_RZ);

// 14037d7e0: Original name unknown; exact tiny instruction sequence.
bool Has_Range_Elements_RZ(void* self) {
    auto* range = static_cast<Range*>(self);
    return range->First != range->Last;
}
REIMPL_REPLACE(0x14037d7e0, leaf::Has_Range_Elements_RZ);

// 14039d6a0: Original name unknown; exact tiny instruction sequence.
std::uintptr_t Disable_And_Remove_Model_RZ(void* self) {
    auto* owner = static_cast<ModelOwner*>(self);
    const bool attached = owner->Model != nullptr;
    owner->Enabled = 0;
    return attached ? Remove_Attached_Model_PT(self) : 0;
}
REIMPL_REPLACE(0x14039d6a0, leaf::Disable_And_Remove_Model_RZ);

// 140419f20: Original name unknown; exact tiny instruction sequence.
std::uint32_t Copy_Global_Frame_RZ(void* self) {
    const auto frame = *engine::simulation::Synchronizer_Field<std::uint32_t,0x0>();
    static_cast<FrameOwner*>(self)->Frame = frame;
    return frame;
}
REIMPL_REPLACE(0x140419f20, leaf::Copy_Global_Frame_RZ);

// 1404c1cd0: Original name unknown; exact tiny instruction sequence.
void Set_Triple_RZ(void* self, std::uint32_t x, std::uint32_t y, std::uint32_t z) {
    auto* value = static_cast<Triple*>(self);
    value->X = x;
    value->Y = y;
    value->Z = z;
}
REIMPL_REPLACE(0x1404c1cd0, leaf::Set_Triple_RZ);

// 1404c1e60: Original name unknown; exact tiny instruction sequence.
void Set_Flags_RZ(void* self, std::uint8_t first, std::uint8_t second) {
    auto* flags = static_cast<Flags*>(self);
    flags->First = first;
    flags->Second = second;
}
REIMPL_REPLACE(0x1404c1e60, leaf::Set_Flags_RZ);

// 1404dd340: Original name unknown; exact tiny instruction sequence.
std::uintptr_t Evaluate_Owned_Token_RZ(void* self, void* context, void* output) {
    return Evaluate_Next_Token_OK(static_cast<TokenOwner*>(self)->Token, context, output);
}
REIMPL_REPLACE(0x1404dd340, leaf::Evaluate_Owned_Token_RZ);

// 1404fa6e0: Original name unknown; exact tiny instruction sequence.
bool Add_Object_To_Member_Grid_RZ(void* self, void* object, std::int32_t x, std::int32_t y) {
    return Add_Object_To_Grid_LA(&static_cast<GridOwner*>(self)->Grid, object, x, y);
}
REIMPL_REPLACE(0x1404fa6e0, leaf::Add_Object_To_Member_Grid_RZ);

// 140551d40: Original name unknown; exact tiny instruction sequence.
void Reset_Reference_RZ(void* self) {
    auto* reference = static_cast<Reference*>(self);
    reference->Id = 0x3fffff;
    reference->Flags = 1;
}
REIMPL_REPLACE(0x140551d40, leaf::Reset_Reference_RZ);

// 140582af0: Original name unknown; exact tiny instruction sequence.
std::uint32_t Store_Value_Return_Three_RZ(std::uintptr_t, std::uintptr_t, std::uintptr_t value, std::uintptr_t, std::uintptr_t* output) {
    *output = value;
    return 3;
}
REIMPL_REPLACE(0x140582af0, leaf::Store_Value_Return_Three_RZ);

// 1405f95c8: GameObjectWrapper slot 36, implementation 0x1405ff430 reads rcx/rdx/r8 and returns rax; installed at 0x1405f8f68.
// Unused argument registers pass through: a narrower signature lets the compiler use them as scratch.
std::uintptr_t Forward_GameObject_Lua_Slot_36_RZ(void* self, void* script, void* args, std::uintptr_t pass_r9) {
    using Fn = std::uintptr_t (*)(void*, void*, void*, std::uintptr_t);
    return (*reinterpret_cast<Fn* const*>(self))[36](self, script, args, pass_r9);
}
REIMPL_REPLACE(0x1405f95c8, leaf::Forward_GameObject_Lua_Slot_36_RZ);

// 1405f9658: GameObjectWrapper slot 26, implementation 0x1405fdd50 uses only rcx and returns eax=0.
// Unused argument registers pass through: a narrower signature lets the compiler use them as scratch.
std::uintptr_t Forward_GameObject_Lua_Slot_26_RZ(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9) {
    using Fn = std::uintptr_t (*)(void*, std::uintptr_t, std::uintptr_t, std::uintptr_t);
    return (*reinterpret_cast<Fn* const*>(self))[26](self, pass_rdx, pass_r8, pass_r9);
}
REIMPL_REPLACE(0x1405f9658, leaf::Forward_GameObject_Lua_Slot_26_RZ);

// 14061c8d0: GravityControlFieldBehaviorClass slot 15; forwards to the declared void Clear_Field_Members.
void Clear_Positive_Gravity_Field_RZ(void* self, void* object) {
    if (static_cast<FieldOwner*>(object)->Record->Count > 0) {
        static_cast<GravityControlFieldBehaviorClass*>(self)->Clear_Field_Members();
    }
}
REIMPL_REPLACE(0x14061c8d0, leaf::Clear_Positive_Gravity_Field_RZ);

// 140695a10: Original name unknown; exact tiny instruction sequence.
void Set_Member_Registry_Scale_RZ(void* self) {
    Set_Registry_Value_And_Scaled(&static_cast<ScaledOwner*>(self)->Scaled, *engine::config::Game_Constants_Field<float,0x1100>());
}
REIMPL_REPLACE(0x140695a10, leaf::Set_Member_Registry_Scale_RZ);

// 1406ae690: Original name unknown; exact tiny instruction sequence.
void Set_Reference_Field_RZ(void* self, void* value) {
    return Set_Ref_Field_28(self, value);
}
REIMPL_REPLACE(0x1406ae690, leaf::Set_Reference_Field_RZ);

// 140701228: Original name unknown; exact tiny instruction sequence.
void* Delete_Hack_Ability_Interface_RZ(void* self, std::uint32_t flags) {
    return HackAbilityClass_Delete(static_cast<std::uint8_t*>(self) - 8, flags);
}
REIMPL_REPLACE(0x140701228, leaf::Delete_Hack_Ability_Interface_RZ);

// 140704870: IncomeStreamModAbilityClass slot 4; target 0x140703fe0 reads rcx/rdx and returns integer rax, no xmm return.
std::uintptr_t Apply_Income_Stream_If_Present_RZ(void* self, void* object, std::uintptr_t pass_r8, std::uintptr_t pass_r9) {
    if (object != nullptr) return leaf::Apply_Object_Modifiers_TW(self,object,pass_r8,pass_r9);
    return 0;
}
REIMPL_REPLACE(0x140704870, leaf::Apply_Income_Stream_If_Present_RZ);

// 14072c65c: VisiblePerceptualEvaluatorClass slot 11: 0x14072cec0 and 0x1407328b0 read only rcx, allocate diagnostics and return rax; installed at 0x14072f4a8/0x140733a2c.
// Unused argument registers pass through: a narrower signature lets the compiler use them as scratch.
std::uintptr_t Create_Evaluator_Diagnostics_RZ(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9) {
    using Fn = std::uintptr_t (*)(void*, std::uintptr_t, std::uintptr_t, std::uintptr_t);
    return (*reinterpret_cast<Fn* const*>(self))[11](self, pass_rdx, pass_r8, pass_r9);
}
REIMPL_REPLACE(0x14072c65c, leaf::Create_Evaluator_Diagnostics_RZ);

} // namespace leaf
